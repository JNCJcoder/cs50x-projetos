from cs50 import get_float
from math import floor


def main():
    dollar = 0.00

    while dollar <= 0.00:
        dollar = get_float("Change: ")

    cents = floor(dollar * 100)
    coins = 0

    while cents != 0:
        if cents >= 25:
            cents -= 25
        elif cents >= 10:
            cents -= 10
        elif cents >= 5:
            cents -= 5
        elif cents >= 1:
            cents -= 1

        coins += 1

    print(coins)


if __name__ == "__main__":
    main()
