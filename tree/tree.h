#ifndef LAB2_TREE_H
#define LAB2_TREE_H
#include <string>
#include <stack>
#include <memory>
#include <set>
#include <map>
#include <fstream>

enum TypeNodes {
    EPSILON,
    A,
    OR,
    CAT,
    STAR,
    PLUS
};

struct Node {
    TypeNodes type;
    char operand;
    std::unique_ptr<Node> left;
    std::unique_ptr<Node> right;

    bool nullable;
    std::set<int> firstpos;
    std::set<int> lastpos;
};

//алгоритм Shunting Yard
class Tree {
    std::string str;
    std::stack<std::unique_ptr<Node>> Operands;
    std::stack<char> Operators;
    std::map<int, std::set<int>> followpos;
    int pos = 0;

    std::string setToString(const std::set<int>& s) {
        if (s.empty()) return "empty";
        std::string res;
        for (int x : s) res += std::to_string(x) + " ";
        return res;
    }

    void writeNode(const std::unique_ptr<Node>& node, std::ostream& out) {
        if (!node) return;

        size_t nodeId = reinterpret_cast<size_t>(node.get());

        // 1. Экранируем символ операнда, если это спецсимвол Graphviz
        std::string op;
        if (node->operand == '|') op = "\\|";
        else if (node->operand == '{' || node->operand == '}') op = "\\" + std::string(1, node->operand);
        else op = node->operand;

        // 2. Используем обычные скобки [] вместо {} для данных,
        // чтобы не путать Graphviz внутри record
        out << "    \"" << nodeId << "\" [label=\"{ "
            << "SYMBOL: " << op << " | "
            << "nullable: " << (node->nullable ? "true" : "false") << " | "
            << "first: [ " << setToString(node->firstpos) << "] | "
            << "last: [ " << setToString(node->lastpos) << "] "
            << "}\"];\n";

        // Дальше связи как были...
        if (node->left) {
            out << "    \"" << nodeId << "\" -> \"" << reinterpret_cast<size_t>(node->left.get()) << "\";\n";
            writeNode(node->left, out);
        }
        if (node->right) {
            out << "    \"" << nodeId << "\" -> \"" << reinterpret_cast<size_t>(node->right.get()) << "\";\n";
            writeNode(node->right, out);
        }
    }

public:
    Tree() {}
    int priority(char& c);
    std::unique_ptr<Node> make_e_node(char& ch);
    std::unique_ptr<Node> make_a_node(char& ch);
    std::unique_ptr<Node> make_or_node(char& ch);
    std::unique_ptr<Node> make_cat_node(char& ch);
    std::unique_ptr<Node> make_star_node(char& ch);
    std::unique_ptr<Node> make_plus_node(char& ch);
    void parsing(std::string& str);
    bool is_operator(char& ch);
    std::unique_ptr<Node> get_operator(char& ch);

    void exportToGraphviz(const std::string& filename, const std::unique_ptr<Node>& root) {
        std::ofstream out(filename);
        if (!out.is_open()) return;

        out << "digraph Tree {\n";
        // Используем Mrecord для скругленных углов таблиц
        out << "    node [fontname=\"Consolas\", shape=Mrecord];\n";

        if (root) writeNode(root, out);

        out << "}\n";
        out.close();
    }


};
#endif