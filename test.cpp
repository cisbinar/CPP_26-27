#include <iostream>
#include <stdexcept>
#include <string>
using namespace std;
 
class DivError : public runtime_error {
public:
    DivError()
        : runtime_error("division by zero") {}
};
 
double divide(int a, int b) {
    if (b == 0) throw DivError();
    return 1.0 * a / b;
}
 
int main() {
    try {
        cout << divide(5, 0) << endl;
    } catch (const DivError& e) {
        cout << "DivError: " << e.what() << endl;
    } catch (const exception& e) {
        cout << e.what() << endl;
    }
    return 0;
}