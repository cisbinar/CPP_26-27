#include <iostream>
#include <vector>

int main() {
  int n = 0;
  std::cin >> n;

  std::vector<int> head(n + 1, 0);
  std::vector<int> val(n + 1, 0);
  std::vector<int> nxt(n + 1, 0);
  std::vector<int> mass(n + 1, 0);
  int cnt = 0;

  for (int i = 1; i <= n; i++) {
    int t = 0;
    int m = 0;
    std::cin >> t >> m;
    if (m > 0) {
      cnt++;
      head[i] = cnt;
      val[cnt] = m;
      nxt[cnt] = head[t];
      mass[i] = mass[t] + m;
    } else {
      head[i] = nxt[head[t]];
      mass[i] = mass[t] - val[head[t]];
    }
  }

  int ans = 0;
  for (int i = 0; i < n + 1; i++) {
    ans += mass[i];
  }

  std::cout << ans << '\n';

  return 0;
}