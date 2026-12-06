#include <algorithm>
#include <iostream>
#include <vector>

struct SegmentTree {
  std::vector<int> tree;
  int n;

  explicit SegmentTree(int size) {
    n = size;
    tree.assign(4 * n, 0);
  }

  void Build(const std::vector<int>& a, int node, int start, int end) {
    if (start == end) {
      tree[node] = a[start];
      return;
    }
    int mid = (start + end) / 2;
    Build(a, 2 * node, start, mid);
    Build(a, 2 * node + 1, mid + 1, end);
    tree[node] = std::max(tree[2 * node], tree[2 * node + 1]);
  }

  void Build(const std::vector<int>& a) { Build(a, 1, 1, n); }

  void Update(int idx, int val, int node, int start, int end) {
    if (start == end) {
      tree[node] = val;
      return;
    }
    int mid = (start + end) / 2;
    if (idx <= mid) {
      Update(idx, val, 2 * node, start, mid);
    } else {
      Update(idx, val, 2 * node + 1, mid + 1, end);
    }
    tree[node] = std::max(tree[2 * node], tree[2 * node + 1]);
  }

  void Update(int idx, int val) { Update(idx, val, 1, 1, n); }

  int Query(int l, int r, int node, int start, int end) {
    if (r < start || end < l) {
      return 0;
    }
    if (l <= start && end <= r) {
      return tree[node];
    }
    int mid = (start + end) / 2;
    return std::max(Query(l, r, 2 * node, start, mid),
                    Query(l, r, 2 * node + 1, mid + 1, end));
  }

  int Query(int l, int r) { return Query(l, r, 1, 1, n); }

  int Find(int l, int x, int node, int start, int end) {
    if (end < l || tree[node] < x) {
      return -1;
    }
    if (start == end) {
      return start;
    }
    int mid = (start + end) / 2;
    int left = Find(l, x, 2 * node, start, mid);
    if (left != -1) {
      return left;
    }
    return Find(l, x, 2 * node + 1, mid + 1, end);
  }

  int Find(int l, int x) { return Find(l, x, 1, 1, n); }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  int n = 0;
  int q = 0;
  std::cin >> n >> q;

  std::vector<int> a(n + 1);
  for (int i = 1; i <= n; i++) {
    std::cin >> a[i];
  }

  SegmentTree tr(n);
  tr.Build(a);

  for (int p = 0; p < q; p++) {
    int req = 0;
    std::cin >> req;
    if (req == 0) {
      int i = 0;
      int x = 0;
      std::cin >> i >> x;
      tr.Update(i, x);
    } else {
      int i = 0;
      int x = 0;
      std::cin >> i >> x;
      std::cout << tr.Find(i, x) << '\n';
    }
  }

  return 0;
}