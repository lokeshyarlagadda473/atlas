#pragma once

/// @file task_graph.hpp
/// Directed acyclic task graphs with dependency-driven execution.
///
/// A TaskGraph is built single-threaded (add_task / add_dependency are not
/// thread-safe) and may then be run any number of times. During run(), a
/// node starts only after all of its predecessors have finished; nodes
/// whose predecessors are complete run concurrently on the pool.
///
/// If a node throws, nodes that have not started are skipped and run()
/// rethrows the first exception after in-flight nodes finish.

#include <chrono>
#include <cstddef>
#include <functional>
#include <limits>
#include <string>
#include <vector>

#include "atlas/core/result.hpp"
#include "atlas/runtime/thread_pool.hpp"

namespace atlas::runtime {

struct NodeTiming {
  std::chrono::nanoseconds start{0};  ///< relative to the start of run()
  std::chrono::nanoseconds end{0};
  /// Worker index that executed the node, or no_worker for a helping thread.
  std::size_t worker = no_worker;
  bool executed = false;

  static constexpr std::size_t no_worker = std::numeric_limits<std::size_t>::max();
};

struct GraphRunReport {
  std::chrono::nanoseconds wall_time{0};
  std::size_t nodes_executed = 0;
  std::vector<NodeTiming> nodes;  ///< indexed by node id

  /// Longest chain of executed node durations along dependency edges
  /// (lower bound on wall time with infinite workers). Computed by run().
  std::chrono::nanoseconds critical_path{0};
};

class TaskGraph {
 public:
  using NodeId = std::size_t;

  /// Adds a node and returns its id (ids are dense, starting at 0).
  NodeId add_task(std::function<void()> fn, std::string name = {});

  /// Declares that `after` may start only once `before` has finished.
  /// Throws AtlasError(invalid_argument) for unknown ids or self-edges.
  void add_dependency(NodeId before, NodeId after);

  [[nodiscard]] std::size_t size() const noexcept { return nodes_.size(); }
  [[nodiscard]] std::size_t num_dependencies() const noexcept { return num_edges_; }
  [[nodiscard]] const std::string& name(NodeId id) const;
  [[nodiscard]] const std::vector<NodeId>& successors(NodeId id) const;

  /// Kahn topological order, or ErrorCode::cycle_detected.
  [[nodiscard]] Result<std::vector<NodeId>> topological_order() const;
  [[nodiscard]] Status validate() const { return topological_order().status(); }

  /// Executes the graph on `pool`. Throws AtlasError(cycle_detected) if the
  /// graph has a cycle, or rethrows the first exception thrown by a node.
  GraphRunReport run(ThreadPool& pool) const;

  /// Executes the graph on the calling thread in topological order.
  GraphRunReport run_sequential() const;

 private:
  struct Node {
    std::function<void()> fn;
    std::string name;
    std::vector<NodeId> successors;
    std::size_t num_predecessors = 0;
  };

  void check_id(NodeId id) const;
  void compute_critical_path(GraphRunReport& report) const;

  std::vector<Node> nodes_;
  std::size_t num_edges_ = 0;
};

}  // namespace atlas::runtime
