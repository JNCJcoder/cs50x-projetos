#include <cs50.h>
#include <stdio.h>

#define MAX_CANDIDATES 9

int preferences[MAX_CANDIDATES][MAX_CANDIDATES];

bool locked[MAX_CANDIDATES][MAX_CANDIDATES];

typedef struct
{
    int winner;
    int loser;
} pair;

string candidates[MAX_CANDIDATES];
pair pairs[MAX_CANDIDATES * (MAX_CANDIDATES - 1) / 2];

int pair_count;
int candidate_count;

bool vote(int rank, string name, int ranks[]);
void record_preferences(int ranks[]);
void add_pairs(void);
void sort_pairs(void);
void lock_pairs(void);
void print_winner(void);

int main(int argc, string argv[])
{
    if (argc < 2)
    {
        printf("Usage: tideman [candidate ...]\n");
        return 1;
    }

    candidate_count = argc - 1;

    if (candidate_count > MAX_CANDIDATES)
    {
        printf("Maximum number of candidates is %i\n", MAX_CANDIDATES);
        return 1;
    }

    for (int i = 0; i < candidate_count; i++)
    {
        candidates[i] = argv[i + 1];
    }

    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            locked[i][j] = false;
        }
    }

    pair_count = 0;
    int voter_count = get_int("Number of voters: ");

    for (int i = 0; i < voter_count; i++)
    {
        int ranks[candidate_count];

        for (int j = 0; j < candidate_count; j++)
        {
            string name = get_string("Rank %i: ", j + 1);

            if (!vote(j, name, ranks))
            {
                printf("Invalid vote.\n");
                return 1;
            }
        }

        record_preferences(ranks);

        printf("\n");
    }

    add_pairs();
    sort_pairs();
    lock_pairs();
    print_winner();

    return 0;
}

bool vote(int rank, string name, int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        if (strcmp(candidates[i], name) == 0)
        {
            ranks[rank] = i;
            return true;
        }
    }

    return false;
}

void record_preferences(int ranks[])
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = i + 1; j < candidate_count; j++)
        {
            int winner = ranks[i];
            int loser = ranks[j];
            preferences[winner][loser]++;
        }
    }
}

void add_pairs(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        for (int j = 0; j < candidate_count; j++)
        {
            if (preferences[i][j] > preferences[j][i])
            {
                pairs[pair_count].winner = i;
                pairs[pair_count].loser = j;
                pair_count++;
            }
        }
    }
}

void sort_pairs(void)
{
    int pair_count_idx = pair_count - 1;

    for (int i = 0; i < pair_count_idx; i++)
    {
        int pair_count_jdx = pair_count_idx - i;

        for (int j = 0; j < pair_count_jdx; j++)
        {
            int j0_winner = pairs[j].winner;
            int j0_loser = pairs[j].loser;

            int j1_winner = pairs[j + 1].winner;
            int j1_loser = pairs[j + 1].loser;

            int preference_j0 = preferences[j0_winner][j0_loser];
            int preference_j1 = preferences[j1_winner][j1_loser];

            if (preference_j0 < difference_j1)
            {
                pair temp = pairs[j];
                pairs[j] = pairs[j + 1];
                pairs[j + 1] = temp;
            }
        }
    }
}

bool is_cycle(int start, bool visited[])
{
    if (visited[start])
    {
        return true;
    }

    visited[start] = true;

    for (int i = 0; i < candidate_count; i++)
    {
        if (locked[start][i] && is_cycle(i, visited))
        {
            return true;
        }
    }

    visited[start] = false;

    return false;
}

void lock_pairs(void)
{
    bool visited[candidate_count];

    for (int i = 0; i < candidate_count; i++)
    {
        visited[i] = false;
    }

    for (int i = 0; i < pair_count; i++)
    {
        locked[pairs[i].winner][pairs[i].loser] = true;

        if (is_cycle(pairs[i].winner, visited))
        {
            locked[pairs[i].winner][pairs[i].loser] = false;
        }
    }
}

void print_winner(void)
{
    for (int i = 0; i < candidate_count; i++)
    {
        bool winner = true;

        for (int j = 0; j < candidate_count; j++)
        {
            if (locked[j][i])
            {
                winner = false;
                break;
            }
        }

        if (winner)
        {
            printf("%s\n", candidates[i]);
            
            return;
        }
    }
}