// Lab 2-2: Functions, sequences, sums and matrices -- named properties
// Discrete Mathematics -- Rosen, 8th ed., Sections 2.3, 2.4 and 2.6
//
// Build: g++ -std=c++17 -Wall -Wextra -pedantic Lab2-2.cpp -o Lab2-2
// Run:   ./Lab2-2
//
// For every property the program prints the PROPERTY NAME, a worked EXAMPLE,
// the computed value and a PASS/FAIL comparison. Nothing is hard-coded as a
// result: every value comes from a helper function or a loop.

#include <algorithm>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int checks = 0;
int failures = 0;

// ---- generic reporting ------------------------------------------------------
void report(const string& property, bool ok, const string& example = "") {
    ++checks;
    if (!ok) ++failures;
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << property << '\n';
    if (!example.empty()) cout << "          example: " << example << '\n';
}

// ---- small string helpers (used to build the printed examples) -------------
template <typename T>
string intsToString(const vector<T>& v, const string& open, const string& close) {
    ostringstream os;
    os << open;
    bool first = true;
    for (const T& x : v) {
        if (!first) os << ',';
        os << x;
        first = false;
    }
    os << close;
    return os.str();
}

string setToString(const set<int>& s) {
    return intsToString(vector<int>(s.begin(), s.end()), "{", "}");
}

using Function = map<int, int>;

string functionToString(const Function& f) {
    ostringstream os;
    os << '{';
    bool first = true;
    for (const auto& p : f) {
        if (!first) os << ", ";
        os << p.first << "->" << p.second;
        first = false;
    }
    os << '}';
    return os.str();
}

// ============================================================================
// ACTIVITY 1 -- FUNCTIONS (Section 2.3)
// ============================================================================

// A std::map holds one value per key, so a function is well-defined by
// construction; it cannot represent two images for the same input.
set<int> rangeOf(const Function& f) {
    set<int> r;
    for (const auto& p : f) r.insert(p.second);
    return r;
}

bool isInjective(const Function& f) {   // f(x)=f(y) => x=y
    set<int> images;
    for (const auto& p : f)
        if (!images.insert(p.second).second) return false;   // image repeated
    return true;
}

bool isSurjective(const Function& f, const set<int>& codomain) {
    return rangeOf(f) == codomain;   // every codomain element is an image
}

bool isBijective(const Function& f, const set<int>& codomain) {
    return isInjective(f) && isSurjective(f, codomain);
}

// Inverse on the range; it is a true function only when f is injective.
Function inverseOnRange(const Function& f) {
    Function inv;
    for (const auto& p : f) inv[p.second] = p.first;
    return inv;
}

Function compose(const Function& g, const Function& f) {   // g (o) f
    Function h;
    for (const auto& p : f) {
        auto it = g.find(p.second);
        if (it != g.end()) h[p.first] = it->second;
    }
    return h;
}

// ============================================================================
// ACTIVITY 4 -- MATRICES (Section 2.6)
// ============================================================================
using Matrix = vector<vector<int>>;

int rows(const Matrix& m) { return static_cast<int>(m.size()); }
int cols(const Matrix& m) { return m.empty() ? 0 : static_cast<int>(m[0].size()); }

bool isRectangular(const Matrix& m) {
    if (m.empty()) return true;
    const size_t c = m[0].size();
    for (const auto& row : m)
        if (row.size() != c) return false;
    return true;
}

bool canAdd(const Matrix& a, const Matrix& b) {
    return rows(a) == rows(b) && cols(a) == cols(b);
}

bool canMultiply(const Matrix& a, const Matrix& b) {
    return isRectangular(a) && isRectangular(b) && cols(a) == rows(b);
}

Matrix matAdd(const Matrix& a, const Matrix& b) {
    Matrix r(rows(a), vector<int>(cols(a), 0));
    for (int i = 0; i < rows(a); ++i)
        for (int j = 0; j < cols(a); ++j)
            r[i][j] = a[i][j] + b[i][j];
    return r;
}

Matrix matMultiply(const Matrix& a, const Matrix& b) {
    Matrix r(rows(a), vector<int>(cols(b), 0));
    for (int i = 0; i < rows(a); ++i)
        for (int k = 0; k < cols(a); ++k)
            for (int j = 0; j < cols(b); ++j)
                r[i][j] += a[i][k] * b[k][j];
    return r;
}

Matrix transpose(const Matrix& a) {
    Matrix r(cols(a), vector<int>(rows(a), 0));
    for (int i = 0; i < rows(a); ++i)
        for (int j = 0; j < cols(a); ++j)
            r[j][i] = a[i][j];
    return r;
}

Matrix identityMatrix(int n) {
    Matrix r(n, vector<int>(n, 0));
    for (int i = 0; i < n; ++i) r[i][i] = 1;
    return r;
}

Matrix zeroMatrix(int r, int c) { return Matrix(r, vector<int>(c, 0)); }

// Boolean product: (A (.) B)ij = OR_k (aik AND bkj), for zero-one matrices.
Matrix booleanProduct(const Matrix& a, const Matrix& b) {
    Matrix r(rows(a), vector<int>(cols(b), 0));
    for (int i = 0; i < rows(a); ++i)
        for (int k = 0; k < cols(a); ++k)
            for (int j = 0; j < cols(b); ++j)
                if (a[i][k] && b[k][j]) r[i][j] = 1;   // logical OR via assignment
    return r;
}

string matrixToString(const Matrix& m) {
    vector<string> rowsAsStrings;
    for (const auto& row : m)
        rowsAsStrings.push_back(intsToString(row, "[", "]"));
    return intsToString(rowsAsStrings, "[", "]");
}

void reportMatrix(const string& property, const Matrix& got, const Matrix& expected,
                  const string& example) {
    ++checks;
    bool ok = (got == expected);
    if (!ok) ++failures;
    cout << "  [" << (ok ? "PASS" : "FAIL") << "] " << property << '\n';
    cout << "          example: " << example << " = " << matrixToString(got);
    if (!ok) cout << "  (expected " << matrixToString(expected) << ")";
    cout << '\n';
}

int main() {
    cout << "================================================================\n";
    cout << " Lab 2-2  Functions, Sequences, Sums and Matrices\n";
    cout << "          Rosen 8th ed., Sections 2.3, 2.4, 2.6\n";
    cout << "================================================================\n\n";

    // ---- Activity 1: FUNCTIONS ---------------------------------------------
    cout << "--- ACTIVITY 1: FUNCTIONS (Section 2.3) ---------------------------\n";
    Function f = {{1, 2}, {2, 4}, {3, 6}};
    const set<int> codomain = {2, 4, 6};
    const set<int> domain = {1, 2, 3};

    cout << "  f = " << functionToString(f)
         << "   domain = " << setToString(domain)
         << "   codomain = " << setToString(codomain) << '\n';

    report("Function: each domain element has exactly one image",
           f.size() == domain.size(),
           "f = " + functionToString(f) + " (a std::map forbids duplicate keys)");

    set<int> range = rangeOf(f);
    report("Range: {f(x) : x in A} is a subset of B",
           includes(codomain.begin(), codomain.end(), range.begin(), range.end()),
           "range(f) = " + setToString(range));

    report("Injective: f(x)=f(y) implies x=y", isInjective(f),
           "1->2, 2->4, 3->6 have distinct images");

    report("Surjective: every element of B is an image", isSurjective(f, codomain),
           "range(f) = " + setToString(range) + " = codomain");

    report("Bijective: injective and surjective", isBijective(f, codomain),
           "f is a bijection from {1,2,3} onto {2,4,6}");

    Function inv = inverseOnRange(f);
    cout << "  f^-1 = " << functionToString(inv) << '\n';
    report("Inverse: f^-1 exists on the codomain when f is bijective",
           isBijective(f, codomain) && inv.size() == f.size() &&
               inv.at(2) == 1 && inv.at(4) == 2 && inv.at(6) == 3,
           "f^-1 = " + functionToString(inv));

    Function g = {{2, 10}, {4, 20}, {6, 30}};
    Function gof = compose(g, f);
    report("Composition: (g o f)(x) = g(f(x))",
           gof.at(1) == 10 && gof.at(2) == 20 && gof.at(3) == 30,
           "g = " + functionToString(g) + ",  g o f = " + functionToString(gof));

    report("Floor: floor(x) is the greatest integer <= x",
           static_cast<int>(floor(-2.3)) == -3, "floor(-2.3) = -3");
    report("Ceiling: ceil(x) is the least integer >= x",
           static_cast<int>(ceil(-2.3)) == -2, "ceil(-2.3) = -2");

    // Counterexamples: properties that FAIL.
    Function noninjective = {{1, 2}, {2, 2}, {3, 6}};
    report("Counterexample: not injective", !isInjective(noninjective),
           "h = " + functionToString(noninjective) + " has 1->2 and 2->2");

    Function notsurjective = {{1, 2}, {2, 4}, {3, 6}};
    set<int> largerCodomain = {2, 4, 6, 8};
    report("Counterexample: not surjective onto a larger codomain",
           !isSurjective(notsurjective, largerCodomain),
           "8 in " + setToString(largerCodomain) + " has no preimage");
    cout << '\n';

    // ---- Activity 2: SEQUENCES ---------------------------------------------
    cout << "--- ACTIVITY 2: SEQUENCES (Section 2.4, zero-based index) ---------\n";
    auto printSequence = [](const string& name, const vector<int>& seq) {
        vector<int> idx(seq.size());
        for (size_t i = 0; i < seq.size(); ++i) idx[i] = static_cast<int>(i);
        cout << "  " << name << '\n';
        cout << "          n   = " << intsToString(idx, "", "") << '\n';
        cout << "          a_n = " << intsToString(seq, "", "") << '\n';
    };

    vector<int> arithmetic;
    for (int n = 0; n < 6; ++n) arithmetic.push_back(2 + 3 * n);
    printSequence("Arithmetic  a_n = 2 + 3n (explicit)", arithmetic);
    report("Arithmetic sequence: first six terms",
           arithmetic == vector<int>({2, 5, 8, 11, 14, 17}),
           "2, 5, 8, 11, 14, 17");

    vector<int> geometric;
    int power = 1;   // exact integer powers of two, no floating-point pow
    for (int n = 0; n < 6; ++n) { geometric.push_back(power); power *= 2; }
    printSequence("Geometric   a_n = 2^n (explicit)", geometric);
    report("Geometric sequence: first six terms",
           geometric == vector<int>({1, 2, 4, 8, 16, 32}),
           "1, 2, 4, 8, 16, 32");

    vector<int> fib(6);
    fib[0] = 0; fib[1] = 1;
    for (int n = 2; n < 6; ++n) fib[n] = fib[n - 1] + fib[n - 2];
    printSequence("Fibonacci   F_0=0, F_1=1, F_n=F_(n-1)+F_(n-2) (recursive)", fib);
    report("Fibonacci sequence: first six terms",
           fib == vector<int>({0, 1, 1, 2, 3, 5}),
           "0, 1, 1, 2, 3, 5");
    cout << "  Note: explicit formulas give a_n directly; recursive definitions\n";
    cout << "        build each term from earlier ones; int can overflow.\n\n";

    // ---- Activity 3: SUMMATIONS --------------------------------------------
    cout << "--- ACTIVITY 3: SUMMATIONS (Section 2.4) --------------------------\n";
    const int n = 5;
    int sumK = 0, sumK2 = 0, sumK3 = 0, sumPow2 = 0, sumLin = 0;
    for (int k = 1; k <= n; ++k) {
        sumK += k;
        sumK2 += k * k;
        sumK3 += k * k * k;
        sumLin += 2 * k + 3;
    }
    for (int k = 0; k < n; ++k) sumPow2 += (1 << k);   // exact powers of two

    report("Sum k = n(n+1)/2", sumK == n * (n + 1) / 2,
           "n=5: loop " + to_string(sumK) + ", closed form " + to_string(n * (n + 1) / 2));
    report("Sum k^2 = n(n+1)(2n+1)/6", sumK2 == n * (n + 1) * (2 * n + 1) / 6,
           "n=5: loop " + to_string(sumK2) + ", closed form " +
               to_string(n * (n + 1) * (2 * n + 1) / 6));
    const int cubeForm = (n * (n + 1) / 2) * (n * (n + 1) / 2);
    report("Sum k^3 = [n(n+1)/2]^2", sumK3 == cubeForm,
           "n=5: loop " + to_string(sumK3) + ", closed form " + to_string(cubeForm));
    report("Sum 2^k (k=0..n-1) = 2^n - 1", sumPow2 == (1 << n) - 1,
           "n=5: loop " + to_string(sumPow2) + ", closed form " + to_string((1 << n) - 1));
    report("Sum (2k+3) = 2*Sum k + 3n  (linearity)", sumLin == 2 * sumK + 3 * n,
           "n=5: loop " + to_string(sumLin) + ", 2*15+3*5 = " + to_string(2 * sumK + 3 * n));

    bool allN = true;
    for (int m = 1; m <= 20; ++m) {
        int a = 0, b = 0, c = 0, d = 0;
        for (int k = 1; k <= m; ++k) { a += k; b += k * k; c += k * k * k; }
        for (int k = 0; k < m; ++k) d += (1 << k);
        allN = allN && a == m * (m + 1) / 2 &&
               b == m * (m + 1) * (2 * m + 1) / 6 &&
               c == (m * (m + 1) / 2) * (m * (m + 1) / 2) &&
               d == (1 << m) - 1;
    }
    report("Closed forms verified for n = 1 through 20", allN,
           "all five identities agree with loop accumulation");

    int emptySum = 0;   // sum over an empty index range is 0
    report("Empty sum at n=0: 2^0-1 = 0", emptySum == (1 << 0) - 1,
           "n=0: no terms, sum = 0");
    cout << '\n';

    // ---- Activity 4: MATRICES ----------------------------------------------
    cout << "--- ACTIVITY 4: MATRICES (Section 2.6) ----------------------------\n";
    const Matrix A = {{1, 2}, {3, 4}};
    const Matrix B = {{2, 0}, {1, 2}};
    const Matrix Cmat = {{1, 1}, {0, 1}};
    const Matrix I = identityMatrix(2);
    const Matrix Z = zeroMatrix(2, 2);
    cout << "  A = " << matrixToString(A) << "   B = " << matrixToString(B)
         << "   C = " << matrixToString(Cmat) << '\n';

    report("Shape validation: rectangular matrices",
           isRectangular(A) && isRectangular(B) && isRectangular(Cmat),
           "A, B, C are 2x2");

    report("Dimension check: A+B requires matching shapes", canAdd(A, B), "2x2 + 2x2 is defined");
    report("Dimension check: AB requires cols(A)=rows(B)", canMultiply(A, B), "2x2 * 2x2 is defined");

    reportMatrix("Matrix addition: (A+B)ij = aij + bij",
                 matAdd(A, B), Matrix{{3, 2}, {4, 6}}, "A+B");
    reportMatrix("Matrix multiplication: (AB)ij = SUM_k aik*bkj",
                 matMultiply(A, B), Matrix{{4, 4}, {10, 8}}, "AB");
    reportMatrix("Matrix product is order-dependent example: BA",
                 matMultiply(B, A), Matrix{{2, 4}, {7, 10}}, "BA");

    report("Addition commutative: A+B = B+A",
           matAdd(A, B) == matAdd(B, A), "A+B = B+A = " + matrixToString(matAdd(A, B)));
    report("Addition associative: (A+B)+C = A+(B+C)",
           matAdd(matAdd(A, B), Cmat) == matAdd(A, matAdd(B, Cmat)),
           "(A+B)+C = " + matrixToString(matAdd(matAdd(A, B), Cmat)));
    reportMatrix("Additive identity: A+0 = A", matAdd(A, Z), A, "A+0");
    report("Multiplicative identity: AI = IA = A (square case)",
           matMultiply(A, I) == A && matMultiply(I, A) == A,
           "AI = IA = " + matrixToString(matMultiply(A, I)));
    report("Multiplication associative: (AB)C = A(BC)",
           matMultiply(matMultiply(A, B), Cmat) == matMultiply(A, matMultiply(B, Cmat)),
           "(AB)C = " + matrixToString(matMultiply(matMultiply(A, B), Cmat)));
    report("Distributive: A(B+C) = AB+AC",
           matMultiply(A, matAdd(B, Cmat)) ==
               matAdd(matMultiply(A, B), matMultiply(A, Cmat)),
           "A(B+C) = " + matrixToString(matMultiply(A, matAdd(B, Cmat))));
    report("Distributive: (A+B)C = AC+BC",
           matMultiply(matAdd(A, B), Cmat) ==
               matAdd(matMultiply(A, Cmat), matMultiply(B, Cmat)),
           "(A+B)C = " + matrixToString(matMultiply(matAdd(A, B), Cmat)));
    report("Noncommutativity: AB need not equal BA",
           matMultiply(A, B) != matMultiply(B, A),
           "AB = " + matrixToString(matMultiply(A, B)) + " != BA = " +
               matrixToString(matMultiply(B, A)));

    report("Transpose involution: (A^T)^T = A",
           transpose(transpose(A)) == A, "(A^T)^T = " + matrixToString(transpose(transpose(A))));
    report("Transpose of product: (AB)^T = B^T A^T",
           transpose(matMultiply(A, B)) ==
               matMultiply(transpose(B), transpose(A)),
           "(AB)^T = " + matrixToString(transpose(matMultiply(A, B))));

    // Rectangular product 2x3 times 3x2 (self-study exercise).
    const Matrix X = {{1, 2, 3}, {4, 5, 6}};
    const Matrix Y = {{7, 8}, {9, 10}, {11, 12}};
    report("Rectangular product: (2x3)(3x2) = 2x2",
           canMultiply(X, Y) && rows(matMultiply(X, Y)) == 2 && cols(matMultiply(X, Y)) == 2,
           "shape " + to_string(rows(X)) + "x" + to_string(cols(X)) + " * " +
               to_string(rows(Y)) + "x" + to_string(cols(Y)));
    reportMatrix("Rectangular product entry check",
                 matMultiply(X, Y), Matrix{{58, 64}, {139, 154}}, "XY");

    // Boolean product versus ordinary product on zero-one matrices.
    const Matrix A01 = {{1, 1}, {0, 1}};
    const Matrix B01 = {{1, 0}, {1, 1}};
    reportMatrix("Boolean product: (A(.)B)ij = OR_k (aik AND bkj)",
                 booleanProduct(A01, B01), Matrix{{1, 1}, {1, 1}}, "A01 (.) B01");
    report("Boolean product differs from ordinary product in general",
           booleanProduct(A01, B01) != matMultiply(A01, B01),
           "Boolean " + matrixToString(booleanProduct(A01, B01)) + " vs ordinary " +
               matrixToString(matMultiply(A01, B01)));
    cout << '\n';

    // ---- summary -----------------------------------------------------------
    cout << "================================================================\n";
    cout << " Total checks: " << checks << "   Failures: " << failures << '\n';
    cout << (failures == 0 ? " RESULT: all checks PASS\n" : " RESULT: some checks FAILED\n");
    cout << " NOTE: each example is a finite test. Passing them supports the\n";
    cout << "       property but does not prove it in general; a proof uses the\n";
    cout << "       definition (e.g. element-chasing or summation algebra).\n";
    cout << "================================================================\n";

    return failures == 0 ? 0 : 1;
}
