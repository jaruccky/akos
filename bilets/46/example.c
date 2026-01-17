#include <immintrin.h>

#include <chrono>
#include <iostream>
#include <vector>

// обычное сложение
void scalar_summ(const float* a, const float* b, float* c, int n) {
  for (int i = 0; i < n; ++i) {
    c[i] = a[i] + b[i];
  }
}

// SIMD сложение (AVX)
void simd_summ(const float* a, const float* b, float* c, int n) {
  int i = 0;
  for (; i + 8 <= n; i += 8) {
    __m256 va = _mm256_loadu_ps(a + i);
    __m256 vb = _mm256_loadu_ps(b + i);
    __m256 vc = _mm256_add_ps(va, vb);
    _mm256_storeu_ps(c + i, vc);
  }
  for (; i < n; ++i) c[i] = a[i] + b[i];
}

int main() {
  const int n = 1 << 24;  // ~16 млн элементов

  std::vector<float> a(n, 1.0f), b(n, 2.0f), c(n);

  // время scalar
  auto t1 = std::chrono::high_resolution_clock::now();
  scalar_summ(a.data(), b.data(), c.data(), n);
  auto t2 = std::chrono::high_resolution_clock::now();

  // время simd
  auto t3 = std::chrono::high_resolution_clock::now();
  simd_summ(a.data(), b.data(), c.data(), n);
  auto t4 = std::chrono::high_resolution_clock::now();

  double scalar_ms = std::chrono::duration<double, std::milli>(t2 - t1).count();
  double simd_ms = std::chrono::duration<double, std::milli>(t4 - t3).count();

  std::cout << "scalar: " << scalar_ms << " ms\n";
  std::cout << "simd  : " << simd_ms << " ms\n";
  std::cout << "speedup x" << (scalar_ms / simd_ms) << "\n";

  return 0;
}
