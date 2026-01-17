#include <algorithm>
#include <chrono>
#include <cstdint>
#include <iostream>
#include <random>
#include <vector>

static volatile std::uint64_t sink = 0;

template <class F>
static double bench_s(F&& f) {
  auto t0 = std::chrono::high_resolution_clock::now();
  f();
  auto t1 = std::chrono::high_resolution_clock::now();
  std::chrono::duration<double> dt = t1 - t0;  // секунды
  return dt.count();
}

int main() {
  constexpr std::size_t N = 20'000'000;
  std::vector<int> a(N);

  std::mt19937 rng(123);
  std::uniform_int_distribution<int> dist(0, 255);
  for (auto& x : a) x = dist(rng);

  auto run = [&](const char* name) {
    std::uint64_t sum = 0;
    for (std::size_t i = 0; i < N; ++i) {
      if (a[i] < 128) sum += a[i];
    }
    sink = sum;
    std::cout << name << ": " << sum << "\n";
  };

  // Перемешанные данные
  double t_rand = bench_s([&] { run("random"); });

  // Отсортированные данные
  std::sort(a.begin(), a.end());
  double t_sorted = bench_s([&] { run("sorted"); });

  std::cout << "time random : " << t_rand << " s\n";
  std::cout << "time sorted : " << t_sorted << " s\n";
}

// // C++20
// if (condition) [[likely]] {
//     // вероятная ветка
// }
// if (condition) [[unlikely]] {
//     // маловероятная ветка
// }
