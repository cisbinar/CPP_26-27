#include <iostream>
#include <string>
#include <cstring>
#include <cstdlib>
#include <sstream>
#include <stack>

int main() {
    std::string s;
    std::getline(std::cin, s);
    std::stringstream ss(s);
    std::string c;
    std::stack<int> st;
    while (ss >> c) {
        if (c == "*" or c == "+" or c == "-") {
            if (c == "*") {
                int a = st.top();
                st.pop();
                int b = st.top();
                st.pop();
                st.push(b*a);
            }
            if (c == "+") {
                int a = st.top();
                st.pop();
                int b = st.top();
                st.pop();
                st.push(b+a);
            }
            if (c == "-") {
                int a = st.top();
                st.pop();
                int b = st.top();
                st.pop();
                st.push(b-a);
            }
        } else {
            int num = std::stoi(c);
            st.push(num);
        }
    }
    std::cout << st.top();
    return 0;
}