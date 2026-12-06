#include <algorithm>
#include <iostream>
#include <stack>
#include <string>
#include <utility>

struct MinStack {
  std::stack<std::pair<int, int>> st;

  void Push(int val) {
      st.push({val, val});
  }

  void Pop() {
    if (!st.empty()) {
      st.pop();
    }
  }

  int Top() {
    return st.top().first;
  }

  int GetMin() {
    return st.top().second;
  }

  int Size() {
    return st.size();
  }

  bool Empty() {
    return st.empty();
  }
};

class MinQueue {
 private:
  MinStack s_in;
  MinStack s_out;

  void Transfer() {
    while (!s_in.Empty()) {
      s_out.Push(s_in.Top());
      s_in.Pop();
    }
  }

 public:
  void Enqueue(int x) {
    s_in.Push(x);
  }

  void Dequeue() {
    if (s_out.Empty()) {
      Transfer();
    }
    s_out.Pop();
  }

  int Front() {
    return s_out.Top();
  }

  int GetMin() {
    if (s_in.Empty()) {
      return s_out.GetMin();
    }
    if (s_out.Empty()) {
      return s_in.GetMin();
    }
    return std::min(s_in.GetMin(), s_out.GetMin());
  }

  int Size() {
    return s_in.Size() + s_out.Size();
  }

  void Clear() {
    while (!s_in.Empty()) {
      s_in.Pop();
    }
    while (!s_out.Empty()) {
      s_out.Pop();
    }
  }

  bool Empty() {
    return s_in.Empty() && s_out.Empty();
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  int n = 0;
  if (!(std::cin >> n)) {
    return 0;
  }

  MinQueue q;
  std::string command;

  for (int i = 0; i < n; ++i) {
    std::cin >> command;
    if (command == "enqueue") {
      int x = 0;
      std::cin >> x;
      q.Enqueue(x);
      std::cout << "ok\n";
    } else if (command == "dequeue") {
      q.Dequeue();
      std::cout << q.Front() << "\n";
      }
      else if (command == "front") {
      if (q.Empty()) {
        std::cout << "error\n";
      } else {
        std::cout << q.Front() << "\n";
      }
    } else if (command == "size") {
      std::cout << q.Size() << "\n";
    } else if (command == "clear") {
      q.Clear();
      std::cout << "ok\n";
    } else if (command == "min") {
      if (q.Empty()) {
        std::cout << "error\n";
      } else {
        std::cout << q.GetMin() << "\n";
      }
    }
  }

  return 0;
}