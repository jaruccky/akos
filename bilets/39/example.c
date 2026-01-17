int main() {
  int x = 7;
  int result;

  if (x > 5) {
    result = 1;
  } else {
    result = 0;
  }

  int i = 0;
  int sum1 = 0;

  while (i < 5) {
    sum1 += i;
    i++;
  }

  int sum2 = 0;

  for (int j = 1; j <= 10; j++) {
    sum2 += j;
  }

  return result + sum1 + sum2;
}
