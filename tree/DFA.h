#ifndef LAB2_DFA_H
#define LAB2_DFA_H
#include <map>
#include <set>
#include "tree.h"
#include <queue>
#include <vector>
#include <list>

class DFABuilder{
    Tree t;
    std::map<std::pair<int, char>, int> transitions; //мапа для автомата
    std::map<std::set<int>, int> help_set; //вспомогательный сет переходов
    std::set<int> finaly_states; //множество принимающих состояний
    std::set<int> all_states; //множется всех состояний
    std::set<int> not_final_states;
    std::queue<std::set<int>> dont_mark_state; //очередь для помечайний обработанных состояний
    std::vector<std::set<int>> P; //разбиение
    std::list<std::set<int>> W; //очередь

public:
    void makeDFA();
    void printDFA() const;
    void make_tree(std::string str) { t.parsing(str); }
    void minimization_by_Hopcroft();
    std::set<int> intersection_sets(std::set<int>& A, std::set<int>& B);
    std::set<int> difference_sets(std::set<int>& A, std::set<int>& B);
    void draw_original_dfa(const std::string& filename);
    void draw_minimized_dfa(const std::string& filename);
};

#endif