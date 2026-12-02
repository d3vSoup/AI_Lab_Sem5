#include <iostream>
#include <vector>
#include <stack>
#include <map>
#include <set>
#include <algorithm>

using namespace std;

typedef vector<int> State;

vector<State> get_neighbors(const State& state) {
    int zero = find(state.begin(), state.end(), 0) - state.begin();
    int row = zero / 3;
    int col = zero % 3;

    int moves[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
    vector<State> neighbors;

    for (int i = 0; i < 4; i++) {
        int r = row + moves[i][0];
        int c = col + moves[i][1];
        if (r >= 0 && r < 3 && c >= 0 && c < 3) {
            int pos = r * 3 + c;
            State next_state = state;
            swap(next_state[zero], next_state[pos]);
            neighbors.push_back(next_state);
        }
    }
    return neighbors;
}

void display(const State& state) {
    for (int i = 0; i < 9; i += 3) {
        cout << "(" << state[i] << ", " << state[i + 1] << ", " << state[i + 2] << ")\n";
    }
    cout << "\n";
}

vector<State> dfs(const State& initial, const State& goal) {
    stack<State> st;
    set<State> visited;
    map<State, State> parent;

    st.push(initial);
    visited.insert(initial);

    while (!st.empty()) {
        State state = st.top();
        st.pop();

        if (state == goal) {
            vector<State> path;
            State curr = goal;
            while (curr != initial) {
                path.push_back(curr);
                curr = parent[curr];
            }
            path.push_back(initial);
            reverse(path.begin(), path.end());
            return path;
        }

        for (const State& next_state : get_neighbors(state)) {
            if (visited.find(next_state) == visited.end()) {
                visited.insert(next_state);
                parent[next_state] = state;
                st.push(next_state);
            }
        }
    }
    return {};
}

bool depth_limited_dfs(const State& state, const State& goal, int depth, vector<State>& path) {
    if (state == goal) {
        return true;
    }
    if (depth == 0) {
        return false;
    }

    for (const State& next_state : get_neighbors(state)) {
        if (find(path.begin(), path.end(), next_state) == path.end()) {
            path.push_back(next_state);
            if (depth_limited_dfs(next_state, goal, depth - 1, path)) {
                return true;
            }
            path.pop_back();
        }
    }
    return false;
}

vector<State> ids(const State& initial, const State& goal) {
    int depth = 0;
    while (true) {
        cout << "Searching at depth: " << depth << "\n";
        vector<State> path = {initial};
        if (depth_limited_dfs(initial, goal, depth, path)) {
            return path;
        }
        depth++;
    }
}

int main() {
    State initial = {1, 2, 3, 0, 4, 6, 7, 5, 8};
    State goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};

    cout << "\n========== DFS ==========\n";
    vector<State> solution = dfs(initial, goal);
    if (!solution.empty()) {
        cout << "Goal Found!\n";
        cout << "Number of moves: " << solution.size() - 1 << "\n";
        for (size_t step = 0; step < solution.size(); step++) {
            cout << "Step " << step << "\n";
            display(solution[step]);
        }
    } else {
        cout << "No solution found\n";
    }

    cout << "\n========== IDS ==========\n";
    solution = ids(initial, goal);
    if (!solution.empty()) {
        cout << "\nGoal Found!\n";
        cout << "Number of moves: " << solution.size() - 1 << "\n";
        for (size_t step = 0; step < solution.size(); step++) {
            cout << "Step " << step << "\n";
            display(solution[step]);
        }
    } else {
        cout << "No solution found\n";
    }

    return 0;
}
