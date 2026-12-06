#include <algorithm>
#include <iostream>
#include <map>
#include <utility>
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
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);
  int n = 0;
  std::cin >> n;
  std::vector<std::pair<int, int>> requests(n);
  std::vector<int> coord;

  for (int i = 0; i < n; i++) {
    int left = 0;
    int right = 0;
    std::cin >> left >> right;
    requests[i] = {left, right};
    coord.push_back(right);
  }

  std::sort(coord.begin(), coord.end());
  coord.erase(std::unique(coord.begin(), coord.end()), coord.end());
  int m = coord.size();
  for (int i = 0; i < n; i++) {
    requests[i].second = -requests[i].second;
  }
  std::sort(requests.begin(), requests.end());
  for (int i = 0; i < n; i++) {
    requests[i].second = -requests[i].second;
  }

  std::map<int, int> newcoord;
  for (int i = 0; i < m; i++) {
    newcoord[coord[i]] = i + 1;
  }

  FenwickTree tr(m);
  long long ans = 0;

  for (int i = 0; i < n; i++) {
    std::pair<int, int> curr = requests[i];
    ans += i - tr.Query(newcoord[curr.second] - 1);
    tr.Update(newcoord[curr.second], 1);
  }

  for (int i = 0; i < n;) {
    int j = i + 1;
    long long diff = 0;
    while ((j < n) and (requests[i] == requests[j])) {
      diff++;
      j++;
    }
    ans -= (diff * (diff + 1) / 2);
    i = j;
  }
  std::cout << ans << '\n';
  return 0;
}