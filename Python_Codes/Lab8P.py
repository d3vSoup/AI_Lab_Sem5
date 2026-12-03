VARIABLES = {"x", "y", "z"}


def unify(pattern, fact, theta):
    if len(pattern) != len(fact) or pattern[0] != fact[0]:
        return False
    for p, value in zip(pattern[1:], fact[1:]):
        if p in VARIABLES:
            if p in theta and theta[p] != value:
                return False
            theta[p] = value
        elif p != value:
            return False
    return True


def match_conditions(conditions, facts, index=0, theta=None):
    theta = {} if theta is None else theta
    if index == len(conditions):
        return [theta]
    results = []
    for fact in facts:
        new_theta = dict(theta)
        if unify(conditions[index], fact, new_theta):
            results.extend(match_conditions(conditions, facts, index + 1, new_theta))
    return results


def substitute(conclusion, theta):
    return tuple(theta.get(item, item) for item in conclusion)


def print_fact(fact):
    return f"{fact[0]}({', '.join(fact[1:])})"


def forward_chaining(kb, rules, query):
    print("Initial Knowledge Base:")
    for fact in kb:
        print(print_fact(fact))
    print("\nForward Chaining Process:")
    if query in kb:
        print("Query already exists in KB.")
        return True
    while True:
        new_facts = []
        for premises, conclusion in rules:
            for theta in match_conditions(premises, kb):
                result = substitute(conclusion, theta)
                if result not in kb and result not in new_facts:
                    new_facts.append(result)
                    print(f"Inferred: {print_fact(result)}")
                    if result == query:
                        print("\nQuery Proved Successfully!")
                        return True
        if not new_facts:
            break
        kb.extend(new_facts)
    print("\nQuery Cannot Be Proved!")
    return False


def main():
    kb = [
        ("American", "Robert"),
        ("Enemy", "A", "America"),
        ("Owns", "A", "T1"),
        ("Missile", "T1"),
    ]
    rules = [
        ([ ("Missile", "x") ], ("Weapon", "x")),
        ([ ("Missile", "x"), ("Owns", "A", "x") ], ("Sells", "Robert", "x", "A")),
        ([ ("Enemy", "x", "America") ], ("Hostile", "x")),
        ([ ("American", "x"), ("Weapon", "y"), ("Sells", "x", "y", "z"), ("Hostile", "z") ], ("Criminal", "x")),
    ]
    forward_chaining(kb, rules, ("Criminal", "Robert"))


if __name__ == "__main__":
    main()
