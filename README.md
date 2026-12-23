# Simple Shell

A small command-line shell written in C++.

It reads a command from the user, starts a new process, and runs the command.

## Build

Use `g++` to build the shell:

```sh
g++ -std=c++17 -o shell_v1 shell_v1.cpp
```

## Run

Start the shell:

```sh
./shell_v1
```

The prompt looks like this:

```text
@
```

Enter a command after `@`, for example:

```text
@ls
@pwd
@echo hello
```

## Built-in Commands

### `cd`

Change the current folder:

```text
@cd /home/user
```

Run `cd` without a folder to go to your home folder:

```text
@cd
```

## How It Works

1. It reads one line from the terminal.
2. It splits the line into words.
3. It uses `fork()` to create a child process.
4. It uses `execvp()` to run the command in the child process.
5. It uses `wait()` so the parent process waits for the command to finish.

## Limitations

This is a basic shell. It does not support:

- Pipes
- Input and output redirection
- Environment variable expansion
- Command history
- Quoted text with spaces
