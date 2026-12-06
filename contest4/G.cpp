#include <algorithm>
#include <iostream>
#include <map>
#include <vector>

struct FenwickTree {
  std::vector<long long> tree;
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

  long long Query(int idx) {
    long long sum = 0;
    for (; idx > 0; idx -= idx & -idx) {
      sum += tree[idx];
    }
    return sum;
  }
};

int main() {
  int q = 0;
  std::cin >> q;

  std::vector<std::pair<char, int>> requests(q);
  std::vector<int> coord;
  for (int i = 0; i < q; i++) {
    char op;
    int x = 0;
    std::cin >> op >> x;
    requests[i] = {op, x};
    coord.push_back(x);
  }

  std::sort(coord.begin(), coord.end());
  coord.erase(std::unique(coord.begin(), coord.end()), coord.end());
  int m = coord.size();

  std::map<int, int> newcoord;
  for (int i = 0; i < m; i++) {
    newcoord[coord[i]] = i + 1;
  }

  FenwickTree tr(m);
  for (int i = 0; i < q; i++) {
    std::pair curr = requests[i];
    if (curr.first == '+') {
      tr.Update(newcoord[curr.second], curr.second);
    } else {
      std::cout << tr.Query(newcoord[curr.second]) << '\n';
    }
  }
  
  return 0;
}