#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_LEN 512
#define MAX_OPTS 64
#define OPT_LEN 16
#define MAX_RES 32
#define MAX_DISPLAY 9999

void remove_brackets(char *in, char *out)
{
    size_t len = strlen(in);
    strncpy(out, in + 1, len - 2);
    out[len - 2] = '\0';
}

long long to_int(char *in)
{
    char *end;
    return strtoll(in, &end, 10);
}

void to_string(int val, char *out)
{
    sprintf(out, "%d", val);
}

long long multiply(int curr, char *in)
{
    int val = to_int(in + 1);
    return curr * val;
}

long long divide(int curr, char *in)
{
    int val = to_int(in + 1);
    return curr / val;
}

long long change(int curr, char *in)
{
    char curr_s[MAX_RES];
    to_string(curr, curr_s);
    size_t len = strlen(curr_s);
    char c1 = in[0];
    char c2 = in[3];
    for (size_t i = 0; i < len; i++)
    {
        if (curr_s[i] == c1)
            curr_s[i] = c2;
    }
    return to_int(curr_s);
}

long long oct(long long curr)
{
    char curr_s[MAX_RES];
    sprintf(curr_s, "%llo", curr);
    return to_int(curr_s);
}

long long bksp(int curr)
{
    char curr_s[MAX_RES];
    to_string(curr, curr_s);
    size_t len = strlen(curr_s);
    curr_s[len - 1] = '\0';
    return to_int(curr_s);
}

long long apply_op(long long curr, char *op)
{
    long long next_val;
    if (op[0] == '*')
        next_val = multiply(curr, op);
    else if (op[0] == '/')
        next_val = divide(curr, op);
    else if (op[0] == 'b')
        next_val = bksp(curr);
    else if (op[0] == 'o')
        next_val = oct(curr);
    else if (strstr(op, "->") != NULL)
        next_val = change(curr, op);
    else
        next_val = curr * 10 + to_int(op);

    if (next_val > MAX_DISPLAY)
        return curr;

    return next_val;
}

int contains(long long nums[512], int len, long long val)
{
    for (int i = 0; i < len; i++)
    {
        if (nums[i] == val)
            return 1;
    }
    return 0;
}

int main()
{
    FILE *file = fopen("input.txt", "r");

    char line[MAX_LEN] = {0};
    fgets(line, MAX_LEN, file);
    fclose(file);

    printf("%s\n", line);

    char opts[MAX_OPTS][OPT_LEN];
    int opt_count = 0;
    char *tok = strtok(line, " \r\n");
    while (tok != NULL)
    {
        remove_brackets(tok, opts[opt_count++]);
        tok = strtok(NULL, " \r\n");
    }

    int visited[MAX_DISPLAY + 1] = {0};
    int queue[MAX_DISPLAY + 1];
    int head = 0, tail = 0;

    visited[0] = 1;
    queue[tail++] = 0;

    while (head < tail)
    {
        long long curr = queue[head++];
        for (int op = 0; op < opt_count; op++)
        {
            long long next_val = apply_op(curr, opts[op]);
            if (!visited[next_val])
            {
                visited[next_val] = 1;
                queue[tail++] = (int)next_val;
            }
        }
    }

    long long res = 0;
    for (int i = 0; i <= MAX_DISPLAY; i++)
    {
        if (visited[i])
            res += i;
    }

    printf("\nRes: %d\n", res);
    return 0;
}