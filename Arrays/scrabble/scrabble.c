#include <cs50.h>
#include <ctype.h>
#include <stdio.h>
#include <string.h>

const int MAX_LETTERS = 26;

const int POINTS[MAX_LETTERS] = {1, 3, 3, 2,  1, 4, 2, 4, 1, 8, 5, 1, 3,
                                 1, 1, 3, 10, 1, 1, 1, 1, 4, 4, 8, 4, 10};

int getTextScore(string text);

int main(void)
{
    string playerOneText = get_string("Player 1: ");
    string playerTwoText = get_string("Player 2: ");

    int playerOneScore = getTextScore(playerOneText);
    int playerTwoScore = getTextScore(playerTwoText);

    if (playerOneScore > playerTwoScore)
    {
        printf("Player 1 wins!\n");
    }
    else if (playerOneScore < playerTwoScore)
    {
        printf("Player 2 wins!\n");
    }
    else
    {
        printf("Tie!\n");
    }
}

int getTextScore(string text)
{
    int textSize = strlen(text);

    int score = 0;

    for (int i = 0; i < textSize; i++)
    {
        char letter = tolower(text[i]);

        if (isalpha(letter))
        {
            int index = (int) letter - 'a';
            score += POINTS[index];
        }
    }

    return score;
}
