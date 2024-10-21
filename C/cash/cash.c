#include <cs50.h>
#include <stdio.h>

int main(void)
{
    int cents = 0;
    int coins = 0;

    do
    {
        cents = get_int("Change owed: ");
    }
    while (cents < 0);

    while (cents != 0)
    {
        if (cents >= 25)
        {
            cents -= 25;
        }
        else if (cents >= 10)
        {
            cents -= 10;
        }
        else if (cents >= 5)
        {
            cents -= 5;
        }
        else if (cents >= 1)
        {
            cents -= 1;
        }    

        coins++;
    }

    printf("%i\n", coins);
}
