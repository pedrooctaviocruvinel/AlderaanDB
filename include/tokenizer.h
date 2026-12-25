#ifndef TOKENIZER_H
#define TOKENIZER_H

#include <stddef.h>

enum token_type
{
    TOKEN_WORD,
    TOKEN_NUMBER,
    TOKEN_STRING,
    TOKEN_SYMBOL,
    TOKEN_END,
    TOKEN_ERROR
};

struct token
{
    enum token_type type;
    const char *start;
    size_t length;
};

struct tokenizer
{
    const char *position;
};

struct token tokenizer_next(struct tokenizer *tokenizer);

const char *token_type_name(enum token_type type);

#endif
