import heapq
from itertools import count


def misplaced_tiles(state, goal):
    return sum(tile != 0 and tile != goal[i] for i, tile in enumerate(state))


def manhattan_distance(state, goal):
    goal_positions = {tile: i for i, tile in enumerate(goal)}
    distance = 0
    for i, tile in enumerate(state):
        if tile:
            j = goal_positions[tile]
            x1, y1 = divmod(i, 3)
            x2, y2 = divmod(j, 3)
            distance += abs(x1 - x2) + abs(y1 - y2)
    return distance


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


def astar(initial, goal, heuristic):
    sequence = count()
    open_list = [(heuristic(initial, goal), next(sequence), initial)]
    g_score = {initial: 0}
    parent = {}
    closed = set()
    while open_list:
        _, _, current = heapq.heappop(open_list)
        if current in closed:
            continue
        if current == goal:
            path = [current]
            while path[-1] != initial:
                path.append(parent[path[-1]])
            return list(reversed(path))
        closed.add(current)
        for neighbor in get_neighbors(current):
            if neighbor in closed:
                continue
            new_g = g_score[current] + 1
            if neighbor not in g_score or new_g < g_score[neighbor]:
                g_score[neighbor] = new_g
                parent[neighbor] = current
                heapq.heappush(open_list, (new_g + heuristic(neighbor, goal), next(sequence), neighbor))
    return []


def display(path):
    if not path:
        print("No solution found")
        return
    print("Solution found!")
    print(f"Number of moves: {len(path) - 1}")
    for step, state in enumerate(path):
        print(f"\nStep {step}")
        for i in range(0, 9, 3):
            print(f"({state[i]}, {state[i + 1]}, {state[i + 2]})")


def main():
    initial = (1, 2, 3, 4, 0, 6, 7, 5, 8)
    goal = (1, 2, 3, 4, 5, 6, 7, 8, 0)
    print("A* SEARCH - MISPLACED TILES")
    display(astar(initial, goal, misplaced_tiles))
    print("\nA* SEARCH - MANHATTAN DISTANCE")
    display(astar(initial, goal, manhattan_distance))


if __name__ == "__main__":
    main()
