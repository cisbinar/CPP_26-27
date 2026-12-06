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
  int n = 0;
  int k = 0;
  std::cin >> n;

  std::vector<int> arr(n+1, 0);
  FenwickTree tr(n);
  for (int i = 1; i <= n; i++) {
    std::cin >> arr[i];
    if (i % 2 == 1) {
      k = -1;
    } else {
      k = 1;
    }
    tr.Update(i, arr[i] * k);
  }

  int q = 0;
  std::cin >> q;
  for (int i = 0; i < q; i++) {
    int op = 0;
    std::cin >> op;
    if (op == 0) {
      int pos = 0;
      int val = 0;
      if (pos % 2 == 1) {
        k = -1;
      } else {
        k = 1;
      }
      std::cin >> pos >> val;
      tr.Update(pos, val * k - arr[pos] * k);
      arr[pos] = val;
    } else {
      int left = 0;
      int right = 0;
      std::cin >> left >> right;
      int sm = tr.Query(right) - tr.Query(left - 1);
      if (left % 2 == 1) {
        sm = sm * (-1);
      }
      std::cout << sm << "\n";
    }
  }
  return 0;
}