#include <cs50.h>
#include <stdio.h>

int luhnTest(long number);
int extractFirstTwoDigits(long number);
int numberSize(long number);

int main(void)
{
    long number = 0;

    do
    {
        number = get_long("Number: ");
    }
    while (number < 1);

    if (luhnTest(number) != 0)
    {
        printf("INVALID\n");
        return 0;
    }

    int network = extractFirstTwoDigits(number);
    int size = numberSize(number);

    if ((network == 34 || network == 37) && size == 15)
    {
        printf("AMEX\n");
    }
    else if ((network >= 51 && network <= 55) && size == 16)
    {
        printf("MASTERCARD\n");
    }
    else if (((network / 10) == 4) && (size == 13 || size == 16))
    {
        printf("VISA\n");
    }
    else
    {
        printf("INVALID\n");
    }

    return 0;
}

int luhnTest(long number)
{
    int oddTest = 0;
    int evenTest = 0;
    int index = 0;

    while (number > 0)
    {
        int digit = (number % 10);

        if (index % 2 == 0)
        {
            evenTest += digit;
        }
        else
        {
            digit = digit * 2;

            while (digit > 9)
            {
                oddTest += 1;
                digit = (digit - 10);
            }

            oddTest += digit;
        }

        number = number / 10;
        index = index + 1;
    }

    return (oddTest + evenTest) % 10;
}

int extractFirstTwoDigits(long number)
{
    do
    {
        number = number / 10;
    }
    while (number > 100);

    return number;
}

int numberSize(long number)
{
    int size = 0;

    while (number > 1)
    {
        number = number / 10;
        size++;
    }

    return size;
}