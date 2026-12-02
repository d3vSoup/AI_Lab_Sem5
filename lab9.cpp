#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;

struct Literal {
    bool neg;
    string pred;
    vector<string> args;
};

typedef vector<Literal> Clause;

string substitute(string term, const map<string, string>& subs) {
    while (subs.count(term)) {
        term = subs.at(term);
    }
    return term;
}

Clause apply_substitution(const Clause& clause, const map<string, string>& subs) {
    Clause result;
    for (const Literal& lit : clause) {
        Literal new_lit = lit;
        for (size_t i = 0; i < new_lit.args.size(); i++) {
            new_lit.args[i] = substitute(new_lit.args[i], subs);
        }
        result.push_back(new_lit);
    }
    return result;
}

Clause resolve(Clause c1, Clause c2, int i, int j, const map<string, string>& subs) {
    c1 = apply_substitution(c1, subs);
    c2 = apply_substitution(c2, subs);

    Clause result;
    for (int k = 0; k < (int)c1.size(); k++) {
        if (k != i) result.push_back(c1[k]);
    }
    for (int k = 0; k < (int)c2.size(); k++) {
        if (k != j) result.push_back(c2[k]);
    }
    return result;
}

string display(const Clause& clause) {
    if (clause.empty()) {
        return "{}";
    }
    string res = "";
    for (size_t i = 0; i < clause.size(); i++) {
        if (i > 0) res += " OR ";
        if (clause[i].neg) res += "~";
        res += clause[i].pred + "(";
        for (size_t j = 0; j < clause[i].args.size(); j++) {
            res += clause[i].args[j];
            if (j + 1 < clause[i].args.size()) res += ",";
        }
        res += ")";
    }
    return res;
}

int main() {
    Clause C1 = {{true, "food", {"x"}}, {false, "likes", {"John", "x"}}};
    Clause C4 = {{true, "eats", {"x", "y"}}, {false, "killed", {"x"}}, {false, "food", {"y"}}};
    Clause C5 = {{false, "eats", {"Anil", "Peanuts"}}};
    Clause C6 = {{false, "alive", {"Anil"}}};
    Clause C9 = {{true, "alive", {"x"}}, {true, "killed", {"x"}}};
    Clause C10 = {{true, "likes", {"John", "Peanuts"}}};

    cout << "FIRST ORDER LOGIC RESOLUTION\n";
    cout << "--------------------------------\n";

    Clause R1 = resolve(C10, C1, 0, 1, {{"x", "Peanuts"}});
    cout << "Step 1: " << display(R1) << "\n";

    Clause R2 = resolve(C4, C5, 0, 0, {{"x", "Anil"}, {"y", "Peanuts"}});
    cout << "Step 2: " << display(R2) << "\n";

    Clause R3 = resolve(C9, C6, 0, 0, {{"x", "Anil"}});
    cout << "Step 3: " << display(R3) << "\n";

    Clause R4 = resolve(R2, R3, 0, 0, {});
    cout << "Step 4: " << display(R4) << "\n";

    Clause R5 = resolve(R4, R1, 0, 0, {});
    cout << "Step 5: " << display(R5) << "\n";

    if (R5.empty()) {
        cout << "\nEmpty clause obtained!\n";
        cout << "Hence, John likes Peanuts.\n";
        cout << "QUERY PROVED SUCCESSFULLY\n";
    }

    return 0;
}
