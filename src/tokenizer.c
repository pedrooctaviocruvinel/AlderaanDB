#include "tokenizer.h"

#include <ctype.h>
#include <string.h>

static int is_space(char character)
{
    return isspace((unsigned char)character);
}

static int is_digit(char character)
{
    return isdigit((unsigned char)character);
}

static int is_word_start(char character)
{
    return isalpha((unsigned char)character) || character == '_';
}

static int is_symbol(char character)
{
    return character != '\0' && strchr("(),;*=<>+-/.", character) != NULL;
}

struct token tokenizer_next(struct tokenizer *tokenizer)
{
    const char *current = tokenizer->position;

    while (is_space(*current))
    {
        current++;
    }

    struct token token = {.type = TOKEN_ERROR, .start = current};

    if (*current == '\0')
    {
        token.type = TOKEN_END;
    }
    else if (is_word_start(*current))
    {
        token.type = TOKEN_WORD;

        while (is_word_start(*current) || is_digit(*current))
        {
            current++;
        }
    }
    else if (is_digit(*current))
    {
        token.type = TOKEN_NUMBER;

        while (is_digit(*current))
        {
            current++;
        }
    }
    else if (*current == '\'')
    {
        current++;

        while (*current != '\0' && *current != '\'')
        {
            current++;
        }

        if (*current == '\'')
        {
            token.type = TOKEN_STRING;

            current++;
        }
    }
    else
    {
        if (is_symbol(*current))
        {
            token.type = TOKEN_SYMBOL;
        }

        current++;
    }

    token.length = (size_t)(current - token.start);

    tokenizer->position = current;

    return token;
}

const char *token_type_name(enum token_type type)
{
    switch (type)
    {
    case TOKEN_WORD:
        return "WORD";
    case TOKEN_NUMBER:
        return "NUMBER";
    case TOKEN_STRING:
        return "STRING";
    case TOKEN_SYMBOL:
        return "SYMBOL";
    case TOKEN_END:
        return "END";
    case TOKEN_ERROR:
        return "ERROR";
    }

    return "UNKNOWN";
}
