#include "tree/tree.h"
#include "iostream"

int main() {
    Tree t;
    std::cout << "enter string: ";
    std::string str;
    std::cin >> str;

    try {
        t.parsing(str);
    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
    }
    std::cout << "5" << std::endl;
    return 0;
}
