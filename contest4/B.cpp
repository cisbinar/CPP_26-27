#include <iomanip>
#include <iostream>
#include <string>
#include <vector>

const int cMaxDist = 42195;
const int cMaxRunners = 100005;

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
  int q = 0;
  std::cin >> q;

  std::vector<int> dist(cMaxRunners, 0);
  FenwickTree tr(cMaxDist + 1);
  int act = 0;

  for (int i = 1; i <= q; i++) {
    std::string tek;
    std::cin >> tek;
    if (tek == "RUN") {
      int num = 0;
      int pos = 0;
      std::cin >> num >> pos;
      if (dist[num] != pos) {
        if (dist[num] > 0) {
          tr.Update(dist[num], -1);
        } else {
          act++;
        }
        tr.Update(pos, 1);
        dist[num] = pos;
      }
    } else {
      int num = 0;
      std::cin >> num;
      int pos = dist[num];
      if (pos == 0) {
        std::cout << 0 << '\n';
      } else if (act == 1) {
        std::cout << 1 << '\n';
      } else {
        double pref = 0;
        pref = tr.Query(pos - 1);
        std::cout << std::fixed << std::setprecision(10);
        std::cout << pref / (act - 1) << '\n';
      }
    }
  }
  return 0;
}