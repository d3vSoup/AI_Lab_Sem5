import random

N = 4


def heuristic(state):
    conflicts = 0
    for i in range(N):
        for j in range(i + 1, N):
            if state[i] == state[j] or abs(state[i] - state[j]) == abs(i - j):
                conflicts += 1
    return conflicts


def hill_climbing():
    while True:
        state = [random.randrange(N) for _ in range(N)]
        while True:
            h = heuristic(state)
            if h == 0:
                return state
            best_state = state[:]
            best_h = h
            for col in range(N):
                for row in range(N):
                    if row != state[col]:
                        neighbor = state[:]
                        neighbor[col] = row
                        neighbor_h = heuristic(neighbor)
                        if neighbor_h < best_h:
                            best_state, best_h = neighbor, neighbor_h
            if best_state == state:
                break
            state = best_state


def display_board(state):
    for row in range(N):
        print(" ".join("Q" if state[col] == row else "." for col in range(N)))


def main():
    solution = hill_climbing()
    print(f"Solution: {solution}")
    print(f"Heuristic: {heuristic(solution)}")
    print("Chessboard:")
    display_board(solution)


if __name__ == "__main__":
    main()
