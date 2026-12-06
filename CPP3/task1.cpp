//avg считает средний балл по журналу, если пусто то кидаем исключение пустоты

#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class LabError : public std::runtime_error {
public:
    LabError(const std::string& msg)
        : std::runtime_error(msg) {} // получает соо от других классов ошибок
};

class ParseError : public LabError {
public:
    ParseError()
        : LabError("Unknown command") {}
};

class RangeError : public LabError {
public:
    RangeError()
        : LabError("Score out of range") {}
};

class StateError : public LabError {
public:
    StateError()
        : LabError("Nothing to undo") {}
};

void avg(std::vector<std::pair<int, int>> journal) {
    double sum = 0.0;
    if (journal.empty()) {
        throw StateError();
    } else {
        int len = journal.size();
        for (int i = 0; i < len; i++) {
            sum += journal[i].second;
        }
        std::cout << sum / len << "\n";
    }
}

int main() {
    std::vector<std::pair<int, int>> journal;
    std::string cmd;
    while (std::cin >> cmd) {
        if (cmd == "stop") {
            break;
        }

        try {
            if (cmd == "add") {
                std::string s1;
                std::string s2;
                if (!(std::cin >> s1 >> s2)) {
                    throw ParseError();
                }
                int id = 0;
                int score = 0;
                try {
                    id = std::stoi(s1);
                    score = std::stoi(s2);
                } catch (...) {
                    throw ParseError();
                }
                if (score < 0 or score > 10) {
                    throw RangeError();
                }
                journal.push_back({id, score});
            } else if (cmd == "undo") {
                if (journal.empty()) {
                    throw StateError();
                }
                journal.pop_back();
            } else if (cmd == "list") {
                if (journal.empty()) {
                    std::cout << "(empty)" << '\n';
                } else {
                    int n = journal.size();
                    for (int i = 0; i < n; i++) {
                        std::cout << journal[i].first << ":" << journal[i].second << " ";
                    }
                    std::cout << '\n';
                }
            } else if (cmd == "avg") {
                avg(journal);
            } else {
                throw ParseError();
            }
        } catch (LabError e) {
            std::cout << "error: " << e.what() << "\n";
        }
    }
}