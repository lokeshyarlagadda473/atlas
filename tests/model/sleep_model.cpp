// Model of the pool's sleep, wake-up and shutdown protocol for the Relacy
// checker. NOT part of the normal build: see tests/model/README.md and
// run_model_check.py, which extracts the functions of ThreadPool::Impl and
// TaskGroup from the real source files (POOL_INC and GROUP_INC).
//
// Around the real functions, this file supplies simple stand-ins: a locked
// queue instead of the Chase-Lev deque (deque_model.cpp checks that one), and
// tasks that only record that they ran.
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <iostream>
#include <memory>
#include <relacy/relacy.hpp>
#include <utility>

constexpr int kMaxThreads = 4;
constexpr int kMaxItems = 4;

// Per-thread state: thread_local does not work for simulated threads.
struct PerThread {
  void* worker_pool;
  std::size_t worker_index;
  const void* executing_pool;
  bool retrying;
};
PerThread per_thread[kMaxThreads];
PerThread& self() {
  return per_thread[rl::thread_index()];
}
#define tls_worker_pool (self().worker_pool)
#define tls_worker_index (self().worker_index)
#define tls_executing_pool (self().executing_pool)

void model_yield() {
  rl::yield(1, $);
}
void cpu_relax() {}

struct Guard {
  explicit Guard(rl::mutex& m) : mutex(m) { mutex.lock($); }
  ~Guard() { mutex.unlock($); }
  rl::mutex& mutex;
};
using Lock = Guard;

struct CondVar {
  rl::condition_variable cv;
  void notify_one() { cv.notify_one($); }
  void notify_all() { cv.notify_all($); }
  template <class Pred>
  void wait(Lock& lock, Pred pred) {
    while (!pred()) {
      self().retrying = false;
      cv.wait(lock.mutex, $);
    }
  }
};

enum class ErrorCode { invalid_argument, shutdown };
#define require(condition, code, message) RL_ASSERT(condition)
// The only throw_error() in the extracted code rejects a late submission.
#define throw_error(code, message) \
  {                                \
    ++rejected;                    \
    return;                        \
  }

struct State {
  rl::atomic<std::size_t> outstanding{0};
  rl::atomic<std::size_t> waiters{0};
  struct ThreadPoolModel* pool = nullptr;
};
struct TaskGroup {
  static void finish(State& state);
  void wait_impl();
  ThreadPoolModel* pool_ = nullptr;
  State* state_ = nullptr;
};

struct Item {
  rl::var<int> value;
  int runs;
  State* group;
};
struct Task {
  Item* p = nullptr;
  Task() = default;
  explicit Task(Item* item) : p(item) {}
  Task(Task&& other) : p(std::exchange(other.p, nullptr)) {}
  Task& operator=(Task&& other) {
    p = std::exchange(other.p, nullptr);
    return *this;
  }
  bool valid() const { return p != nullptr; }
  void operator()() {
    RL_ASSERT(++p->runs == 1);
    p->value($) = p->value($) + 1;
    if (p->group)
      TaskGroup::finish(*p->group);
  }
};
namespace detail {
struct TaskAccess {
  static Task adopt(void* p) { return Task(static_cast<Item*>(p)); }
};
}  // namespace detail

struct Queue {
  rl::mutex mutex;
  Item* items[kMaxItems];
  int head = 0, tail = 0;
  void push_back(Task&& task) {
    Guard lock(mutex);
    items[tail++] = std::exchange(task.p, nullptr);
  }
  void push(Task& task) { push_back(std::move(task)); }
  bool pop_front(Task& out) {
    void* p = steal();
    if (!p)
      return false;
    out = detail::TaskAccess::adopt(p);
    return true;
  }
  void* pop() { return steal(); }
  void* steal() {
    Guard lock(mutex);
    return head == tail ? nullptr : items[head++];
  }
};

struct Counter {
  void fetch_add(std::uint64_t, rl::memory_order) {}
  void fetch_sub(std::uint64_t, rl::memory_order) {}
};
struct WorkerCounters {
  int executed, stolen, steal_attempts, failed_steals, sleeps;
};
void relaxed_add(int&) {}

struct Worker {
  Queue deque, inbox;
  WorkerCounters counters;
  std::uint64_t rng_state;
};
template <class T>
struct Array {
  T data[kMaxThreads];
  std::size_t count = 0;
  std::size_t size() const { return count; }
  T& operator[](std::size_t i) { return data[i]; }
  T* begin() { return data; }
  T* end() { return data + count; }
};
struct Thread {
  rl::mutex mutex;
  rl::condition_variable cv;
  bool done = false;
  bool joinable() const { return true; }
  void join() {
    Guard lock(mutex);
    while (!done)
      cv.wait(mutex, $);
  }
  void exit() {
    Guard lock(mutex);
    done = true;
    cv.notify_all($);
  }
};

enum class SchedulerKind { work_stealing, central_queue };
struct Options {
  SchedulerKind scheduler;
  std::size_t spin_iterations;
};

struct ThreadPoolModel {
  ThreadPoolModel(int workers, SchedulerKind scheduler) : owner_(this), options_{scheduler, 1} {
    workers_.count = threads_.count = workers;
    for (int i = 0; i < workers; ++i)
      workers_[i].rng_state = 0x9E3779B97F4A7C15ULL * (i + 1);
  }
  // A search that failed and is repeated at once must let others run, or the
  // checker would follow one thread that polls forever.
  bool find_task(std::size_t index, Task& task, bool& stolen) {
    if (self().retrying)
      model_yield();
    const bool found = find_task_real(index, task, stolen);
    self().retrying = !found;
    return found;
  }
  bool find_task_external(Task& task) {
    if (self().retrying)
      model_yield();
    const bool found = find_task_external_real(task);
    self().retrying = !found;
    return found;
  }
  void run_task(Task& task, WorkerCounters*) {
    const void* previous = tls_executing_pool;
    tls_executing_pool = this;
    task();
    task = Task();
    tls_executing_pool = previous;
    finish_pending();
  }

#include POOL_INC

  ThreadPoolModel* owner_;
  Options options_;
  Array<Worker> workers_;
  Array<Thread> threads_;
  Queue global_;
  rl::atomic<std::int64_t> queued_{0};
  rl::atomic<std::int64_t> pending_{0};
  rl::atomic<std::int64_t> sleeping_{0};
  rl::atomic<std::int64_t> external_posters_{0};
  rl::atomic<std::uint64_t> next_victim_{0};
  rl::atomic<bool> stopping_{false};
  Counter submitted_;
  rl::mutex sleep_mutex_;
  CondVar sleep_cv_;
  rl::mutex idle_mutex_;
  CondVar idle_cv_;
  rl::mutex shutdown_mutex_;
  bool joined_ = false;
  int rejected = 0;
};

#include GROUP_INC

template <class S, int Threads, int Workers, int Items, SchedulerKind Kind>
struct Base : rl::test_suite<S, Threads> {
  std::unique_ptr<ThreadPoolModel> pool;
  std::unique_ptr<State> state;
  std::unique_ptr<Thread[]> outside;
  Item items[Items];
  void before() {
    pool = std::make_unique<ThreadPoolModel>(Workers, Kind);
    state = std::make_unique<State>();
    state->pool = pool.get();
    outside = std::make_unique<Thread[]>(Threads);
    for (auto& t : per_thread)
      t = PerThread{};
    for (auto& i : items) {
      i.value($) = 0;
      i.runs = 0;
      i.group = nullptr;
    }
  }
  void thread(unsigned i) {
    if (i < Workers) {
      pool->worker_loop(i);
      pool->threads_[i].exit();
    } else {
      static_cast<S*>(this)->user(i - Workers);
      outside[i].exit();
    }
  }
  void join_user(int i) { outside[Workers + i].join(); }
  void post(int i) { pool->post(Task(&items[i])); }
  void run_in_group(int i) {
    items[i].group = state.get();
    state->outstanding.fetch_add(1, rl::mo_relaxed);
    post(i);
  }
  void wait_group() {
    TaskGroup group;
    group.pool_ = pool.get();
    group.state_ = state.get();
    group.wait_impl();
  }
  void expect_done(int i) { RL_ASSERT(items[i].value($) == 1); }
  void after() {
    int ran = 0;
    for (auto& i : items)
      ran += i.runs;
    RL_ASSERT(ran + pool->rejected == Items);
    RL_ASSERT(pool->queued_.load(rl::mo_relaxed) == 0);
    RL_ASSERT(pool->pending_.load(rl::mo_relaxed) == 0);
    RL_ASSERT(pool->sleeping_.load(rl::mo_relaxed) == 0);
    outside.reset();
    state.reset();
    pool.reset();
  }
};
constexpr auto stealing = SchedulerKind::work_stealing;
constexpr auto central = SchedulerKind::central_queue;

// One worker sleeps and is woken for each task, then the pool shuts down.
struct Idle : Base<Idle, 2, 1, 2, central> {
  void user(int) {
    post(0);
    pool->wait_idle();
    expect_done(0);
    post(1);
    pool->wait_idle();
    expect_done(1);
    pool->shutdown();
  }
};
// Two workers sleep; the task may be stolen; both must stop.
struct Steal : Base<Steal, 3, 2, 1, stealing> {
  void user(int) {
    post(0);
    pool->wait_idle();
    expect_done(0);
    pool->shutdown();
  }
};
// A thread waits for a group while a worker runs its tasks.
struct Group : Base<Group, 2, 1, 2, central> {
  void user(int) {
    run_in_group(0);
    run_in_group(1);
    wait_group();
    expect_done(0);
    expect_done(1);
    pool->shutdown();
  }
};
// A post races with shutdown: the task runs or is rejected, never lost.
struct Late : Base<Late, 3, 1, 1, central> {
  void user(int i) {
    if (i == 0)
      post(0);
    else
      pool->shutdown();
  }
};
// A group waiter shares the wake-up channel with the workers, so it can receive
// the wake-up for an unrelated task just as its own group finishes. The group's
// last task has already been taken by a helper thread, which finishes it here.
// To see the unrelated task run, no later post or shutdown may hide a lost one.
struct Swallow : Base<Swallow, 4, 1, 1, central> {
  void before() {
    Base::before();
    state->outstanding.store(1, rl::mo_relaxed);
  }
  void user(int i) {
    if (i == 0) {
      wait_group();
    } else if (i == 1) {
      TaskGroup::finish(*state);
    } else {
      post(0);
      pool->wait_idle();
      join_user(0);
      join_user(1);
      expect_done(0);
      pool->shutdown();
    }
  }
};

template <class T>
bool run(const char* n, const char* mode, unsigned long long k) {
  rl::test_params p;
  // See deque_model.cpp for why this is not a string stream.
  std::ostream silent(nullptr);
  std::ostream& os = getenv("TRACE") ? std::cout : silent;
  p.output_stream = &os;
  p.progress_stream = &os;
  if (!strcmp(mode, "bound")) {
    p.search_type = rl::sched_bound;
    p.context_bound = (unsigned)k;
  } else {
    p.search_type = rl::sched_random;
    p.iteration_count = k;
  }
  bool ok = rl::simulate<T>(p);
  printf("%s %s %llu: %s executions=%llu\n", n, mode, k,
         ok ? "ok" : rl::test_result_str(p.test_result), (unsigned long long)p.stop_iteration);
  return ok;
}
int main(int, char** v) {
  std::string s = v[1];
  unsigned long long k = strtoull(v[3], 0, 10);
  if (s == "Idle")
    return !run<Idle>("Idle", v[2], k);
  if (s == "Steal")
    return !run<Steal>("Steal", v[2], k);
  if (s == "Group")
    return !run<Group>("Group", v[2], k);
  if (s == "Late")
    return !run<Late>("Late", v[2], k);
  return !run<Swallow>("Swallow", v[2], k);
}
