// linux_futex_mutex.hpp
#pragma once

#include <linux/futex.h>
#include <sys/syscall.h>
#include <unistd.h>

#include <atomic>
#include <cerrno>
#include <cstdint>

class futex_mutex {
  std::atomic<int32_t> state{0};

  static int futex_wait(std::atomic<int32_t>* addr, int32_t expected) {
    // FUTEX_WAIT sleeps only if *addr == expected at the moment of the call
    return static_cast<int>(syscall(SYS_futex, reinterpret_cast<int32_t*>(addr),
                                    FUTEX_WAIT, expected, nullptr, nullptr, 0));
  }

  static int futex_wake(std::atomic<int32_t>* addr, int32_t count) {
    return static_cast<int>(syscall(SYS_futex, reinterpret_cast<int32_t*>(addr),
                                    FUTEX_WAKE, count, nullptr, nullptr, 0));
  }

 public:
  futex_mutex() = default;
  futex_mutex(const futex_mutex&) = delete;
  futex_mutex& operator=(const futex_mutex&) = delete;

  void lock() {
    int32_t expected = 0;
    // Fast path: 0 -> 1
    if (state.compare_exchange_strong(expected, 1, std::memory_order_acquire))
      return;

    // Slow path: mark contended and sleep
    for (;;) {
      int32_t v = state.load(std::memory_order_relaxed);

      // If locked but not marked contended, try 1 -> 2
      if (v == 1) {
        if (state.compare_exchange_strong(v, 2, std::memory_order_acquire)) {
          // now contended, fallthrough to wait
        }
        continue;
      }

      // If we see 0, try to acquire (prefer grabbing without sleeping)
      if (v == 0) {
        expected = 0;
        if (state.compare_exchange_strong(expected, 2,
                                          std::memory_order_acquire)) {
          // acquire while keeping "contended" bit (so unlock wakes)
          return;
        }
        continue;
      }

      // v == 2 : wait until state changes from 2
      int rc = futex_wait(&state, 2);
      (void)rc;
      // futex_wait can return -1 with EAGAIN (value changed), EINTR, etc.
      // Loop handles spurious wakeups / signals.
    }
  }

  bool try_lock() {
    int32_t expected = 0;
    return state.compare_exchange_strong(expected, 1,
                                         std::memory_order_acquire);
  }

  void unlock() {
    // Release: if we were uncontended (state==1), just set to 0.
    // If contended (state==2), set to 0 and wake one waiter.
    int32_t v = state.exchange(0, std::memory_order_release);
    if (v == 2) {
      futex_wake(&state, 1);
    }
  }
};
