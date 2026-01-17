#include <iostream>
#include <mutex>
#include <thread>
#include <vector>

std::vector<int> data;
std::mutex mtx;

void add_numbers(int start, int count) {
  for (int i = 0; i < count; ++i) {
    mtx.lock();                 
    data.push_back(start + i);  
    mtx.unlock();
  }
}

int main() {
  std::thread t1(add_numbers, 0, 5);
  std::thread t2(add_numbers, 100, 5);

  t1.join();
  t2.join();

  for (int x : data) std::cout << x << " ";
  std::cout << "\n";
}
