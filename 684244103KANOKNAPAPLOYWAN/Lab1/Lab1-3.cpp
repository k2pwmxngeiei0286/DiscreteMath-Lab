// Lab 1, Activity 4: Exhaustive verification of logical equivalences
// Discrete Mathematics — Rosen, 8th ed., Sections 1.1 and 1.3
//
// Build: g++ -std=c++17 -Wall -Wextra Lab1-3.cpp -o Lab1-3
// Run:   ./Lab1-3
//
// Each law is checked on every assignment of its variables. A law PASSES only
// if the two sides agree on all rows, not just one.

#include <iostream>
#include <initializer_list>
#include <iomanip>
using namespace std;

bool implies(bool p, bool q) { return !p || q; }

int main() {
    bool allPass = true;

    // Check a law over one variable p.
    auto check1 = [&](const char* name, auto law) {
        bool pass = true;
        for (bool p : {true, false})
            pass = pass && law(p);
        cout << left << setw(60) << name << (pass ? "PASS" : "FAIL") << '\n';
        allPass = allPass && pass;
    };

    // Check a law over two variables p, q.
    auto check2 = [&](const char* name, auto law) {
        bool pass = true;
        for (bool p : {true, false})
            for (bool q : {true, false})
                pass = pass && law(p, q);
        cout << left << setw(60) << name << (pass ? "PASS" : "FAIL") << '\n';
        allPass = allPass && pass;
    };

    // Check a law over three variables p, q, r.
    auto check3 = [&](const char* name, auto law) {
        bool pass = true;
        for (bool p : {true, false})
            for (bool q : {true, false})
                for (bool r : {true, false})
                    pass = pass && law(p, q, r);
        cout << left << setw(60) << name << (pass ? "PASS" : "FAIL") << '\n';
        allPass = allPass && pass;
    };

    cout << "Logical equivalence checks\n";
    cout << string(68, '=') << '\n';

    check1("Identity (AND): p AND T = p",
           [](bool p) { return (p && true) == p; });
    check1("Identity (OR):  p OR F = p",
           [](bool p) { return (p || false) == p; });

    check1("Domination (OR):  p OR T = T",
           [](bool p) { return (p || true) == true; });
    check1("Domination (AND): p AND F = F",
           [](bool p) { return (p && false) == false; });

    check1("Idempotent (AND): p AND p = p",
           [](bool p) { return (p && p) == p; });
    check1("Idempotent (OR):  p OR p = p",
           [](bool p) { return (p || p) == p; });

    check1("Double negation: NOT NOT p = p",
           [](bool p) { return !!p == p; });

    check2("Commutative (AND): p AND q = q AND p",
           [](bool p, bool q) { return (p && q) == (q && p); });
    check2("Commutative (OR):  p OR q = q OR p",
           [](bool p, bool q) { return (p || q) == (q || p); });

    check3("Associative (AND): (p AND q) AND r = p AND (q AND r)",
           [](bool p, bool q, bool r) {
               return ((p && q) && r) == (p && (q && r));
           });
    check3("Associative (OR): (p OR q) OR r = p OR (q OR r)",
           [](bool p, bool q, bool r) {
               return ((p || q) || r) == (p || (q || r));
           });

    check3("Distributive: p AND (q OR r) = (p AND q) OR (p AND r)",
           [](bool p, bool q, bool r) {
               return (p && (q || r)) == ((p && q) || (p && r));
           });
    check3("Distributive: p OR (q AND r) = (p OR q) AND (p OR r)",
           [](bool p, bool q, bool r) {
               return (p || (q && r)) == ((p || q) && (p || r));
           });

    check2("De Morgan (AND): NOT (p AND q) = NOT p OR NOT q",
           [](bool p, bool q) {
               bool lhs = !(p && q);
               bool rhs = !p || !q;
               return lhs == rhs;
           });
    check2("De Morgan (OR):  NOT (p OR q) = NOT p AND NOT q",
           [](bool p, bool q) {
               bool lhs = !(p || q);
               bool rhs = !p && !q;
               return lhs == rhs;
           });

    check2("Absorption (OR):  p OR (p AND q) = p",
           [](bool p, bool q) { return (p || (p && q)) == p; });
    check2("Absorption (AND): p AND (p OR q) = p",
           [](bool p, bool q) { return (p && (p || q)) == p; });

    check1("Negation (OR):  p OR NOT p = T",
           [](bool p) { return (p || !p) == true; });
    check1("Negation (AND): p AND NOT p = F",
           [](bool p) { return (p && !p) == false; });

    check2("Implication: p -> q = NOT p OR q",
           [](bool p, bool q) { return implies(p, q) == (!p || q); });
    check2("Negated implication: NOT (p -> q) = p AND NOT q",
           [](bool p, bool q) { return !implies(p, q) == (p && !q); });

    check2("Contraposition: p -> q = NOT q -> NOT p",
           [](bool p, bool q) { return implies(p, q) == implies(!q, !p); });

    check2("Biconditional: p <-> q = (p -> q) AND (q -> p)",
           [](bool p, bool q) {
               return (p == q) == (implies(p, q) && implies(q, p));
           });
    check2("Biconditional: p <-> q = (p AND q) OR (NOT p AND NOT q)",
           [](bool p, bool q) {
               return (p == q) == ((p && q) || (!p && !q));
           });

    check2("XOR: p XOR q = (p OR q) AND NOT (p AND q)",
           [](bool p, bool q) {
               return (p != q) == ((p || q) && !(p && q));
           });
    check2("XOR: p XOR q = NOT (p <-> q)",
           [](bool p, bool q) {
               bool lhs = p != q;
               bool rhs = !(p == q);
               return lhs == rhs;
           });

    cout << string(68, '=') << '\n';
    cout << "All equivalences verified: " << (allPass ? "true" : "false")
         << '\n';
    return allPass ? 0 : 1;
}
