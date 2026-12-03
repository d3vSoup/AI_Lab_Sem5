from dataclasses import dataclass


@dataclass
class Literal:
    neg: bool
    pred: str
    args: list[str]


def substitute(term, substitutions):
    seen = set()
    while term in substitutions and term not in seen:
        seen.add(term)
        term = substitutions[term]
    return term


def apply_substitution(clause, substitutions):
    return [Literal(lit.neg, lit.pred, [substitute(arg, substitutions) for arg in lit.args]) for lit in clause]


def resolve(c1, c2, i, j, substitutions):
    c1 = apply_substitution(c1, substitutions)
    c2 = apply_substitution(c2, substitutions)
    return c1[:i] + c1[i + 1:] + c2[:j] + c2[j + 1:]


def display(clause):
    if not clause:
        return "{}"
    parts = []
    for literal in clause:
        args = ",".join(literal.args)
        parts.append(("~" if literal.neg else "") + f"{literal.pred}({args})")
    return " OR ".join(parts)


def main():
    c1 = [Literal(True, "food", ["x"]), Literal(False, "likes", ["John", "x"])]
    c4 = [Literal(True, "eats", ["x", "y"]), Literal(False, "killed", ["x"]), Literal(False, "food", ["y"])]
    c5 = [Literal(False, "eats", ["Anil", "Peanuts"])]
    c6 = [Literal(False, "alive", ["Anil"])]
    c9 = [Literal(True, "alive", ["x"]), Literal(True, "killed", ["x"])]
    c10 = [Literal(True, "likes", ["John", "Peanuts"])]
    print("FIRST ORDER LOGIC RESOLUTION\n--------------------------------")
    r1 = resolve(c10, c1, 0, 1, {"x": "Peanuts"})
    print(f"Step 1: {display(r1)}")
    r2 = resolve(c4, c5, 0, 0, {"x": "Anil", "y": "Peanuts"})
    print(f"Step 2: {display(r2)}")
    r3 = resolve(c9, c6, 0, 0, {"x": "Anil"})
    print(f"Step 3: {display(r3)}")
    r4 = resolve(r2, r3, 0, 0, {})
    print(f"Step 4: {display(r4)}")
    r5 = resolve(r4, r1, 0, 0, {})
    print(f"Step 5: {display(r5)}")
    if not r5:
        print("\nEmpty clause obtained!\nHence, John likes Peanuts.\nQUERY PROVED SUCCESSFULLY")


if __name__ == "__main__":
    main()
