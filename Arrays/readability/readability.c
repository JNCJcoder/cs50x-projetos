#include <cs50.h>
#include <ctype.h>
#include <math.h>
#include <stdio.h>
#include <string.h>

int colemanIndex(int letters, int words, int sentences);

int main(void)
{
    string text = get_string("Text: ");
    int textSize = strlen(text);

    int words = 0;
    int letters = 0;
    int sentences = 0;

    for (int i = 0; i < textSize; i++)
    {
        if (isspace(text[i]) || (text[i] == '\0'))
        {
            words++;
        }

        if (isalpha(text[i]))
        {
            letters++;
        }

        if ((text[i] == '.') || (text[i] == '!') || (text[i] == '?'))
        {
            sentences++;
        }
    }

    int index = colemanIndex(letters, words, sentences);

    if (index < 1)
    {
        printf("Before Grade 1\n");
    }
    else if (index >= 16)
    {
        printf("Grade 16+\n");
    }
    else
    {
        printf("Grade %i\n", index);
    }
}

int colemanIndex(int letters, int words, int sentences)
{
    float L = ((float) letters / (float) words) * 100;
    float S = ((float) sentences / (float) words) * 100;

    float index = round(0.0588 * L - 0.296 * S - 15.8);

    return index;
}
