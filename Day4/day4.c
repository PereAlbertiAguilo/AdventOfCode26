#include <stdio.h>
#include <string.h>
#include <stdbool.h>

#define TABLE_SIZE 23
#define MAX_LEN 10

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

void put(int key, int val)
{
    unsigned int idx = hash(key);
    while (hashTable[idx].occupied)
    {
        if (hashTable[idx].key == key)
        {
            hashTable[idx].value = val;
            return;
        }
        idx = (idx + 1) % TABLE_SIZE;
    }
    hashTable[idx].key = key;
    hashTable[idx].value = val;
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
    return -1;
}
int main()
{
    FILE *file = fopen("input.txt", "r");

    int res = 0;

    int i = 0;
    char buff[MAX_LEN] = {0};
    while (fgets(buff, MAX_LEN, file) != NULL)
    {
        size_t len = strlen(buff);
        if (len > 0 && buff[len - 1] == '\n')
        {
            buff[len - 1] = '\0';
            len--;
        }

        printf("Length: %d\n", len);
        for (size_t i = 0; i < len; i++)
        {
            char c = buff[i];
            if (c != '?')
                printf("Pos: %ld, Char:%c\n", i, c);
        }

        printf("\n");
        if (i > 5)
            return 0;
        i++;
    }

    printf("Res: %d", res);
    return 0;
}