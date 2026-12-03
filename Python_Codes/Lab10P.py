from dataclasses import dataclass, field


@dataclass
class Node:
    is_leaf: bool
    value: int = 0
    children: list["Node"] = field(default_factory=list)


def leaf(value):
    return Node(True, value)


def branch(children):
    return Node(False, 0, children)


def print_node(node):
    if node.is_leaf:
        print(node.value, end="")
    else:
        print("[", end="")
        for i, child in enumerate(node.children):
            if i:
                print(", ", end="")
            print_node(child)
        print("]", end="")


def alpha_beta(node, alpha, beta, maximizing, path="Root"):
    if node.is_leaf:
        print(f"Visited leaf: {node.value}")
        return node.value
    if maximizing:
        value = float("-inf")
        for i, child in enumerate(node.children):
            value = max(value, alpha_beta(child, alpha, beta, False, f"{path} -> {i + 1}"))
            alpha = max(alpha, value)
            if alpha >= beta:
                print(f"Pruned at MAX node: {path}")
                for pruned in node.children[i + 1:]:
                    print("Pruned subtree: ", end="")
                    print_node(pruned)
                    print()
                break
        return int(value)
    value = float("inf")
    for i, child in enumerate(node.children):
        value = min(value, alpha_beta(child, alpha, beta, True, f"{path} -> {i + 1}"))
        beta = min(beta, value)
        if beta <= alpha:
            print(f"Pruned at MIN node: {path}")
            for pruned in node.children[i + 1:]:
                print("Pruned subtree: ", end="")
                print_node(pruned)
                print()
            break
    return int(value)


def main():
    tree = branch([
        branch([branch([leaf(10), leaf(9)]), branch([leaf(14), leaf(18)])]),
        branch([branch([leaf(5), leaf(4)]), branch([leaf(50), leaf(3)])]),
    ])
    print("ALPHA-BETA PRUNING\n-------------------")
    result = alpha_beta(tree, float("-inf"), float("inf"), True)
    print(f"\nOptimal Root Value: {result}")
    print("Alpha-Beta Pruning Completed")


if __name__ == "__main__":
    main()
