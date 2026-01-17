#include <chrono>
#include <iostream>
#include <mutex>
#include <thread>

std::mutex mtx1;
std::mutex mtx2;

void thread1() {
  mtx1.lock();
  std::cout << "Thread1: locked mtx1\n";

  std::this_thread::sleep_for(std::chrono::milliseconds(100));

  mtx2.lock();  // <-- ждём, пока thread2 отпустит mtx2 (но он не отпустит)
  std::cout << "Thread1: locked mtx2\n";

  mtx2.unlock();
  mtx1.unlock();
}

void thread2() {
  mtx2.lock();
  std::cout << "Thread2: locked mtx2\n";

  std::this_thread::sleep_for(std::chrono::milliseconds(100));

  mtx1.lock();  // <-- ждём, пока thread1 отпустит mtx1 (но он не отпустит)
  std::cout << "Thread2: locked mtx1\n";

  mtx1.unlock();
  mtx2.unlock();
}

int main() {
  std::thread t1(thread1);
  std::thread t2(thread2);

  t1.join();
  t2.join();
}
