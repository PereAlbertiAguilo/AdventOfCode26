#include <stdio.h>
#include <stdbool.h>

#define TABLE_SIZE 2003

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

int most_common()
{
    int kfirst = 0, ksecond = 0, kthird = 0;
    int first = 0, second = 0, third = 0;

    for (size_t i = 0; i < TABLE_SIZE; i++)
    {
        if (!hashTable[i].occupied)
            continue;

        int key = hashTable[i].key;
        int val = hashTable[i].value;
        if (val > first)
        {
            first = val;
            kfirst = key;
        }
        else if (val > second)
        {
            second = val;
            ksecond = key;
        }
        else if (val > third)
        {
            third = val;
            kthird = key;
        }
    }

    printf("Most common -> First: %d, Second: %d, Third: %d, Res: %d\n", kfirst, ksecond, kthird, (kfirst * ksecond * kthird));
    return first;
}

void least_common(int mc)
{
    int kfirst = 0, ksecond = 0, kthird = 0;
    int first = mc, second = mc, third = mc;

    for (size_t i = 0; i < TABLE_SIZE; i++)
    {
        if (!hashTable[i].occupied)
            continue;

        int key = hashTable[i].key;
        int val = hashTable[i].value;
        if (val < first)
        {
            third = second;
            second = first;
            first = val;
            kthird = ksecond;
            ksecond = kfirst;
            kfirst = key;
        }
        else if (val < second)
        {
            third = second;
            second = val;
            kthird = ksecond;
            ksecond = key;
        }
        else if (val < third)
        {
            third = val;
            kthird = key;
        }
    }

    printf("Least common -> "
           "First: key: %d val: %d, "
           "Second: key: %d val: %d, "
           "Third: key: %d val: %d, "
           "Res: %d\n",
           kfirst, first, ksecond, second, kthird, third, (kfirst * ksecond * kthird));
}

int main()
{
    FILE *file = fopen("input.txt", "r");

    int num;
    while (fscanf(file, "%d", &num) == 1)
    {
        insertOrIncrement(num);
    }

    int mc = most_common();
    printf("MC: %d\n", mc);
    least_common(mc);

    fclose(file);
    return 0;
}