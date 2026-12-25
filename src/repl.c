#define _POSIX_C_SOURCE 200809L

#include "repl.h"
#include "tokenizer.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void print_tokens(const char *line)
{
    struct tokenizer tokenizer = {.position = line};

    struct token token = tokenizer_next(&tokenizer);

    while (token.type != TOKEN_END)
    {
        printf("%-6s %.*s\n", token_type_name(token.type), (int)token.length, token.start);

        token = tokenizer_next(&tokenizer);
    }
}

static int handle_line(const char *line)
{
    if (line[0] == '\0')
    {
        return 1;
    }
    else if (strcmp(line, "\\q") == 0)
    {
        return 0;
    }

    print_tokens(line);

    return 1;
}

void repl_run(void)
{
    char *line = NULL;

    size_t capacity = 0;

    int running = 1;

    while (running)
    {
        printf("alderaan=# ");

        fflush(stdout);

        ssize_t length = getline(&line, &capacity, stdin);

        if (length == -1)
        {
            break;
        }
        else if (line[length - 1] == '\n')
        {
            line[length - 1] = '\0';
        }

        running = handle_line(line);
    }

    free(line);
}
