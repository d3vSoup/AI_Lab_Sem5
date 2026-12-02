#include <iostream>
#include <vector>
#include <map>
#include <string>

using namespace std;

bool KB(map<string, bool>& model) {
    bool P = model["P"];
    bool Q = model["Q"];
    bool R = model["R"];
    return ((!Q || P) && (!P || !Q) && (Q || R));
}

bool query(map<string, bool>& model, int choice) {
    bool P = model["P"];
    bool Q = model["Q"];
    bool R = model["R"];

    if (choice == 1) {
        return R;
    } else if (choice == 2) {
        return !R || P;
    } else {
        return !Q || R;
    }
}

bool TT_CHECK_ALL(vector<string> symbols, map<string, bool> model, int choice) {
    if (symbols.empty()) {
        if (KB(model)) {
            return query(model, choice);
        }
        return true;
    }

    string P = symbols[0];
    vector<string> rest(symbols.begin() + 1, symbols.end());

    map<string, bool> model_true = model;
    model_true[P] = true;

    map<string, bool> model_false = model;
    model_false[P] = false;

    return TT_CHECK_ALL(rest, model_true, choice) && TT_CHECK_ALL(rest, model_false, choice);
}

int main() {
    vector<string> symbols = {"P", "Q", "R"};
    cout << boolalpha;

    for (int i = 1; i <= 3; i++) {
        bool result = TT_CHECK_ALL(symbols, {}, i);
        if (i == 1) {
            cout << "KB entails R: " << result << "\n";
        } else if (i == 2) {
            cout << "KB entails R -> P: " << result << "\n";
        } else {
            cout << "KB entails Q -> R: " << result << "\n";
        }
    }

    return 0;
}
