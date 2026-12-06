#include <iostream>
#include <string>
#include <vector>

int main() {
  int n = 0;
  std::cin >> n;
  std::vector<std::string> name(n + 1);
  for (int i = 1; i <= n; i++) {
    std::cin >> name[i];
  }
  std::vector<int> next(n + 1);
  for (int i = 1; i <= n; i++) {
    next[i] = i + 1;
  }
  std::vector<int> prev(n + 1);
  for (int i = 1; i <= n; i++) {
    prev[i] = i - 1;
  }
  next[n] = 1;
  prev[1] = n;
  for (int i = 0; i < n - 3; i++) {
    int tek = 0;
    std::cin >> tek;
    int l = prev[tek];
    int r = next[tek];
    std::cout << name[l] << ' ' << name[r] << '\n';
    next[l] = r;
    prev[r] = l;
  }
  return 0;
}