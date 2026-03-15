#include "tree.h"
#include <cctype>
#include <iostream>
#include <string>

//1 самый низкий, 2 средний, 3 высокий
int Tree::priority(char &c) {
    switch (c) {
        case '|' :  return 1;
        case '.' : return 2;
        case '*' : return 3;
        case '+' : return 3;
        default: return 0;
    }
}

std::unique_ptr<Node> Tree::make_e_node(char& ch) {
    std::unique_ptr<Node> n(new Node());
    n->type = EPSILON;
    n->left = nullptr;
    n->right = nullptr;
    n->operand = ch;
    n->nullable = true;
    n->firstpos = {};
    n->lastpos = {};
    return n;
    //Operands.push(std::move(n));
}

std::unique_ptr<Node> Tree::make_a_node(char& ch) {
    std::unique_ptr<Node> n(new Node());
    n->type = A;
    n->left = nullptr;
    n->right = nullptr;
    n->operand = ch;
    n->nullable = false;
    n->firstpos = {++pos};
    n->lastpos = {pos};
    return n;
}

std::unique_ptr<Node> Tree::make_or_node(char& ch) {
    std::unique_ptr<Node> n(new Node());
    n->type = OR;
    n->right = std::move(Operands.top());
    Operands.pop();
    n->left = std::move(Operands.top());
    Operands.pop();
    n->operand = ch;

    if (n->left->nullable == true || n->right->nullable == true) n->nullable = true;
    else n->nullable = false;

    n->firstpos = n->left->firstpos; n->firstpos.insert(n->right->firstpos.begin(), n->right->firstpos.end());
    n->lastpos = n->left->lastpos; n->lastpos.insert(n->right->lastpos.begin(), n->right->lastpos.end());
    return n;
}

std::unique_ptr<Node> Tree::make_cat_node(char& ch) {
    std::unique_ptr<Node> n(new Node());
    n->type = CAT;
    n->right = std::move(Operands.top());
    Operands.pop();
    n->left = std::move(Operands.top());
    Operands.pop();
    n->operand = ch;

    if (n->left->nullable == true && n->right->nullable == true) n->nullable = true;
    else n->nullable = false;

    if (n->left->nullable == true) { n->firstpos = n->left->firstpos; n->firstpos.insert(n->right->firstpos.begin(), n->right->firstpos.end()); }
    else n->firstpos = n->left->firstpos;

    if (n->right->nullable == true) { n->lastpos = n->left->lastpos; n->lastpos.insert(n->right->lastpos.begin(), n->right->lastpos.end()); }
    else n->lastpos = n->right->lastpos;

    return n;
}

std::unique_ptr<Node> Tree::make_star_node(char& ch) {
    std::unique_ptr<Node> n(new Node());
    n->type = STAR;
    n->left = nullptr;
    n->right = std::move(Operands.top());
    Operands.pop();
    n->operand = ch;

    n->nullable = true;
    n->firstpos = n->right->firstpos;
    n->lastpos = n->right->lastpos;

    return n;
}

std::unique_ptr<Node> Tree::make_plus_node(char& ch) {
    std::unique_ptr<Node> n(new Node());
    n->type = PLUS;
    n->left = nullptr;
    n->right = std::move(Operands.top());
    Operands.pop();
    n->operand = ch;

    if (n->right->nullable == true) n->nullable = true;
    else n->nullable = false;

    n->firstpos = n->right->firstpos;
    n->lastpos = n->right->lastpos;

    return n;
}

void Tree::parsing(std::string& str) {
    str.append(".#");
    for (char ch : str) {
        if (isalpha(ch)) {
            Operands.push(std::move(make_a_node(ch))); std::cout << "зашли записали букву" << ch << std::endl;
        }

        else if (is_operator(ch)) {
            while (!Operators.empty() && priority(ch) <= priority(Operators.top())) {
                Operands.push(get_operator(Operators.top()));
                Operators.pop();
                std::cout << "зашли создали дерево" << std::endl;
            }
            Operators.push(ch);
            std::cout << "зашли записали в стек " << ch << std::endl;
        }

        else if (ch == '(') {
            Operators.push(ch);
            std::cout << "зашли записали в стек (" << std::endl;
        }
        else if (ch == ')') {
            std::cout << "ращли сюда" << std::endl;
            while (!Operators.empty() && Operators.top() != '(') {
                std::cout << "ращли сюда" << std::endl;
                Operands.push(get_operator(Operators.top()));
                Operators.pop();
                std::cout << "создали ноду между ()" << std::endl;
            }
            if (!Operators.empty() && Operators.top() == '(') Operators.pop();
            if (Operators.empty()) {
                throw std::invalid_argument("не нашлии (");
            }
        }
        else if (ch == '#') {
            std::cout << "#1" << std::endl;
            Operands.push(make_a_node(ch));
            std::cout << "#2" << std::endl;
            while (!Operators.empty()) {
                std::cout << "#3" << std::endl;
                std::cout << Operators.top() << std::endl;
                Operands.push(get_operator(Operators.top()));
                std::cout << "#4" << std::endl;
                Operators.pop();
                std::cout << "#5" << std::endl;
            }

        }
        else throw std::invalid_argument("не известный символ");
    }
    std::cout << "мб собрали дерево" << std::endl;
    exportToGraphviz("id.dot", Operands.top());

}

bool Tree::is_operator(char& ch) {
    if (ch == '|' || ch == '*' || ch == '.' || ch == '+' || ch == '[' ||
        ch == ']' || ch == '/' || ch == '{' || ch == '}') return true;
    return false;
}

std::unique_ptr<Node> Tree::get_operator(char& ch) {
    switch (ch) {
        case '|': return make_or_node(ch);
        case '.': return make_cat_node(ch);
        case '*': return make_star_node(ch);
        case '+': return make_plus_node(ch);
        default:  throw std::runtime_error(" Invalid operator");
    }
}









