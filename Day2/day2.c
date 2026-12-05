#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 6

typedef struct
{
    int key;
    int value;
    bool occupied;
} Entry;

Entry hashTable[TABLE_SIZE];

unsigned int hash(int key)
{
    return ((unsigned int)key) % TABLE_SIZE;
}

void insertOrIncrement(int key)
{
    unsigned int idx = hash(key);
    while (hashTable[idx].occupied)
    {
        if (hashTable[idx].key == key)
        {
            hashTable[idx].value++;
            return;
        }
        idx = (idx + 1) % TABLE_SIZE;
    }
    hashTable[idx].key = key;
    hashTable[idx].value = 1;
    hashTable[idx].occupied = true;
}

int get(int key)
{
    unsigned int idx = hash(key);
    while (hashTable[idx].occupied)
    {
        if (hashTable[idx].key == key)
        {
            return hashTable[idx].value;
        }
        idx = (idx + 1) % TABLE_SIZE;
    }
    return 0;
}

int main1()
{
    FILE *file = fopen("input.txt", "r");

    long res = 0;

    char *wp = "roygbv";
    int max_pos = strlen(wp);
    int last_pos = 0;

    char c;
    while (fscanf(file, "%c", &c) == 1)
    {
        int moves = 0;
        while (1)
        {
            if (c == wp[last_pos] && moves > 0)
                break;
            moves++;
            last_pos++;
            if (last_pos == max_pos)
                last_pos = 0;
        }
        res += moves;
    }

    printf("Res: %ld", res);
    fclose(file);

    return 0;
}

int main()
{
    FILE *file = fopen("input.txt", "r");

    long res = 0;

    char c;
    while (fscanf(file, "%c", &c) == 1)
    {
        insertOrIncrement(c);
    }

    char *mwp = "rvbgyo";
    int len = strlen(mwp);

    char *wp = "roygbv";
    int max_pos = strlen(wp);

    int last_pos = 0;
    for (size_t i = 0; i < len; i++)
    {
        char c = mwp[i];
        int times = get(c);
        if (times == 0)
            continue;

        for (size_t i = 0; i < times; i++)
        {
            int moves = 0;
            while (1)
            {
                if (c == wp[last_pos] && moves > 0)
                    break;
                moves++;
                last_pos++;
                if (last_pos == max_pos)
                    last_pos = 0;
            }
            res += moves;
        }
    }

    printf("Res: %ld", res);
    fclose(file);

    return 0;
}