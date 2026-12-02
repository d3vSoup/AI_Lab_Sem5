#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

const int N = 4;

int heuristic(const vector<int>& state) {
    int conflicts = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (state[i] == state[j]) {
                conflicts++;
            } else if (abs(state[i] - state[j]) == abs(i - j)) {
                conflicts++;
            }
        }
    }
    return conflicts;
}

vector<int> hill_climbing() {
    while (true) {
        vector<int> state(N);
        for (int i = 0; i < N; i++) {
            state[i] = rand() % N;
        }

        while (true) {
            int h = heuristic(state);
            if (h == 0) {
                return state;
            }

            vector<int> best_state = state;
            int best_h = h;

            for (int col = 0; col < N; col++) {
                for (int row = 0; row < N; row++) {
                    if (row != state[col]) {
                        vector<int> neighbor = state;
                        neighbor[col] = row;
                        int neighbor_h = heuristic(neighbor);
                        if (neighbor_h < best_h) {
                            best_state = neighbor;
                            best_h = neighbor_h;
                        }
                    }
                }
            }

            if (best_state == state) {
                break;
            }
            state = best_state;
        }
    }
}

void display_board(const vector<int>& state) {
    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (state[col] == row) {
                cout << "Q ";
            } else {
                cout << ". ";
            }
        }
        cout << "\n";
    }
}

int main() {
    srand(time(0));
    vector<int> solution = hill_climbing();

    cout << "Solution: [";
    for (int i = 0; i < N; i++) {
        cout << solution[i] << (i < N - 1 ? ", " : "");
    }
    cout << "]\n";
    cout << "Heuristic: " << heuristic(solution) << "\n";
    cout << "Chessboard:\n";
    display_board(solution);

    return 0;
}
