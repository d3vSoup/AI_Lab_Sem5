from collections import deque


def get_neighbors(state):
    zero = state.index(0)
    row, col = divmod(zero, 3)
    neighbors = []
    for dr, dc in ((-1, 0), (1, 0), (0, -1), (0, 1)):
        r, c = row + dr, col + dc
        if 0 <= r < 3 and 0 <= c < 3:
            pos = r * 3 + c
            next_state = list(state)
            next_state[zero], next_state[pos] = next_state[pos], next_state[zero]
            neighbors.append(tuple(next_state))
    return neighbors


def display(state):
    for i in range(0, 9, 3):
        print(f"({state[i]}, {state[i + 1]}, {state[i + 2]})")
    print()


def dfs(initial, goal):
    stack = [initial]
    visited = {initial}
    parent = {}
    while stack:
        state = stack.pop()
        if state == goal:
            path = [goal]
            while path[-1] != initial:
                path.append(parent[path[-1]])
            return list(reversed(path))
        for next_state in get_neighbors(state):
            if next_state not in visited:
                visited.add(next_state)
                parent[next_state] = state
                stack.append(next_state)
    return []


def depth_limited_dfs(state, goal, depth, path):
    if state == goal:
        return True
    if depth == 0:
        return False
    for next_state in get_neighbors(state):
        if next_state not in path:
            path.append(next_state)
            if depth_limited_dfs(next_state, goal, depth - 1, path):
                return True
            path.pop()
    return False


def ids(initial, goal):
    depth = 0
    while True:
        print(f"Searching at depth: {depth}")
        path = [initial]
        if depth_limited_dfs(initial, goal, depth, path):
            return path
        depth += 1


def main():
    initial = (1, 2, 3, 0, 4, 6, 7, 5, 8)
    goal = (1, 2, 3, 4, 5, 6, 7, 8, 0)
    print("\n========== DFS ==========")
    solution = dfs(initial, goal)
    if solution:
        print("Goal Found!")
        print(f"Number of moves: {len(solution) - 1}")
        for step, state in enumerate(solution):
            print(f"Step {step}")
            display(state)
    else:
        print("No solution found")
    print("\n========== IDS ==========")
    solution = ids(initial, goal)
    if solution:
        print("\nGoal Found!")
        print(f"Number of moves: {len(solution) - 1}")
        for step, state in enumerate(solution):
            print(f"Step {step}")
            display(state)
    else:
        print("No solution found")


if __name__ == "__main__":
    main()
