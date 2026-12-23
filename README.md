# Shell

A small Unix-style command-line shell written in C++17. It reads commands
from standard input, runs external programs and built-in commands, and supports
pipelines and output redirection.

## Requirements

- A C++17 compiler (for example, `g++`)
- Linux or another POSIX-compatible system
- `make` (optional; you can compile directly with `g++`)

## Build

Build the executable with:

```sh
make
```

This produces a `shell` executable.

To compile directly:

```sh
g++ -std=c++17 -o shell main.cpp tokenise.cpp parse.cpp pipeline.cpp builtin.cpp
```

## Run

Start the shell:

```sh
./shell
```

The prompt is `@`. Enter commands and press Enter. Press `Ctrl+D` to close
the shell.

```text
@
```

## Supported features

### External commands

Programs are resolved through `PATH` using `execvp`:

```text
@echo hello
hello
@ls -l
```

### Built-in commands

Built-in commands are handled by the shell process instead of starting another
process:

- `cd [directory]` changes the current working directory. With no argument,
  it uses the `HOME` environment variable and falls back to `/` if `HOME` is
  unset.
- `exit` closes the shell.

```text
@cd /tmp
@cd
@exit
```

Built-ins currently run only as a standalone command without output
redirection or as part of a pipeline.

### Pipelines

Separate commands with `|`:

```text
@ls -l | grep shell
@cat main.cpp | grep "include" | wc -l
```

### Output redirection

Use `>` followed by a file name to redirect a command's standard output. The
file is created when necessary and truncated when it already exists:

```text
@echo hello > greeting.txt
@ls -l > listing.txt
```

### Quoted arguments

Double quotes group text into a single argument:

```text
@echo "hello world"
hello world
```

An empty quoted string also produces an empty argument:

```text
@printf "<%s>" ""
<>@
```

## Input limitations

This project is intentionally small and does not implement every shell feature.
Notable limitations include:

- No shell variables or environment-variable expansion
- No command substitution
- No globbing
- No input redirection (`<`)
- No append redirection (`>>`)
- No command chaining with `&&`, `||`, or `;`
- No built-in commands other than `cd` and `exit`
- Built-in commands do not run in pipelines or with output redirection
- Only double quotes are recognized; single quotes are treated as ordinary text
- Backslash escape sequences are not supported

An empty pipeline stage is reported as a parse error.

## Project structure

| File | Purpose |
| --- | --- |
| `main.cpp` | Reads input lines and runs parsed pipelines |
| `tokenise.cpp` / `tokenise.h` | Splits input into tokens and handles double quotes |
| `parse.cpp` / `parse.h` | Builds commands, pipelines, and output redirections |
| `pipeline.cpp` / `pipeline.h` | Creates processes and Unix pipes |
| `builtin.cpp` / `builtin.h` | Contains the shell built-in interface |
| `types.h` | Defines `Command` and `Pipeline` data structures |
| `Makefile` | Defines the C++ build command |