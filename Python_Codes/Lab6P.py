from itertools import product


def formulas(s, t):
    a = not (s or t)
    b = s and t
    c = t or not t
    return a, b, c


def read_boolean(prompt):
    true_values = {"true", "t", "1", "yes", "y"}
    false_values = {"false", "f", "0", "no", "n"}

    while True:
        value = input(prompt).strip().lower()
        if value in true_values:
            return True
        if value in false_values:
            return False
        print("Enter true/false, T/F, 1/0, or yes/no.")


def entails(conclusion):
    for s, t in product((False, True), repeat=2):
        a, _, _ = formulas(s, t)
        if a and not conclusion(s, t):
            return False, (s, t)
    return True, None


def main():
    s = read_boolean("Enter S (true/false): ")
    t = read_boolean("Enter T (true/false): ")
    a, b, c = formulas(s, t)

    print(f"For S={s}, T={t}: a={a}, b={b}, c={c}")

    for label, conclusion in (
        ("a entails b", lambda s, t: formulas(s, t)[1]),
        ("a entails c", lambda s, t: formulas(s, t)[2]),
    ):
        result, counterexample = entails(conclusion)
        print(f"{label}: {result}")
        if counterexample:
            s_value, t_value = counterexample
            print(
                "  Counterexample: "
                f"S={s_value}, T={t_value} makes a true and the conclusion false."
            )


if __name__ == "__main__":
    main()
