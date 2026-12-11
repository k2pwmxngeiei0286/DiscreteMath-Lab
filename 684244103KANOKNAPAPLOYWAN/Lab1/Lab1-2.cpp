// Lab 1, Activity 3: Compound propositions with three variables
// Discrete Mathematics — Rosen, 8th ed., Sections 1.1 and 1.3
//
// Build: g++ -std=c++17 -Wall -Wextra Lab1-2.cpp -o Lab1-2
// Run:   ./Lab1-2
//
// Expressions:
//   E1 = (p && q) || !r
//   E2 = !(p || q)
//   E3 = (p && q) -> r        (mathematical implication)
//
// The program also classifies E1, E2 and E3 by examining every row:
//   tautology     = true on all 8 rows
//   contradiction = false on all 8 rows
//   contingency   = true on at least one row and false on at least one row

#include <iostream>
#include <initializer_list>
#include <iomanip>
#include <string>
using namespace std;

char tf(bool x) { return x ? 'T' : 'F'; }
bool implies(bool p, bool q) { return !p || q; }

const char* classify(bool anyTrue, bool anyFalse) {
    if (anyTrue && anyFalse) return "contingency";
    if (anyTrue) return "tautology";
    if (anyFalse) return "contradiction";
    return "no rows";
}

int main() {
    cout << right
         << setw(2) << "p" << ' ' << setw(2) << "q" << ' '
         << setw(2) << "r" << " | "
         << setw(9) << "p AND q" << " | "
         << setw(9) << "NOT r" << " | "
         << setw(18) << "(p AND q) OR NOT r" << " | "
         << setw(12) << "NOT (p OR q)" << " | "
         << setw(12) << "(p AND q)->r" << '\n';
    cout << string(84, '-') << '\n';

    bool e1True = false, e1False = false;
    bool e2True = false, e2False = false;
    bool e3True = false, e3False = false;

    for (bool p : {true, false}) {
        for (bool q : {true, false}) {
            for (bool r : {true, false}) {
                bool e1 = (p && q) || !r;
                bool e2 = !(p || q);
                bool e3 = implies(p && q, r);

                e1True = e1True || e1;   e1False = e1False || !e1;
                e2True = e2True || e2;   e2False = e2False || !e2;
                e3True = e3True || e3;   e3False = e3False || !e3;

                cout << right
                     << setw(2) << tf(p) << ' ' << setw(2) << tf(q) << ' '
                     << setw(2) << tf(r) << " | "
                     << setw(9) << tf(p && q) << " | "
                     << setw(9) << tf(!r) << " | "
                     << setw(18) << tf(e1) << " | "
                     << setw(12) << tf(e2) << " | "
                     << setw(12) << tf(e3) << '\n';
            }
        }
    }

    cout << '\n';
    cout << "(p AND q) OR NOT r  : " << classify(e1True, e1False) << '\n';
    cout << "NOT (p OR q)        : " << classify(e2True, e2False) << '\n';
    cout << "(p AND q) -> r      : " << classify(e3True, e3False) << '\n';
    return 0;
}
