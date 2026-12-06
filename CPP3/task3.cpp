// copy-and-swap реализован в operator=(const Draft& other) через временную копию temp и метод swap.
// move-and-swap реализован в operator=(Draft&& other) через перемещение во временный temp и метод swap.
// При самоперемещении (move a a) содержимое черновика остаётся прежним без потерь и утечек памяти,
// дальнейший append и show работают штатно. При обычном move b a источник a становится пустым.
// НЕЙРОСЛОП!!!!

#include <cstring>
#include <iostream>
#include <map>
#include <string>
#include <utility>

class Draft {
public:
    Draft()
        : data_(nullptr), size_(0), capacity_(0) {}

    ~Draft() {
        delete[] data_;
    }

    // конструктор копирования
    Draft(const Draft& other)
        : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {
        if (other.data_ != nullptr) {
            data_ = new char[capacity_];
            std::memcpy(data_, other.data_, size_ + 1);
        }
    }

    // меняем поля двух объектов местами
    void swap(Draft& other) noexcept {
        std::swap(data_, other.data_);
        std::swap(size_, other.size_);
        std::swap(capacity_, other.capacity_);
    }

    // copy-and-swap
    Draft& operator=(const Draft& other) {
        Draft temp(other);
        swap(temp);
        return *this;
    }

    // конструктор перемещения
    Draft(Draft&& other) noexcept
        : data_(other.data_), size_(other.size_), capacity_(other.capacity_) {
        other.data_ = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // move-and-swap
    Draft& operator=(Draft&& other) noexcept {
        Draft temp(std::move(other));
        swap(temp);
        return *this;
    }

    void append(const char* s) {
        if (s == nullptr) {
            return;
        }
        size_t addLen = std::strlen(s);
        if (addLen == 0) {
            return;
        }

        size_t newSize = size_ + addLen;
        if (newSize + 1 > capacity_) {
            size_t newCap = 16;
            if (capacity_ > 0) {
                newCap = capacity_;
            }
            while (newCap < newSize + 1) {
                newCap *= 2;
            }
            char* newData = new char[newCap];
            if (data_ != nullptr) {
                std::memcpy(newData, data_, size_);
            }
            delete[] data_;
            data_ = newData;
            capacity_ = newCap;
        }

        std::memcpy(data_ + size_, s, addLen + 1);
        size_ = newSize;
    }

    void append(const std::string& s) {
        append(s.c_str());
    }

    void clear() {
        delete[] data_;
        data_ = nullptr;
        size_ = 0;
        capacity_ = 0;
    }

    friend std::ostream& operator<<(std::ostream& out, const Draft& d) {
        if (d.data_ == nullptr or d.size_ == 0) {
            return out << "(empty)";
        }
        return out << d.data_;
    }

private:
    char* data_;
    size_t size_;
    size_t capacity_;
};

int main() {
    std::map<std::string, Draft> drafts;
    std::string cmd;

    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }

        if (cmd == "new") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            drafts[name] = Draft();

        } else if (cmd == "append") {
            std::string name;
            std::string text;
            if (!(std::cin >> name >> text)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (drafts.find(name) == drafts.end()) {
                std::cout << "error" << "\n";
                continue;
            }
            drafts[name].append(text);

        } else if (cmd == "copy") {
            std::string dst;
            std::string src;
            if (!(std::cin >> dst >> src)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (drafts.find(dst) == drafts.end() or drafts.find(src) == drafts.end()) {
                std::cout << "error" << "\n";
                continue;
            }
            drafts[dst] = drafts[src];

        } else if (cmd == "move") {
            std::string dst;
            std::string src;
            if (!(std::cin >> dst >> src)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (drafts.find(dst) == drafts.end() or drafts.find(src) == drafts.end()) {
                std::cout << "error" << "\n";
                continue;
            }
            drafts[dst] = std::move(drafts[src]);

        } else if (cmd == "show") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (drafts.find(name) == drafts.end()) {
                std::cout << "error" << "\n";
                continue;
            }
            std::cout << drafts[name] << "\n";

        } else {
            std::cout << "error" << "\n";
        }
    }
}
