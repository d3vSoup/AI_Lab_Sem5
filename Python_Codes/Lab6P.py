def kb(model):
    p, q, r = model["P"], model["Q"], model["R"]
    return ((not q or p) and (not p or not q) and (q or r))


def query(model, choice):
    p, q, r = model["P"], model["Q"], model["R"]
    if choice == 1:
        return r
    if choice == 2:
        return not r or p
    return not q or r


def tt_check_all(symbols, model, choice):
    if not symbols:
        return not kb(model) or query(model, choice)
    symbol, *rest = symbols
    model_true = dict(model, **{symbol: True})
    model_false = dict(model, **{symbol: False})
    return tt_check_all(rest, model_true, choice) and tt_check_all(rest, model_false, choice)


def main():
    symbols = ["P", "Q", "R"]
    labels = ["KB entails R", "KB entails R -> P", "KB entails Q -> R"]
    for choice, label in enumerate(labels, start=1):
        result = tt_check_all(symbols, {}, choice)
        print(f"{label}: {str(result).lower()}")


if __name__ == "__main__":
    main()
