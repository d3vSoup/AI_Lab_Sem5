from dataclasses import dataclass, field


@dataclass
class Term:
    name: str
    args: list["Term"] = field(default_factory=list)


def is_variable(term):
    return not term.args and bool(term.name) and term.name[0] == "?"


def apply_subst(term, subst):
    if is_variable(term) and term.name in subst:
        return apply_subst(subst[term.name], subst)
    return Term(term.name, [apply_subst(arg, subst) for arg in term.args])


def occurs(var, term, subst):
    term = apply_subst(term, subst)
    if var.name == term.name and var.args == term.args:
        return True
    return any(occurs(var, arg, subst) for arg in term.args)


def unify(x, y, subst):
    x, y = apply_subst(x, subst), apply_subst(y, subst)
    if x.name == y.name and x.args == y.args:
        return True
    if is_variable(x):
        if occurs(x, y, subst):
            return False
        subst[x.name] = y
        return True
    if is_variable(y):
        if occurs(y, x, subst):
            return False
        subst[y.name] = x
        return True
    if x.name != y.name or len(x.args) != len(y.args):
        return False
    return all(unify(a, b, subst) for a, b in zip(x.args, y.args))


def format_term(term):
    if not term.args:
        return term.name
    return f"{term.name}({', '.join(format_term(arg) for arg in term.args)})"


def main():
    e1 = Term("Eats", [Term("?x"), Term("Apple")])
    e2 = Term("Eats", [Term("Riya"), Term("?y")])
    subst = {}
    if unify(e1, e2, subst):
        print("Unification Successful!")
        print("Substitution: {" + ", ".join(f"{key}: {format_term(value)}" for key, value in sorted(subst.items())) + "}")
        print(f"Expression 1: {format_term(apply_subst(e1, subst))}")
        print(f"Expression 2: {format_term(apply_subst(e2, subst))}")
    else:
        print("Unification Failed!")


if __name__ == "__main__":
    main()
