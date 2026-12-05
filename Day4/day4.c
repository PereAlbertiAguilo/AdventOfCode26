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

void put(int key)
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
    return -1;
}
int main()
{
    FILE *file = fopen("input.txt", "r");

    char *empty = "??????????";

    int res = 0;

    char buff[MAX_LEN * 4001] = {0};
    char line[MAX_LEN] = {0};
    while (fgets(line, MAX_LEN, file) != NULL)
    {
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n')
        {
            line[len - 1] = '\0';
            len--;
        }

        strcat(buff, line);
    }

    size_t len = strlen(buff);

    char candidate[len];
    candidate[0] = '\0';
    for (size_t i = 0; i < len; i++)
    {
        int c_len = i + 1;
        strncpy(candidate, buff, c_len);
        candidate[c_len] = '\0';
        char *aux = buff;
        while (strncmp(candidate, empty, c_len) == 0)
        {
            aux += c_len;
            strncpy(candidate, aux, c_len);
            candidate[c_len] = '\0';
        }

        int missmatch = 0;
        for (size_t j = c_len; j < len; j += c_len)
        {
            for (size_t k = 0; k < c_len && k + j < len; k++)
            {
                char c1 = candidate[k], c2 = buff[k + j];
                if (c1 != c2)
                {
                    if (c1 == '?')
                        candidate[k] = c2;
                    else if (c2 != '?')
                    {
                        missmatch = 1;
                        break;
                    }
                }
            }
            if (missmatch)
                break;
        }

        if (!missmatch)
        {
            res += c_len;
            break;
        }
    }

    printf("Res: %d", res);
    return 0;
}