#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_digits(string text);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    if (!only_digits(argv[1]))
    {
        printf("Usage: ./caesar key\n");
        return 1;
    }

    int key = atoi(argv[1]);

    string plainText = get_string("plaintext:  ");
    int textSize = strlen(plainText);

    char cipherText[textSize];

    for (int i = 0; i < textSize; i++)
    {
        if (isalpha(plainText[i]))
        {
            char offset = isupper(plainText[i]) ? 'A' : 'a';

            char letter = plainText[i] - offset;
            char cipher = (letter + key) % 26;

            cipherText[i] = cipher + offset;
        }
        else
        {
            cipherText[i] = plainText[i];
        }
    }

    cipherText[textSize] = '\0';

    printf("ciphertext:  %s\n", cipherText);
}

bool only_digits(string text)
{
    int textSize = strlen(text);

    for (int i = 0; i < textSize; i++)
    {
        if (!isdigit(text[i]))
        {
            return false;
        }
    }

    return true;
}
