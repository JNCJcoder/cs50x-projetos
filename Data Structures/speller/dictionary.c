#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>

#include "dictionary.h"

typedef struct node
{
    char word[LENGTH + 1];
    struct node *next;
} node;

const unsigned int N = 10009;

node *table[N];

bool check(const char *word)
{
    unsigned int index = hash(word);
    
    node *pointer = table[index];

    while (pointer != NULL)
    {
        if (strcasecmp(word, pointer->word) == 0)
        {
            return true;
        }

        pointer = pointer->next;
    }

    return false;
}

unsigned int hash(const char *word)
{
    unsigned int hash = 0;
    unsigned int base = 31;

    while (*word)
    {
        hash = (hash * base + toupper(*word)) % N;
        word++;
    }

    return hash;
}

bool load(const char *dictionary)
{
    char word[LENGTH + 1];

    FILE *source = fopen(dictionary, "r");

    if (source == NULL)
    {
        return false;
    }

    while (fscanf(source, "%s", word) != EOF)
    {
        node *pointer = malloc(sizeof(node));

        if (pointer == NULL)
        {
            fclose(source);
            unload();

            return false;
        }

        strcpy(pointer->word, word);
        pointer->next = NULL;

        unsigned int index = hash(word);

        pointer->next = table[index];
        table[index] = pointer;
    }

    fclose(source);

    return true;
}

unsigned int size(void)
{
    unsigned int size = 0;

    for (unsigned int i = 0; i < N; i++)
    {
        node *pointer = table[i];

        while (pointer != NULL)
        {
            size++;
            pointer = pointer->next;
        }
    }

    return size;
}

bool unload(void)
{
    for (unsigned int i = 0; i < N; i++)
    {
        node *pointer = table[i];

        while (pointer != NULL)
        {
            node *temporary = pointer;
            pointer = pointer->next;
            
            free(temporary);
        }

        table[i] = NULL;
    }

    return true;
}
