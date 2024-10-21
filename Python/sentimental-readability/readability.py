
from cs50 import get_string


def main():
    text = get_string("Text: ")

    letters = 0
    words = 1
    sentences = 0

    for letter in text:
        if letter.isspace():
            words += 1

        if letter.isalpha():
            letters += 1

        if letter == "!" or letter == "?" or letter == ".":
            sentences += 1

    index = colemanIndex(letters, words, sentences)

    if index < 1:
        print("Before Grade 1")
    elif index >= 16:
        print("Grade 16+")
    else:
        print("Grade", index)


def colemanIndex(letters, words, sentences):
    L = (letters / words) * 100
    S = (sentences / words) * 100

    index = round(0.0588 * L - 0.296 * S - 15.8)

    return index


if __name__ == "__main__":
    main()
