//requires требует чтобы T и U можно было выводить и сравнивать через перегруженные операторы
//если вместо одного из значений вставить vector, то не должно скомпилится потому что vector нельзя выводить через <<
//я добавил метод swap который возвращает новую пару с переставленными местами полями

#include <iostream>
#include <string>
#include <vector>

template <typename T, typename U>
requires requires(std::ostream& out, T a, T b, U c, U d) {
    out << a;
    out << c;
    a == b;
    c == d;
}
class Pair {
public:
    T first;
    U second;

    Pair(T f, U s)
        : first(f), second(s) {}

    bool operator==(Pair other) const {
        return first == other.first and second == other.second;
    }

    Pair<U, T> swap() const {               //теперь умеем менять местами значения
        return Pair<U, T>(second, first);
    }

    friend std::ostream& operator<<(std::ostream& out, Pair p) {
        return out << "(" << p.first << ", " << p.second << ")";
    }
};

int main() {
    std::vector<Pair<std::string, int>> room;
    std::vector<Pair<int, std::string>> course;
    std::string cmd;

    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }

        if (cmd == "put") {
            std::string target;
            std::cin >> target;
            if (target == "room") {
                std::string name;
                std::string s;
                if (!(std::cin >> name >> s)) {
                    std::cout << "error" << "\n";
                    continue;
                }
                int aud = 0;
                try {
                    aud = std::stoi(s);
                } catch (...) {
                    std::cout << "error" << "\n";
                    continue;
                }
                room.push_back(Pair<std::string, int>(name, aud));
            } else if (target == "course") {
                std::string s;
                std::string title;
                if (!(std::cin >> s >> title)) {
                    std::cout << "error" << "\n";
                    continue;
                }
                int slot = 0;
                try {
                    slot = std::stoi(s);
                } catch (...) {
                    std::cout << "error" << "\n";
                    continue;
                }
                course.push_back(Pair<int, std::string>(slot, title));
            } else {
                std::cout << "error" << "\n";
            }

        } else if (cmd == "print") {
            std::string target;
            std::cin >> target;
            if (target == "room") {
                int n = room.size();
                for (int i = 0; i < n; i++) {
                    if (i > 0) {
                        std::cout << " ";
                    }
                    std::cout << room[i];
                }
                std::cout << std::endl;
            } else if (target == "course") {
                int n = course.size();
                for (int i = 0; i < n; i++) {
                    if (i > 0) {
                        std::cout << " ";
                    }
                    std::cout << course[i];
                }
                std::cout << "\n";
            } else {
                std::cout << "error" << "\n";
            }

        } else if (cmd == "find") {
            std::string target;
            std::cin >> target;
            if (target == "room") {
                std::string name;
                std::cin >> name;
                bool found = false;
                int n = room.size();
                for (int i = 0; i < n; i++) {
                    if (room[i].first == name) {
                        std::cout << room[i] << "\n";
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    std::cout << "error" << "\n";
                }
            } else {
                std::cout << "error" << "\n";
            }

        } else if (cmd == "eq") {
            std::string target;
            std::string s1;
            std::string s2;
            if (!(std::cin >> target >> s1 >> s2)) {
                std::cout << "error" << "\n";
                continue;
            }
            int i = 0;
            int j = 0;
            try {
                i = std::stoi(s1);
                j = std::stoi(s2);
            } catch (...) {
                std::cout << "error" << "\n";
                continue;
            }

            if (target == "room") {
                int n = room.size();
                if (i < 0 or i >= n or j < 0 or j >= n) {
                    std::cout << "error" << "\n";
                } else if (room[i] == room[j]) {
                    std::cout << "equal" << "\n";
                } else {
                    std::cout << "not equal" << "\n";
                }
            } else if (target == "course") {
                int n = course.size();
                if (i < 0 or i >= n or j < 0 or j >= n) {
                    std::cout << "error" << "\n";
                } else if (course[i] == course[j]) {
                    std::cout << "equal" << "\n";
                } else {
                    std::cout << "not equal" << "\n";
                }
            } else {
                std::cout << "error" << "\n";
            }

        } else {
            std::cout << "error" << "\n";
        }
    }
}