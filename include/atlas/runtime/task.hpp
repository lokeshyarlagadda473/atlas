#pragma once

/// @file task.hpp
/// Task: a move-only, type-erased `void()` callable (a C++20 stand-in for
/// std::move_only_function, which is C++23).

#include <memory>
#include <type_traits>
#include <utility>

namespace atlas::runtime {

namespace detail {
struct TaskAccess;
}

class Task {
 public:
  Task() noexcept = default;

  template <class F>
    requires(!std::is_same_v<std::decay_t<F>, Task> && std::is_invocable_v<std::decay_t<F>&>)
  Task(F&& f)  // NOLINT(google-explicit-constructor)
      : impl_(std::make_unique<Model<std::decay_t<F>>>(std::forward<F>(f))) {}

  Task(Task&&) noexcept = default;
  Task& operator=(Task&&) noexcept = default;
  Task(const Task&) = delete;
  Task& operator=(const Task&) = delete;
  ~Task() = default;

  [[nodiscard]] bool valid() const noexcept { return impl_ != nullptr; }
  explicit operator bool() const noexcept { return valid(); }

  /// Invokes the callable. Precondition: valid().
  void operator()() { impl_->call(); }

 private:
  friend struct detail::TaskAccess;
  struct Concept {
    virtual ~Concept() = default;
    virtual void call() = 0;
  };
  template <class F>
  struct Model final : Concept {
    explicit Model(F&& f) : fn(std::move(f)) {}
    explicit Model(const F& f) : fn(f) {}
    void call() override { fn(); }
    F fn;
  };

  std::unique_ptr<Concept> impl_;
};

namespace detail {
/// Runtime-internal: moves a Task's callable in and out of a raw pointer so
/// lock-free queues can store one word per task without a second allocation.
struct TaskAccess {
  [[nodiscard]] static void* release(Task& t) noexcept { return t.impl_.release(); }
  [[nodiscard]] static Task adopt(void* p) noexcept {
    Task t;
    t.impl_.reset(static_cast<Task::Concept*>(p));
    return t;
  }
};
}  // namespace detail

}  // namespace atlas::runtime
