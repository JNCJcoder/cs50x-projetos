from cs50 import get_int


def main():
    number = 0

    while number < 1:
        number = get_int("Number: ")

    oddTest = 0
    evenTest = 0
    digitOne = 0
    digitTwo = 0
    size = 0

    while number > 0:
        digitTwo = digitOne
        digitOne = number % 10

        if size % 2 == 0:
            evenTest += digitOne
        else:
            oddTest += ((digitOne * 2) // 10)
            oddTest += ((digitOne * 2) % 10)

        number = number // 10
        size = size + 1

    luhnTest = (oddTest + evenTest) % 10

    if luhnTest != 0:
        print("INVALID\n")
        exit(0)

    network = (digitOne * 10) + digitTwo

    if (network == 34 or network == 37) and size == 15:
        print("AMEX\n")
    elif (network >= 51 and network <= 55) and size == 16:
        print("MASTERCARD\n")
    elif digitOne == 4 and (size >= 13 and size <= 16):
        print("VISA\n")
    else:
        print("INVALID\n")


if __name__ == "__main__":
    main()
