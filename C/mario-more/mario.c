#include <cs50.h>
#include <stdio.h>

#define MIN_HEIGHT 1
#define MAX_HEIGHT 8

void printPyramid(int height);

int main(void)
{
    int height = 0;

    do
    {
        height = get_int("Height: ");
    }
    while ((height < MIN_HEIGHT || height > MAX_HEIGHT));

    printPyramid(height);
}

void printPyramid(int height)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < height; j++)
        {
            if (j < ((height - i) - 1))
            {
                printf(" ");
            }
            else
            {
                printf("#");
            }
        }

        printf("  ");

        for (int j = 0; j < height; j++)
        {
            if (j < (i + 1))
            {
                printf("#");
            }
        }

        printf("\n");
    }
}