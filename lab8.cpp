#include <iostream>
#include <vector>
#include <map>
#include <set>
#include <string>
#include <algorithm>

using namespace std;

typedef vector<string> Fact;

struct Rule {
    vector<Fact> premises;
    Fact conclusion;
};

set<string> variables = {"x", "y", "z"};

bool unify(const Fact& pattern, const Fact& fact, map<string, string>& theta) {
    if (pattern.size() != fact.size() || pattern[0] != fact[0]) {
        return false;
    }
    for (size_t i = 1; i < pattern.size(); i++) {
        string p = pattern[i];
        string f = fact[i];
        if (variables.count(p)) {
            if (theta.count(p)) {
                if (theta[p] != f) {
                    return false;
                }
            } else {
                theta[p] = f;
            }
        } else if (p != f) {
            return false;
        }
    }
    return true;
}

void match_conditions(const vector<Fact>& conditions, size_t idx, const vector<Fact>& facts,
                      map<string, string> theta, vector<map<string, string>>& results) {
    if (idx == conditions.size()) {
        results.push_back(theta);
        return;
    }
    for (const Fact& fact : facts) {
        map<string, string> new_theta = theta;
        if (unify(conditions[idx], fact, new_theta)) {
            match_conditions(conditions, idx + 1, facts, new_theta, results);
        }
    }
}

Fact substitute(const Fact& conclusion, const map<string, string>& theta) {
    Fact res = conclusion;
    for (size_t i = 0; i < res.size(); i++) {
        if (theta.count(res[i])) {
            res[i] = theta.at(res[i]);
        }
    }
    return res;
}

void print_fact(const Fact& fact) {
    cout << fact[0] << "(";
    for (size_t i = 1; i < fact.size(); i++) {
        cout << fact[i] << (i + 1 < fact.size() ? ", " : "");
    }
    cout << ")";
}

bool contains_fact(const vector<Fact>& list, const Fact& f) {
    return find(list.begin(), list.end(), f) != list.end();
}

bool forward_chaining(vector<Fact>& KB, const vector<Rule>& rules, const Fact& query) {
    cout << "Initial Knowledge Base:\n";
    for (const Fact& fact : KB) {
        print_fact(fact);
        cout << "\n";
    }

    cout << "\nForward Chaining Process:\n";

    if (contains_fact(KB, query)) {
        cout << "Query already exists in KB.\n";
        return true;
    }

    while (true) {
        vector<Fact> new_facts;

        for (const Rule& rule : rules) {
            vector<map<string, string>> matches;
            match_conditions(rule.premises, 0, KB, {}, matches);

            for (const auto& theta : matches) {
                Fact result = substitute(rule.conclusion, theta);
                if (!contains_fact(KB, result) && !contains_fact(new_facts, result)) {
                    new_facts.push_back(result);
                    cout << "Inferred: ";
                    print_fact(result);
                    cout << "\n";

                    if (result == query) {
                        cout << "\nQuery Proved Successfully!\n";
                        return true;
                    }
                }
            }
        }

        if (new_facts.empty()) {
            break;
        }
        KB.insert(KB.end(), new_facts.begin(), new_facts.end());
    }

    cout << "\nQuery Cannot Be Proved!\n";
    return false;
}

int main() {
    vector<Fact> KB = {
        {"American", "Robert"},
        {"Enemy", "A", "America"},
        {"Owns", "A", "T1"},
        {"Missile", "T1"}
    };

    vector<Rule> rules = {
        {{{"Missile", "x"}}, {"Weapon", "x"}},
        {{{"Missile", "x"}, {"Owns", "A", "x"}}, {"Sells", "Robert", "x", "A"}},
        {{{"Enemy", "x", "America"}}, {"Hostile", "x"}},
        {{{"American", "x"}, {"Weapon", "y"}, {"Sells", "x", "y", "z"}, {"Hostile", "z"}}, {"Criminal", "x"}}
    };

    Fact query = {"Criminal", "Robert"};
    forward_chaining(KB, rules, query);

    return 0;
}
