#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;

struct Term {
    string name;
    vector<Term> args;

    bool operator==(const Term& other) const {
        return name == other.name && args == other.args;
    }
};

bool is_variable(const Term& x) {
    return x.args.empty() && !x.name.empty() && x.name[0] == '?';
}

Term apply_subst(const Term& term, const map<string, Term>& subst) {
    if (is_variable(term) && subst.count(term.name)) {
        return apply_subst(subst.at(term.name), subst);
    }
    if (!term.args.empty()) {
        Term res;
        res.name = term.name;
        for (const Term& a : term.args) {
            res.args.push_back(apply_subst(a, subst));
        }
        return res;
    }
    return term;
}

bool occurs(const Term& var, const Term& term, const map<string, Term>& subst) {
    Term t = apply_subst(term, subst);
    if (var == t) {
        return true;
    }
    for (const Term& a : t.args) {
        if (occurs(var, a, subst)) {
            return true;
        }
    }
    return false;
}

bool unify(Term x, Term y, map<string, Term>& subst) {
    x = apply_subst(x, subst);
    y = apply_subst(y, subst);

    if (x == y) {
        return true;
    }
    if (is_variable(x)) {
        if (occurs(x, y, subst)) {
            return false;
        }
        subst[x.name] = y;
        return true;
    }
    if (is_variable(y)) {
        if (occurs(y, x, subst)) {
            return false;
        }
        subst[y.name] = x;
        return true;
    }
    if (!x.args.empty() && !y.args.empty()) {
        if (x.name != y.name || x.args.size() != y.args.size()) {
            return false;
        }
        for (size_t i = 0; i < x.args.size(); i++) {
            if (!unify(x.args[i], y.args[i], subst)) {
                return false;
            }
        }
        return true;
    }
    return false;
}

void print_term(const Term& t) {
    cout << t.name;
    if (!t.args.empty()) {
        cout << "(";
        for (size_t i = 0; i < t.args.size(); i++) {
            print_term(t.args[i]);
            if (i + 1 < t.args.size()) cout << ", ";
        }
        cout << ")";
    }
}

int main() {
    Term E1 = {"Eats", {{"?x", {}}, {"Apple", {}}}};
    Term E2 = {"Eats", {{"Riya", {}}, {"?y", {}}}};

    map<string, Term> subst;
    if (unify(E1, E2, subst)) {
        cout << "Unification Successful!\n";
        cout << "Substitution: {";
        bool first = true;
        for (const auto& kv : subst) {
            if (!first) cout << ", ";
            cout << kv.first << ": ";
            print_term(kv.second);
            first = false;
        }
        cout << "}\n";
        cout << "Expression 1: ";
        print_term(apply_subst(E1, subst));
        cout << "\nExpression 2: ";
        print_term(apply_subst(E2, subst));
        cout << "\n";
    } else {
        cout << "Unification Failed!\n";
    }

    return 0;
}
