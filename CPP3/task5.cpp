//releaseEarly() в классе Guard досрочное очищение
//обнуляем указатель внутри стража, чтобы деструктор не освобождал его повторно

#include <iostream>
#include <map>
#include <stdexcept>
#include <string>
#include <utility>

class Resource {
public:
    std::string name;
    int active;

    Resource()
        : name(""), active(0) {}

    Resource(std::string n)
        : name(n), active(0) {}

    void lock() {
        active++;
        std::cout << "acquire " << name << " (active=" << active << ")" << "\n";
    }

    void unlock() {
        active--;
        std::cout << "release " << name << " (active=" << active << ")" << "\n";
    }
};

class Guard {
public:
    Guard(Resource* r)
        : res_(r) {
        if (res_ != nullptr) {
            res_->lock();
        }
    }

    ~Guard() {
        if (res_ != nullptr) {
            res_->unlock();
        }
    }

    Guard(const Guard&) = delete;
    Guard& operator=(const Guard&) = delete;

    Guard(Guard&& other) noexcept
        : res_(other.res_) {
        other.res_ = nullptr;
    }

    Guard& operator=(Guard&& other) noexcept {
        if (this != &other) {
            if (res_ != nullptr) {
                res_->unlock();
            }
            res_ = other.res_;
            other.res_ = nullptr;
        }
        return *this;
    }

    void releaseEarly() {
        if (res_ != nullptr) {
            res_->unlock();
            res_ = nullptr;
        }
    }

private:
    Resource* res_;
};

int main() {
    std::map<std::string, Resource> pool;
    std::string cmd;

    while (std::cin >> cmd) {
        if (cmd == "quit") {
            break;
        }

        if (cmd == "normal") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (pool.find(name) == pool.end()) {
                pool[name] = Resource(name);
            }
            {
                Guard g(&pool[name]);
                std::cout << "work with " << name << "\n";
            }

        } else if (cmd == "throw") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (pool.find(name) == pool.end()) {
                pool[name] = Resource(name);
            }
            try {
                Guard g(&pool[name]);
                std::cout << "work before error with " << name << "\n";
                throw std::runtime_error("fail");
            } catch (std::runtime_error e) {
                std::cout << "caught: " << e.what() << "\n";
            }

        } else if (cmd == "move") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (pool.find(name) == pool.end()) {
                pool[name] = Resource(name);
            }
            {
                Guard g1(&pool[name]);
                Guard g2 = std::move(g1);
                std::cout << "moved " << name << "\n";
            }

        } else if (cmd == "early") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (pool.find(name) == pool.end()) {
                pool[name] = Resource(name);
            }
            {
                Guard g(&pool[name]);
                g.releaseEarly();
                std::cout << "after early release of " << name << "\n";
            }

        } else if (cmd == "status") {
            std::string name;
            if (!(std::cin >> name)) {
                std::cout << "error" << "\n";
                continue;
            }
            if (pool.find(name) == pool.end()) {
                std::cout << "error" << "\n";
                continue;
            }
            std::cout << name << " active=" << pool[name].active << "\n";

        } else {
            std::cout << "error" << "\n";
        }
    }
}