#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cctype>

using namespace std;

class Term {
public:
    int a, b, c, d;

    Term(int _a = 0, int _b = 0, int _c = 0, int _d = 0)
        : a(_a), b(_b), c(_c), d(_d) {}

    bool operator==(const Term& other) const {
        return b == other.b && c == other.c && d == other.d;
    }

    bool operator<(const Term& other) const {
        if (b != other.b) return b > other.b;
        if (c != other.c) return c > other.c;
        return d > other.d;
    }
};

class Poly {
public:
    vector<Term> terms;

    Poly() {}
    Poly(const vector<Term>& t) : terms(t) {}
    Poly(int val) {
        if (val != 0) terms.push_back(Term(val, 0, 0, 0));
    }

    void simplify() {
        if (terms.empty()) return;

        sort(terms.begin(), terms.end());

        vector<Term> result;
        for (const auto& t : terms) {
            if (t.a == 0) continue;
            if (!result.empty() && result.back() == t) {
                result.back().a += t.a;
            } else {
                result.push_back(t);
            }
        }

        result.erase(remove_if(result.begin(), result.end(),
            [](const Term& t) { return t.a == 0; }), result.end());

        terms = result;
    }

    Poly operator+(const Poly& other) const {
        Poly result;
        result.terms = terms;
        result.terms.insert(result.terms.end(), other.terms.begin(), other.terms.end());
        result.simplify();
        return result;
    }

    Poly operator-(const Poly& other) const {
        Poly result;
        result.terms = terms;
        for (const auto& t : other.terms) {
            result.terms.push_back(Term(-t.a, t.b, t.c, t.d));
        }
        result.simplify();
        return result;
    }

    Poly operator*(const Poly& other) const {
        Poly result;
        for (const auto& t1 : terms) {
            for (const auto& t2 : other.terms) {
                result.terms.push_back(Term(
                    t1.a * t2.a,
                    t1.b + t2.b,
                    t1.c + t2.c,
                    t1.d + t2.d
                ));
            }
        }
        result.simplify();
        return result;
    }

    Poly derivate() const {
        Poly result;

        for (const auto& t : terms) {
            if (t.b > 0) {
                result.terms.push_back(Term(t.a * t.b, t.b - 1, t.c, t.d));
            }

            if (t.c > 0) {
                result.terms.push_back(Term(t.a * t.c, t.b, t.c - 1, t.d + 1));
            }

            if (t.d > 0) {
                result.terms.push_back(Term(-t.a * t.d, t.b, t.c + 1, t.d - 1));
            }
        }

        result.simplify();
        return result;
    }

    bool isZero() const {
        return terms.empty();
    }

    bool isOne() const {
        return terms.size() == 1 && terms[0].a == 1 &&
               terms[0].b == 0 && terms[0].c == 0 && terms[0].d == 0;
    }
};

class Frac {
public:
    Poly p, q;

    Frac() {
        q = Poly(1);
    }

    Frac(int val) {
        p = Poly(val);
        q = Poly(1);
    }

    Frac(const Poly& _p, const Poly& _q) : p(_p), q(_q) {}

    Frac operator+(const Frac& other) const {
        Poly new_p = p * other.q + other.p * q;
        Poly new_q = q * other.q;
        return Frac(new_p, new_q);
    }

    Frac operator-(const Frac& other) const {
        Poly new_p = p * other.q - other.p * q;
        Poly new_q = q * other.q;
        return Frac(new_p, new_q);
    }

    Frac operator*(const Frac& other) const {
        Poly new_p = p * other.p;
        Poly new_q = q * other.q;
        return Frac(new_p, new_q);
    }

    Frac operator/(const Frac& other) const {
        Poly new_p = p * other.q;
        Poly new_q = q * other.p;
        return Frac(new_p, new_q);
    }

    Frac derivate() const {
        Poly p_prime = p.derivate();
        Poly q_prime = q.derivate();
        Poly new_p = p_prime * q - q_prime * p;
        Poly new_q = q * q;
        return Frac(new_p, new_q);
    }

    void outputPoly(const Poly& poly) const {
        if (poly.isZero()) {
            cout << "0";
            return;
        }

        for (size_t i = 0; i < poly.terms.size(); i++) {
            const Term& t = poly.terms[i];

            if (i == 0) {
                if (t.a == -1 && (t.b > 0 || t.c > 0 || t.d > 0)) {
                    cout << "-";
                } else if (t.a == 1 && (t.b > 0 || t.c > 0 || t.d > 0)) {
                    // No output
                } else {
                    cout << t.a;
                }
            } else {
                if (t.a > 0) {
                    cout << "+";
                    if (t.a == 1 && (t.b > 0 || t.c > 0 || t.d > 0)) {
                        // No output
                    } else {
                        cout << t.a;
                    }
                } else {
                    cout << "-";
                    if (t.a == -1 && (t.b > 0 || t.c > 0 || t.d > 0)) {
                        // No output
                    } else {
                        cout << -t.a;
                    }
                }
            }

            if (t.b > 0) {
                cout << "x";
                if (t.b > 1) cout << "^" << t.b;
            }

            if (t.c > 0) {
                cout << "sin";
                if (t.c > 1) cout << "^" << t.c;
                cout << "x";
            }

            if (t.d > 0) {
                cout << "cos";
                if (t.d > 1) cout << "^" << t.d;
                cout << "x";
            }
        }
    }

    void output() const {
        if (p.isZero()) {
            cout << "0";
            return;
        }

        if (q.isOne()) {
            outputPoly(p);
            return;
        }

        if (p.terms.size() > 1) {
            cout << "(";
            outputPoly(p);
            cout << ")";
        } else {
            outputPoly(p);
        }

        cout << "/";

        if (q.terms.size() > 1) {
            cout << "(";
            outputPoly(q);
            cout << ")";
        } else {
            outputPoly(q);
        }
    }
};

// Parse functions
Term parseTerm(const string& s, int l, int r);
Frac parseExpression(const string& s, int l, int r);

Term parseTerm(const string& s, int l, int r) {
    int a = 1, b = 0, c = 0, d = 0;

    int i = l;

    // Parse coefficient (including sign)
    if (i < r && (s[i] == '-' || s[i] == '+')) {
        if (s[i] == '-') a = -1;
        i++;
    }

    int num_start = i;
    while (i < r && isdigit(s[i])) i++;

    if (i > num_start) {
        int num = 0;
        for (int j = num_start; j < i; j++) {
            num = num * 10 + (s[j] - '0');
        }
        a = (a == -1) ? -num : num;
    }

    // Parse x, sin, cos
    while (i < r) {
        if (i + 2 < r && s.substr(i, 3) == "sin") {
            i += 3;
            if (i < r && s[i] == '^') {
                i++;
                int exp = 0;
                while (i < r && isdigit(s[i])) {
                    exp = exp * 10 + (s[i] - '0');
                    i++;
                }
                c = exp;
            } else {
                c = 1;
            }
            // Skip the 'x' after sin
            if (i < r && s[i] == 'x') i++;
        } else if (i + 2 < r && s.substr(i, 3) == "cos") {
            i += 3;
            if (i < r && s[i] == '^') {
                i++;
                int exp = 0;
                while (i < r && isdigit(s[i])) {
                    exp = exp * 10 + (s[i] - '0');
                    i++;
                }
                d = exp;
            } else {
                d = 1;
            }
            // Skip the 'x' after cos
            if (i < r && s[i] == 'x') i++;
        } else if (s[i] == 'x') {
            i++;
            if (i < r && s[i] == '^') {
                i++;
                int exp = 0;
                while (i < r && isdigit(s[i])) {
                    exp = exp * 10 + (s[i] - '0');
                    i++;
                }
                b = exp;
            } else {
                b = 1;
            }
        } else {
            i++;
        }
    }

    return Term(a, b, c, d);
}

Frac parseExpression(const string& s, int l, int r) {
    if (l >= r) return Frac(0);

    // Find lowest precedence operator outside parentheses (+ and -)
    int depth = 0;
    int last_add_sub = -1;

    for (int i = r - 1; i >= l; i--) {
        if (s[i] == ')') depth++;
        else if (s[i] == '(') depth--;
        else if (depth == 0 && (s[i] == '+' || (s[i] == '-' && i > l))) {
            last_add_sub = i;
            break;
        }
    }

    if (last_add_sub != -1) {
        Frac left = parseExpression(s, l, last_add_sub);
        Frac right = parseExpression(s, last_add_sub + 1, r);
        if (s[last_add_sub] == '+') {
            return left + right;
        } else {
            return left - right;
        }
    }

    // Find * /
    depth = 0;
    int last_mul_div = -1;

    for (int i = r - 1; i >= l; i--) {
        if (s[i] == ')') depth++;
        else if (s[i] == '(') depth--;
        else if (depth == 0 && (s[i] == '*' || s[i] == '/')) {
            last_mul_div = i;
            break;
        }
    }

    if (last_mul_div != -1) {
        Frac left = parseExpression(s, l, last_mul_div);
        Frac right = parseExpression(s, last_mul_div + 1, r);
        if (s[last_mul_div] == '*') {
            return left * right;
        } else {
            return left / right;
        }
    }

    // Handle parentheses
    if (s[l] == '(') {
        depth = 1;
        int i = l + 1;
        while (i < r && depth > 0) {
            if (s[i] == '(') depth++;
            else if (s[i] == ')') depth--;
            i++;
        }
        if (depth == 0 && i == r) {
            return parseExpression(s, l + 1, i - 1);
        }
    }

    // Parse as single term
    Term t = parseTerm(s, l, r);
    Poly poly;
    if (t.a != 0 || (t.b == 0 && t.c == 0 && t.d == 0)) {
        poly.terms.push_back(t);
    }
    poly.simplify();
    return Frac(poly, Poly(1));
}

void solve(const string& s) {
    Frac f = parseExpression(s, 0, s.length());
    Frac f_prime = f.derivate();

    f.output();
    cout << endl;
    f_prime.output();
    cout << endl;
}

int main() {
    string expr;
    getline(cin, expr);
    solve(expr);
    return 0;
}
