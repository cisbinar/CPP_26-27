#include <iostream>

int main() {
  int n = 0;
  if (!(std::cin >> n)) {
    return 0;
  }
  int* h = new int[n];
  for (int i = 0; i < n; ++i) {
    std::cin >> h[i];
  }
  int* stack = new int[n + 1];
  int top = -1;
  long long mx = 0;
  for (int i = 0; i <= n; ++i) {
    int cur = 0;
    if (i != n) {
      cur = h[i];
    }
    while (top >= 0 && h[stack[top]] > cur) {
      int height = h[stack[top]];
      top--;
      int left = -1;
      if (top != -1) {
        left = stack[top];
      }
      int width = i - left - 1;

      long long area = static_cast<long long>(height) * width;
      if (area > mx) {
        mx = area;
      }
    }
    top++;
    stack[top] = i;
  }
  std::cout << mx << "\n";
  return 0;
}