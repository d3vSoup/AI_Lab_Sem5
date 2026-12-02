#include <iostream>
#include <vector>
#include <string>
#include <climits>
#include <algorithm>

using namespace std;

struct Node {
    bool is_leaf;
    int value;
    vector<Node> children;
};

Node leaf(int val) {
    return {true, val, {}};
}

Node branch(vector<Node> children) {
    return {false, 0, children};
}

void print_node(const Node& node) {
    if (node.is_leaf) {
        cout << node.value;
        return;
    }
    cout << "[";
    for (size_t i = 0; i < node.children.size(); i++) {
        print_node(node.children[i]);
        if (i + 1 < node.children.size()) cout << ", ";
    }
    cout << "]";
}

int alpha_beta(const Node& node, int alpha, int beta, bool maximizing, string path = "Root") {
    if (node.is_leaf) {
        cout << "Visited leaf: " << node.value << "\n";
        return node.value;
    }

    if (maximizing) {
        int value = INT_MIN;
        for (size_t i = 0; i < node.children.size(); i++) {
            value = max(value, alpha_beta(node.children[i], alpha, beta, false, path + " -> " + to_string(i + 1)));
            alpha = max(alpha, value);
            if (alpha >= beta) {
                cout << "Pruned at MAX node: " << path << "\n";
                for (size_t j = i + 1; j < node.children.size(); j++) {
                    cout << "Pruned subtree: ";
                    print_node(node.children[j]);
                    cout << "\n";
                }
                break;
            }
        }
        return value;
    } else {
        int value = INT_MAX;
        for (size_t i = 0; i < node.children.size(); i++) {
            value = min(value, alpha_beta(node.children[i], alpha, beta, true, path + " -> " + to_string(i + 1)));
            beta = min(beta, value);
            if (beta <= alpha) {
                cout << "Pruned at MIN node: " << path << "\n";
                for (size_t j = i + 1; j < node.children.size(); j++) {
                    cout << "Pruned subtree: ";
                    print_node(node.children[j]);
                    cout << "\n";
                }
                break;
            }
        }
        return value;
    }
}

int main() {
    Node tree = branch({
        branch({
            branch({leaf(10), leaf(9)}),
            branch({leaf(14), leaf(18)})
        }),
        branch({
            branch({leaf(5), leaf(4)}),
            branch({leaf(50), leaf(3)})
        })
    });

    cout << "ALPHA-BETA PRUNING\n";
    cout << "-------------------\n";

    int result = alpha_beta(tree, INT_MIN, INT_MAX, true);

    cout << "\nOptimal Root Value: " << result << "\n";
    cout << "Alpha-Beta Pruning Completed\n";

    return 0;
}
