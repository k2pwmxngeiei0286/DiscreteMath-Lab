// Lab 1, Activity 1: Fundamental propositional connectives
// Discrete Mathematics — Rosen, 8th ed., Sections 1.1 and 1.3
//
// Build: g++ -std=c++17 -Wall -Wextra Lab1-1.cpp -o Lab1-1
// Run:   ./Lab1-1
//
// Every connective is evaluated directly from p and q; no truth values are
// hard-coded. Rows are generated T-first.

#include <iostream>
#include <initializer_list>
#include <iomanip>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }

// Mathematical implication p -> q. Do NOT use the C++ '->' token here.
bool implies(bool p, bool q) { return !p || q; }

int main() {
    for (const char* h : {"p", "q", "!p", "!q", "AND", "OR", "XOR",
                          "p->q", "p<->q", "NAND", "NOR"})
        cout << setw(8) << h;
    cout << '\n';

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool v : {p, q, !p, !q,
                           p && q,        // conjunction
                           p || q,        // inclusive disjunction
                           p != q,        // exclusive disjunction
                           implies(p, q), // conditional
                           p == q,        // biconditional
                           !(p && q),     // NAND
                           !(p || q)})    // NOR
                cout << setw(8) << tf(v);
            cout << '\n';
        }
    }
    return 0;
}
