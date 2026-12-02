#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>

using namespace std;

void print_board(const vector<char>& board) {
    cout << "\n";
    for (int i = 0; i < 9; i += 3) {
        cout << " " << board[i] << " | " << board[i + 1] << " | " << board[i + 2] << "\n";
        if (i < 6) cout << "---+---+---\n";
    }
    cout << "\n";
}

bool check_win(const vector<char>& b, char p) {
    int wins[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };
    for (int i = 0; i < 8; i++) {
        if (b[wins[i][0]] == p && b[wins[i][1]] == p && b[wins[i][2]] == p)
            return true;
    }
    return false;
}

void tic_tac_toe() {
    vector<char> board = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
    char player = 'X';
    int moves = 0;

    cout << "\n====== TIC-TAC-TOE GAME ======\n";
    print_board(board);

    while (moves < 9) {
        int pos;
        cout << "Player " << player << ", enter position (1-9): ";
        if (!(cin >> pos)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid input.\n";
            continue;
        }
        if (pos < 1 || pos > 9 || board[pos - 1] == 'X' || board[pos - 1] == 'O') {
            cout << "Invalid move. Try again.\n";
            continue;
        }

        board[pos - 1] = player;
        moves++;
        print_board(board);

        if (check_win(board, player)) {
            cout << "Player " << player << " wins!\n";
            return;
        }
        player = (player == 'X') ? 'O' : 'X';
    }
    cout << "It's a draw!\n";
}

void display_environment(int statusA, int statusB) {
    cout << "Room A: " << (statusA == 1 ? "Dirty" : "Clean")
         << " | Room B: " << (statusB == 1 ? "Dirty" : "Clean") << "\n";
}

char other_room(char room) {
    return (room == 'A') ? 'B' : 'A';
}

void simple_reflex_vacuum_agent() {
    cout << "\n====== SIMPLE REFLEX VACUUM AGENT ======\n";
    int statusA = rand() % 2;
    int statusB = rand() % 2;
    char agent_location = (rand() % 2 == 0) ? 'A' : 'B';
    int performance_cost = 0;

    cout << "\nInitial environment:\n";
    display_environment(statusA, statusB);
    cout << "Initial agent location: Room " << agent_location << "\n";

    for (int step = 1; step <= 3; step++) {
        char current_room = agent_location;
        int& percept_status = (current_room == 'A') ? statusA : statusB;

        cout << "\nStep " << step << ": Agent is in Room " << current_room << "\n";

        if (percept_status == 1) {
            cout << "Room " << current_room << " is Dirty.\n";
            cout << "Action: Suck\n";
            percept_status = 0;
            performance_cost++;
        } else {
            cout << "Room " << current_room << " is Clean.\n";
            char next_room = other_room(current_room);
            cout << "Action: Move to Room " << next_room << "\n";
            agent_location = next_room;
            performance_cost++;
        }

        cout << "Current environment:\n";
        display_environment(statusA, statusB);
        cout << "Agent location: Room " << agent_location << "\n";
        cout << "Performance cost: " << performance_cost << "\n";
    }

    cout << "\nSimple Reflex Agent finished.\n";
    cout << "Final environment:\n";
    display_environment(statusA, statusB);
    cout << "Total performance cost: " << performance_cost << "\n";
}

void goal_based_vacuum_agent() {
    cout << "\n====== GOAL-BASED VACUUM AGENT ======\n";
    int statusA = rand() % 2;
    int statusB = rand() % 2;
    char agent_location = (rand() % 2 == 0) ? 'A' : 'B';
    int performance_cost = 0;

    cout << "\nInitial environment:\n";
    display_environment(statusA, statusB);
    cout << "Initial agent location: Room " << agent_location << "\n";

    while (statusA == 1 || statusB == 1) {
        char current_room = agent_location;
        int& current_status = (current_room == 'A') ? statusA : statusB;

        if (current_status == 1) {
            cout << "\nGoal evaluation: Room " << current_room << " is Dirty.\n";
            cout << "Action: Suck\n";
            current_status = 0;
            performance_cost++;
        } else {
            char next_room = other_room(current_room);
            cout << "\nGoal evaluation: Room " << current_room << " is Clean.\n";
            cout << "Navigating to Room " << next_room << ".\n";
            agent_location = next_room;
            performance_cost++;
        }

        cout << "Current environment:\n";
        display_environment(statusA, statusB);
        cout << "Agent location: Room " << agent_location << "\n";
        cout << "Performance cost: " << performance_cost << "\n";
    }

    cout << "\nGoal reached: Both rooms are Clean.\n";
    cout << "Final environment:\n";
    display_environment(statusA, statusB);
    cout << "Total performance cost: " << performance_cost << "\n";
}

int main() {
    srand(time(0));
    int choice;

    while (true) {
        cout << "\n========== AI LAB PROGRAMS ==========\n";
        cout << "1. Tic-Tac-Toe Game\n";
        cout << "2. Simple Reflex Vacuum Cleaner Agent\n";
        cout << "3. Goal-Based Vacuum Cleaner Agent\n";
        cout << "4. Run all vacuum cleaner agents\n";
        cout << "5. Exit\n";
        cout << "Enter your choice (1-5): ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Invalid choice. Please select a number from 1 to 5.\n";
            continue;
        }

        if (choice == 1) {
            tic_tac_toe();
        } else if (choice == 2) {
            simple_reflex_vacuum_agent();
        } else if (choice == 3) {
            goal_based_vacuum_agent();
        } else if (choice == 4) {
            simple_reflex_vacuum_agent();
            goal_based_vacuum_agent();
        } else if (choice == 5) {
            cout << "Program terminated.\n";
            break;
        } else {
            cout << "Invalid choice. Please select a number from 1 to 5.\n";
        }
    }
    return 0;
}
