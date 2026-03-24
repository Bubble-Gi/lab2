#include "tree/tree.h"
#include "iostream"
#include "tree/DFA.h"

int main() {
    Tree t;
    DFABuilder DFA;
    std::cout << "enter string: ";
    std::string str;
    std::cin >> str;

    try {
        //t.parsing(str);
        //t.ptintFP();
        DFA.make_tree(str);
        DFA.makeDFA();
        DFA.printDFA();
        DFA.minimization_by_Hopcroft();
    } catch (std::exception& e) {
        std::cout << e.what() << std::endl;
    }


    return 0;
}
