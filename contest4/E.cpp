#include <iostream>
#include <vector>

struct FenwickTree {
  std::vector<int> tree;
  int n;

  explicit FenwickTree(int size) {
    n = size;
    tree.assign(n + 1, 0);
  }

  void Update(int idx, int val) {
    for (; idx <= n; idx += idx & -idx) {
      tree[idx] += val;
    }
  }

  int Query(int idx) {
    int sum = 0;
    for (; idx > 0; idx -= idx & -idx) {
      sum += tree[idx];
    }
    return sum;
  }
};

int main() {
  int x = 0;
  int cnt = 0;
  std::vector<int> k;
  while (std::cin >> x) {
    k.push_back(x);
    cnt++;
  }

  FenwickTree tr1(cnt);
  for (int i = 1; i <= cnt; i++) {
    tr1.Update(i, 1);
  }

  std::vector<int> position(cnt);
  for (int i = 1; i <= cnt; i++) {
    int tek = k[i - 1] + 1;
    int left = 1;
    int right = cnt;
    while (left < right) {
      int mid = (left + right) / 2;
      if (tr1.Query(mid) >= tek) {
        right = mid;
      } else {
        left = mid + 1;
      }
    }
    position[i - 1] = left;
    tr1.Update(left, -1);
  }

  FenwickTree tr2(cnt);
  std::vector<int> ans(cnt);
  for (int i = 0; i < cnt; i++) {
    ans[position[i] - 1] = i - tr2.Query(position[i]);
    tr2.Update(position[i], 1);
  }

  for (int i = 0; i < cnt; i++) {
    std::cout << ans[i] << ' ';
  }

  return 0;
}