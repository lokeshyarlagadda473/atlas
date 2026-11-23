// memory_pools: the three Atlas allocators and allocation tracking.

#include <iostream>
#include <memory_resource>
#include <vector>

#include "atlas/atlas.hpp"

using namespace atlas;

struct Particle {
  double x, y, z;
  double mass;
};

int main() {
  // 1. FixedBlockPool: many objects of one size.
  memory::FixedBlockPool pool({.block_size = sizeof(Particle), .blocks_per_chunk = 256});
  std::vector<Particle*> particles;
  for (int i = 0; i < 1000; ++i) {
    particles.push_back(new (pool.allocate()) Particle{1.0 * i, 0, 0, 1.0});
  }
  for (Particle* p : particles) {
    p->~Particle();
    pool.deallocate(p);
  }
  const auto ps = pool.stats();
  std::cout << "FixedBlockPool: " << ps.allocations << " allocations from " << ps.chunks
            << " chunks, in_use=" << ps.in_use << '\n';

  // 2. Arena: bump allocation for scratch data with a common lifetime.
  memory::Arena arena;
  for (int frame = 0; frame < 3; ++frame) {
    double* scratch = arena.allocate_array<double>(10000);
    scratch[0] = frame;
    arena.reset();  // everything from this frame is released at once
  }
  std::cout << "Arena: reserved " << arena.bytes_reserved() << " bytes in " << arena.chunk_count()
            << " chunk(s)\n";

  // 3. BufferPool: reusable scratch buffers across iterations.
  memory::BufferPool buffers;
  for (int it = 0; it < 10; ++it) {
    memory::Buffer b = buffers.acquire(8 * 4096);
    b.as<double>()[0] = it;
  }
  const auto bs = buffers.stats();
  std::cout << "BufferPool: hits=" << bs.hits << " misses=" << bs.misses << '\n';

  // 4. TrackingResource: count allocations made through std::pmr containers.
  memory::TrackingResource tracker;
  {
    std::pmr::vector<double> v(&tracker);
    for (int i = 0; i < 1000; ++i)
      v.push_back(i);
  }
  const auto ts = tracker.stats();
  std::cout << "TrackingResource: " << ts.allocations << " allocations, peak " << ts.peak_bytes
            << " bytes, live " << ts.current_bytes << " bytes\n";
  return (ps.in_use == 0 && ts.current_bytes == 0 && bs.hits == 9) ? 0 : 1;
}
