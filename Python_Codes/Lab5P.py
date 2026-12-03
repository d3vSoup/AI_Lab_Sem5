import math
import random

N = 8


def count_conflicts(state):
    conflicts = 0
    for i in range(N):
        for j in range(i + 1, N):
            if state[i] == state[j] or abs(state[i] - state[j]) == j - i:
                conflicts += 1
    return conflicts


def get_neighbor(state):
    new_state = state[:]
    col = random.randrange(N)
    new_state[col] = random.randrange(N)
    return new_state


def simulated_annealing():
    current = [random.randrange(N) for _ in range(N)]
    current_cost = count_conflicts(current)
    temperature = 100.0
    cooling_rate = 0.995
    while temperature > 0.1 and current_cost != 0:
        next_state = get_neighbor(current)
        next_cost = count_conflicts(next_state)
        delta_e = current_cost - next_cost
        if delta_e > 0 or random.random() < math.exp(delta_e / temperature):
            current, current_cost = next_state, next_cost
        temperature *= cooling_rate
    return current, current_cost


def main():
    while True:
        solution, conflicts = simulated_annealing()
        if conflicts == 0:
            break
    print(f"Final Board Configuration: {solution}")
    print(f"Number of Conflicts: {conflicts}")
    for row in range(N):
        print(" ".join("Q" if solution[col] == row else "." for col in range(N)))


if __name__ == "__main__":
    main()
