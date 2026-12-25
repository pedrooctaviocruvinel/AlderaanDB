# AlderaanDB

## Running

You need a C compiler (GCC or Clang) and `make`. On Ubuntu/Debian:

```sh
sudo apt install build-essential
```

Then, from the project root:

```sh
make run
```

Other commands:

- `make`: build only, the program goes to `build/alderaandb`
- `make test`: build and run the automatic tests
- `make clean`: delete the `build/` folder
