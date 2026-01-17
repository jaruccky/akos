int main() {
  // __asm__ volatile("int3");
  __asm__ volatile("int $0x81");
  return 0;
}