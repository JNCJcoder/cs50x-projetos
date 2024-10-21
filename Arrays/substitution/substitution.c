#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

bool only_letters(string text);
bool checkAlphabetLetters(string text);

int main(int argc, string argv[])
{
    if (argc != 2)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (!only_letters(argv[1]))
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (strlen(argv[1]) != 26)
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    if (!checkAlphabetLetters(argv[1]))
    {
        printf("Usage: ./substitution key\n");
        return 1;
    }

    string key = argv[1];

    string plainText = get_string("plaintext:  ");
    int textSize = strlen(plainText);

    char cipherText[textSize];

    for (int i = 0; i < textSize; i++)
    {
        if (isalpha(plainText[i]))
        {
            char offset = isupper(plainText[i]) ? 'A' : 'a';

            int letterPosition = plainText[i] - offset;
            char cypher = key[letterPosition];

            if (isupper(plainText[i]))
            {
                cipherText[i] = toupper(cypher);
            }
            else
            {
                cipherText[i] = tolower(cypher);
            }
        }
        else
        {
            cipherText[i] = plainText[i];
        }
    }

    cipherText[textSize] = '\0';

    printf("ciphertext:  %s\n", cipherText);
}

bool only_letters(string text)
{
    int textSize = strlen(text);

    for (int i = 0; i < textSize; i++)
    {
        if (!isalpha(text[i]))
        {
            return false;
        }
    }

    return true;
}

bool checkAlphabetLetters(string text)
{
    int occurrences[26];

    for (int i = 0; i < 26; i++)
    {
        occurrences[i] = 0;
    }

    int textSize = strlen(text);

    for (int i = 0; i < textSize; i++)
    {
        char offset = isupper(text[i]) ? 'A' : 'a';

        int letterPosition = text[i] - offset;

        if (occurrences[letterPosition] == 0)
        {
            occurrences[letterPosition] = 1;
        }
    }

    for (int i = 0; i < 26; i++)
    {
        if (occurrences[i] == 0)
        {
            return false;
        }
    }

    return true;
}
