//filter_priority k оставляет только заявки с приоритетом >= k.

#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

class IsCourse {
public:
    int target;

    IsCourse(int c)
        : target(c) {}

    bool operator()(std::vector<int> r) const {
        return r[1] == target;
    }
};

std::vector<std::vector<int>> applyFilter(
    std::vector<std::vector<int>> list,
    std::function<bool(std::vector<int>)> keep
) {
    std::vector<std::vector<int>> res;
    int n = list.size();
    for (int i = 0; i < n; i++) {
        if (keep(list[i])) {
            res.push_back(list[i]);
        }
    }
    return res;
}

int main() {
    std::vector<std::vector<int>> list;
    std::string cmd;

    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }

        if (cmd == "add") {
            std::string s1;
            std::string s2;
            std::string s3;
            if (!(std::cin >> s1 >> s2 >> s3)) {
                std::cout << "error" << "\n";
                continue;
            }
            int id = 0;
            int course = 0;
            int priority = 0;
            try {
                id = std::stoi(s1);
                course = std::stoi(s2);
                priority = std::stoi(s3);
            } catch (...) {
                std::cout << "error" << "\n";
                continue;
            }
            list.push_back({id, course, priority});

        } else if (cmd == "print") {
            if (list.empty()) {
                std::cout << "(empty)" << "\n";
            } else {
                int n = list.size();
                for (int i = 0; i < n; i++) {
                    if (i > 0) {
                        std::cout << " ";
                    }
                    std::cout << list[i][0] << ":" << list[i][1] << ":" << list[i][2];
                }
                std::cout << "\n";
            }

        } else if (cmd == "filter_course") {
            std::string s;
            if (!(std::cin >> s)) {
                std::cout << "error" << "\n";
                continue;
            }
            int c = 0;
            try {
                c = std::stoi(s);
            } catch (...) {
                std::cout << "error" << "\n";
                continue;
            }
            list = applyFilter(list, IsCourse(c));

        } else if (cmd == "sort_priority") {
            std::sort(list.begin(), list.end(), [](std::vector<int> a, std::vector<int> b) {
                return a[2] > b[2];
            });

        } else if (cmd == "filter_priority") {
            std::string s;
            if (!(std::cin >> s)) {
                std::cout << "error" << "\n";
                continue;
            }
            int k = 0;
            try {
                k = std::stoi(s);
            } catch (...) {
                std::cout << "error" << "\n";
                continue;
            }
            auto checkPriority = [k](std::vector<int> r) {
                return r[2] >= k;
            };
            list = applyFilter(list, checkPriority);

        } else {
            std::cout << "error" << "\n";
        }
    }
}