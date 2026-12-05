#include <stdio.h>
#include <stdlib.h>

#define SIZE 141

int squares(int i, int j, char mat[SIZE][SIZE + 1])
{
    if (j >= SIZE - 2 || i >= SIZE - 2)
        return 0;
    int max_sq = __min(SIZE - i - 1, SIZE - j - 1);
    int times = max_sq;
    int res = 0;
    for (size_t k = 0; k < times; k++)
    {
        int di = i + max_sq, dj = j + max_sq;
        char tr = mat[i][dj];
        char bl = mat[di][j];
        char br = mat[di][dj];
        if (tr == '#' && bl == '#' && br == '#')
            res++;
        max_sq--;
    }

    return res;
}

int rotations(int i, int j, char mat[SIZE][SIZE + 1])
{
    if (j <= 0 || i >= SIZE - 3)
        return 0;
    int res = 0;
    for (size_t di = i + 1; di < SIZE - 1; di++)
    {
        for (size_t dj = 0; dj < j; dj++)
        {
            if (mat[di][dj] != '#')
                continue;

            int dr = di - i;
            int dc = dj - j;

            if (j + dr >= SIZE || dj + dr >= SIZE || i - dc >= SIZE || di - dc >= SIZE)
                continue;

            char v1 = mat[i - dc][j + dr];
            char v2 = mat[di - dc][dj + dr];

            if (v1 == '#' && v2 == '#')
                res++;
        }
    }

    return res;
}

int main()
{
    FILE *file = fopen("input.txt", "r");
    char mat[SIZE][SIZE + 1];

    int row = 0, col = 0;
    char c;
    while (fscanf(file, "%c", &c) == 1)
    {
        if (c == '\n')
            continue;
        mat[row][col] = c;
        col++;
        if (col > SIZE - 1)
        {
            mat[row][col] = '\0';
            row++;
            col = 0;
        }
    }

    int res = 0;
    for (size_t i = 0; i < SIZE - 1; i++)
    {
        for (size_t j = 0; j < SIZE - 1; j++)
        {
            char c = mat[i][j];
            if (c == '#')
            {
                res += squares(i, j, mat);
                res += rotations(i, j, mat);
            }
        }
    }

    printf("Res: %d", res);
    fclose(file);
    return 0;
}