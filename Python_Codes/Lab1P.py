import random


def print_board(board):
    print()
    for i in range(0, 9, 3):
        print(f" {board[i]} | {board[i + 1]} | {board[i + 2]}")
        if i < 6:
            print("---+---+---")
    print()


def check_win(board, player):
    wins = [
        (0, 1, 2), (3, 4, 5), (6, 7, 8),
        (0, 3, 6), (1, 4, 7), (2, 5, 8),
        (0, 4, 8), (2, 4, 6),
    ]
    return any(all(board[i] == player for i in line) for line in wins)


def tic_tac_toe():
    board = list("123456789")
    player = "X"
    moves = 0
    print("\n====== TIC-TAC-TOE GAME ======")
    print_board(board)

    while moves < 9:
        try:
            pos = int(input(f"Player {player}, enter position (1-9): "))
        except ValueError:
            print("Invalid input.")
            continue
        if not 1 <= pos <= 9 or board[pos - 1] in "XO":
            print("Invalid move. Try again.")
            continue
        board[pos - 1] = player
        moves += 1
        print_board(board)
        if check_win(board, player):
            print(f"Player {player} wins!")
            return
        player = "O" if player == "X" else "X"
    print("It's a draw!")


def display_environment(status_a, status_b):
    print(f"Room A: {'Dirty' if status_a else 'Clean'} | Room B: {'Dirty' if status_b else 'Clean'}")


def other_room(room):
    return "B" if room == "A" else "A"


def simple_reflex_vacuum_agent():
    print("\n====== SIMPLE REFLEX VACUUM AGENT ======")
    rooms = {"A": random.randrange(2), "B": random.randrange(2)}
    location = random.choice(("A", "B"))
    cost = 0
    print("\nInitial environment:")
    display_environment(rooms["A"], rooms["B"])
    print(f"Initial agent location: Room {location}")
    for step in range(1, 4):
        print(f"\nStep {step}: Agent is in Room {location}")
        if rooms[location]:
            print(f"Room {location} is Dirty.\nAction: Suck")
            rooms[location] = 0
        else:
            next_room = other_room(location)
            print(f"Room {location} is Clean.\nAction: Move to Room {next_room}")
            location = next_room
        cost += 1
        print("Current environment:")
        display_environment(rooms["A"], rooms["B"])
        print(f"Agent location: Room {location}\nPerformance cost: {cost}")
    print("\nSimple Reflex Agent finished.\nFinal environment:")
    display_environment(rooms["A"], rooms["B"])
    print(f"Total performance cost: {cost}")


def goal_based_vacuum_agent():
    print("\n====== GOAL-BASED VACUUM AGENT ======")
    rooms = {"A": random.randrange(2), "B": random.randrange(2)}
    location = random.choice(("A", "B"))
    cost = 0
    print("\nInitial environment:")
    display_environment(rooms["A"], rooms["B"])
    print(f"Initial agent location: Room {location}")
    while rooms["A"] or rooms["B"]:
        if rooms[location]:
            print(f"\nGoal evaluation: Room {location} is Dirty.\nAction: Suck")
            rooms[location] = 0
        else:
            next_room = other_room(location)
            print(f"\nGoal evaluation: Room {location} is Clean.\nNavigating to Room {next_room}.")
            location = next_room
        cost += 1
        print("Current environment:")
        display_environment(rooms["A"], rooms["B"])
        print(f"Agent location: Room {location}\nPerformance cost: {cost}")
    print("\nGoal reached: Both rooms are Clean.\nFinal environment:")
    display_environment(rooms["A"], rooms["B"])
    print(f"Total performance cost: {cost}")


def main():
    while True:
        print("\n========== AI LAB PROGRAMS ==========")
        print("1. Tic-Tac-Toe Game\n2. Simple Reflex Vacuum Cleaner Agent")
        print("3. Goal-Based Vacuum Cleaner Agent\n4. Run all vacuum cleaner agents\n5. Exit")
        try:
            choice = int(input("Enter your choice (1-5): "))
        except ValueError:
            print("Invalid choice. Please select a number from 1 to 5.")
            continue
        if choice == 1:
            tic_tac_toe()
        elif choice == 2:
            simple_reflex_vacuum_agent()
        elif choice == 3:
            goal_based_vacuum_agent()
        elif choice == 4:
            simple_reflex_vacuum_agent()
            goal_based_vacuum_agent()
        elif choice == 5:
            print("Program terminated.")
            break
        else:
            print("Invalid choice. Please select a number from 1 to 5.")


if __name__ == "__main__":
    main()
