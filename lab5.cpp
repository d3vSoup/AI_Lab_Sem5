#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <cmath>

using namespace std;

const int N = 8;

int count_conflicts(const vector<int>& state) {
    int conflicts = 0;
    for (int i = 0; i < N; i++) {
        for (int j = i + 1; j < N; j++) {
            if (state[i] == state[j] || abs(state[i] - state[j]) == j - i) {
                conflicts++;
            }
        }
    }
    return conflicts;
}

vector<int> get_neighbor(const vector<int>& state) {
    vector<int> new_state = state;
    int col = rand() % N;
    int new_row = rand() % N;
    new_state[col] = new_row;
    return new_state;
}

pair<vector<int>, int> simulated_annealing() {
    vector<int> current(N);
    for (int i = 0; i < N; i++) {
        current[i] = rand() % N;
    }
    int current_cost = count_conflicts(current);

    double T = 100.0;
    double cooling_rate = 0.995;

    while (T > 0.1 && current_cost != 0) {
        vector<int> next_state = get_neighbor(current);
        int next_cost = count_conflicts(next_state);
        int delta_E = current_cost - next_cost;

        if (delta_E > 0) {
            current = next_state;
            current_cost = next_cost;
        } else {
            double probability = exp(delta_E / T);
            double r = (double)rand() / RAND_MAX;
            if (r < probability) {
                current = next_state;
                current_cost = next_cost;
            }
        }
        T = T * cooling_rate;
    }

    return {current, current_cost};
}

int main() {
    srand(time(0));
    vector<int> solution;
    int conflicts;

    while (true) {
        auto res = simulated_annealing();
        solution = res.first;
        conflicts = res.second;
        if (conflicts == 0) {
            break;
        }
    }

    cout << "Final Board Configuration: [";
    for (int i = 0; i < N; i++) {
        cout << solution[i] << (i < N - 1 ? ", " : "");
    }
    cout << "]\n";
    cout << "Number of Conflicts: " << conflicts << "\n";

    for (int row = 0; row < N; row++) {
        for (int col = 0; col < N; col++) {
            if (solution[col] == row) {
                cout << " Q ";
            } else {
                cout << " . ";
            }
        }
        cout << "\n";
    }

    return 0;
}
