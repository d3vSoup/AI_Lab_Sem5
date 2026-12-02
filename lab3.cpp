#include <iostream>
#include <vector>
#include <queue>
#include <map>
#include <set>
#include <cmath>
#include <algorithm>

using namespace std;

typedef vector<int> State;

int misplaced_tiles(const State& state, const State& goal) {
    int count = 0;
    for (int i = 0; i < 9; i++) {
        if (state[i] != 0 && state[i] != goal[i]) {
            count++;
        }
    }
    return count;
}

int manhattan_distance(const State& state, const State& goal) {
    int distance = 0;
    for (int i = 0; i < 9; i++) {
        if (state[i] != 0) {
            int x1 = i / 3, y1 = i % 3;
            int j = find(goal.begin(), goal.end(), state[i]) - goal.begin();
            int x2 = j / 3, y2 = j % 3;
            distance += abs(x1 - x2) + abs(y1 - y2);
        }
    }
    return distance;
}

vector<State> get_neighbors(const State& state) {
    vector<State> neighbors;
    int zero = find(state.begin(), state.end(), 0) - state.begin();
    int row = zero / 3, col = zero % 3;
    int moves[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

    for (int i = 0; i < 4; i++) {
        int r = row + moves[i][0];
        int c = col + moves[i][1];
        if (r >= 0 && r < 3 && c >= 0 && c < 3) {
            int new_pos = r * 3 + c;
            State new_state = state;
            swap(new_state[zero], new_state[new_pos]);
            neighbors.push_back(new_state);
        }
    }
    return neighbors;
}

vector<State> astar(const State& initial, const State& goal, int (*heuristic)(const State&, const State&)) {
    typedef pair<int, State> Node;
    priority_queue<Node, vector<Node>, greater<Node>> open_list;
    open_list.push({0, initial});

    map<State, int> g;
    map<State, State> parent;
    set<State> closed;

    g[initial] = 0;

    while (!open_list.empty()) {
        State current = open_list.top().second;
        open_list.pop();

        if (closed.find(current) != closed.end()) {
            continue;
        }

        if (current == goal) {
            vector<State> path;
            State curr = current;
            while (curr != initial) {
                path.push_back(curr);
                curr = parent[curr];
            }
            path.push_back(initial);
            reverse(path.begin(), path.end());
            return path;
        }

        closed.insert(current);

        for (const State& neighbor : get_neighbors(current)) {
            if (closed.find(neighbor) != closed.end()) {
                continue;
            }
            int new_g = g[current] + 1;
            int new_f = new_g + heuristic(neighbor, goal);

            if (g.find(neighbor) == g.end() || new_g < g[neighbor]) {
                g[neighbor] = new_g;
                parent[neighbor] = current;
                open_list.push({new_f, neighbor});
            }
        }
    }
    return {};
}

void display(const vector<State>& path) {
    if (path.empty()) {
        cout << "No solution found\n";
        return;
    }
    cout << "Solution found!\n";
    cout << "Number of moves: " << path.size() - 1 << "\n";
    for (size_t step = 0; step < path.size(); step++) {
        cout << "\nStep " << step << "\n";
        for (int i = 0; i < 9; i += 3) {
            cout << "(" << path[step][i] << ", " << path[step][i + 1] << ", " << path[step][i + 2] << ")\n";
        }
    }
}

int main() {
    State initial = {1, 2, 3, 4, 0, 6, 7, 5, 8};
    State goal = {1, 2, 3, 4, 5, 6, 7, 8, 0};

    cout << "A* SEARCH - MISPLACED TILES\n";
    vector<State> path1 = astar(initial, goal, misplaced_tiles);
    display(path1);

    cout << "\nA* SEARCH - MANHATTAN DISTANCE\n";
    vector<State> path2 = astar(initial, goal, manhattan_distance);
    display(path2);

    return 0;
}
