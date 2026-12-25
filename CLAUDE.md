# AlderaanDB

A relational database written from scratch in C11, using PostgreSQL's syntax.

## Who writes what

- **The user writes `src/` and `include/`.** Do not create or edit files there unless asked. Show the complete code in the reply, say which file it goes in, and explain the ideas that are new.
- **Claude writes `tests/`, the `Makefile` and this file**, directly.
- The user makes the commits.

## Commands

- `make run`: build and start the terminal (`\q` quits)
- `make test`: build and run every `tests/*_test.c` with the address and
  undefined-behaviour sanitizers

New `src/*.c` and `tests/*_test.c` files are picked up automatically.

## Tests

- One function per behaviour, named after it: `test_unclosed_quote_is_an_error`.
- Follow AAA, with a comment marking each part:
  - **Arrange**: prepare the input and the expected result.
  - **Act**: call the code being tested, once.
  - **Assert**: compare the result with what was expected.
- No test library: each `tests/*_test.c` has its own `main`, which returns 1 if any test failed.

## Code style

- Braces on their own line, 4 spaces, blank lines between logical steps.
- Complete words in names: `character`, not `ch`. `repl` (read, evaluate,
  print, loop) is the one existing exception.
- Public functions start with their file's name: `tokenizer_next`.
- Functions used in only one file are `static`.
- Avoid unnecessary comments: prefer clear names, and never repeat what the code says. Comment only what the code cannot show, such as why something is done or a rule the caller must follow. The AAA markers in tests are the exception.
- Avoid line breaks inside a statement or function signature: keep it on one line, even if it is long. Lists of data, such as expected tokens, can use one line per item.
- The build must have no warnings.
