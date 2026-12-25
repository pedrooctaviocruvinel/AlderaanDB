#include "tokenizer.h"

#include <stdio.h>
#include <string.h>

#define MAX_TOKENS 32

struct expected_token
{
    enum token_type type;
    const char *text;
};

static int failures = 0;

static void read_all_tokens(const char *sql, struct token tokens[MAX_TOKENS])
{
    struct tokenizer tokenizer = {.position = sql};

    for (size_t i = 0; i < MAX_TOKENS; i++)
    {
        tokens[i] = tokenizer_next(&tokenizer);

        if (tokens[i].type == TOKEN_END)
        {
            return;
        }
    }
}

static void assert_tokens(const char *test_name, const struct expected_token *expected, const struct token *received)
{
    for (size_t i = 0; i < MAX_TOKENS; i++)
    {
        int same_type = received[i].type == expected[i].type;
        int same_text = received[i].length == strlen(expected[i].text) && memcmp(received[i].start, expected[i].text, received[i].length) == 0;

        if (!same_type || !same_text)
        {
            printf("FAILED: %s, token %zu\n", test_name, i + 1);
            printf("  expected %s [%s]\n", token_type_name(expected[i].type), expected[i].text);
            printf("  received %s [%.*s]\n", token_type_name(received[i].type), (int)received[i].length, received[i].start);

            failures++;

            return;
        }

        if (expected[i].type == TOKEN_END)
        {
            printf("passed: %s\n", test_name);

            return;
        }
    }

    printf("FAILED: %s, more than %d tokens\n", test_name, MAX_TOKENS);

    failures++;
}

static void test_insert_statement_is_split_into_tokens(void)
{
    /* Arrange */
    const char *sql = "INSERT INTO users VALUES (1, 'Leia');";
    const struct expected_token expected[] = {
        {TOKEN_WORD, "INSERT"},
        {TOKEN_WORD, "INTO"},
        {TOKEN_WORD, "users"},
        {TOKEN_WORD, "VALUES"},
        {TOKEN_SYMBOL, "("},
        {TOKEN_NUMBER, "1"},
        {TOKEN_SYMBOL, ","},
        {TOKEN_STRING, "'Leia'"},
        {TOKEN_SYMBOL, ")"},
        {TOKEN_SYMBOL, ";"},
        {TOKEN_END, ""},
    };
    struct token received[MAX_TOKENS];

    /* Act */
    read_all_tokens(sql, received);

    /* Assert */
    assert_tokens(__func__, expected, received);
}

static void test_only_spaces_has_no_tokens(void)
{
    /* Arrange */
    const char *sql = "   ";
    const struct expected_token expected[] = {{TOKEN_END, ""}};
    struct token received[MAX_TOKENS];

    /* Act */
    read_all_tokens(sql, received);

    /* Assert */
    assert_tokens(__func__, expected, received);
}

static void test_word_can_have_underscore_and_digits(void)
{
    /* Arrange */
    const char *sql = "user_2";
    const struct expected_token expected[] = {{TOKEN_WORD, "user_2"}, {TOKEN_END, ""}};
    struct token received[MAX_TOKENS];

    /* Act */
    read_all_tokens(sql, received);

    /* Assert */
    assert_tokens(__func__, expected, received);
}

static void test_unclosed_quote_is_an_error(void)
{
    /* Arrange */
    const char *sql = "SELECT 'abc";
    const struct expected_token expected[] = {
        {TOKEN_WORD, "SELECT"},
        {TOKEN_ERROR, "'abc"},
        {TOKEN_END, ""},
    };
    struct token received[MAX_TOKENS];

    /* Act */
    read_all_tokens(sql, received);

    /* Assert */
    assert_tokens(__func__, expected, received);
}

static void test_unknown_character_is_an_error(void)
{
    /* Arrange */
    const char *sql = "@";
    const struct expected_token expected[] = {{TOKEN_ERROR, "@"}, {TOKEN_END, ""}};
    struct token received[MAX_TOKENS];

    /* Act */
    read_all_tokens(sql, received);

    /* Assert */
    assert_tokens(__func__, expected, received);
}

int main(void)
{
    test_insert_statement_is_split_into_tokens();
    test_only_spaces_has_no_tokens();
    test_word_can_have_underscore_and_digits();
    test_unclosed_quote_is_an_error();
    test_unknown_character_is_an_error();

    if (failures > 0)
    {
        printf("%d test(s) failed\n", failures);

        return 1;
    }

    puts("All tests passed");

    return 0;
}
