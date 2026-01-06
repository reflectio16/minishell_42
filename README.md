# Minishell

A custom Unix shell implementation built in C as part of the 42 school core curriculum.

## Overview

Minishell is a simplified version of bash that replicates core shell functionalities. The project focuses on understanding how shells work under the hood, including process creation, file descriptors, signal handling, and command parsing.

## Features

- **Command Execution**: Execute binaries using absolute, relative paths, or PATH resolution
- **Built-in Commands**: `echo`, `cd`, `pwd`, `export`, `unset`, `env`, `exit`
- **Pipes**: Chain commands with `|` operator
- **Redirections**:
  - Input redirection `<`
  - Output redirection `>`
  - Append mode `>>`
  - Heredoc `<<`
- **Environment Variables**: Expansion of `$VAR` and `$?` (last exit status)
- **Quoting**: Handle single quotes `'` and double quotes `"` properly
- **Signal Handling**: Proper handling of `Ctrl+C`, `Ctrl+D`, and `Ctrl+\`

## Installation

### Prerequisites

- GCC compiler
- Make
- Readline library

On Ubuntu/Debian:
```bash
sudo apt-get install libreadline-dev
```

On macOS:
```bash
brew install readline
```

### Build

```bash
git clone https://github.com/yourusername/minishell.git
cd minishell
make
```

## Usage

```bash
./minishell
```

### Examples

```bash
minishell> echo "Hello, World!"
Hello, World!

minishell> ls -la | grep minishell | wc -l
3

minishell> cat < input.txt > output.txt

minishell> export MY_VAR="test value"
minishell> echo $MY_VAR
test value

minishell> cat << EOF
> This is a heredoc
> EOF
This is a heredoc
```

## Built-in Commands

| Command | Description |
|---------|-------------|
| `echo` | Display text (supports `-n` flag) |
| `cd` | Change directory |
| `pwd` | Print working directory |
| `export` | Set environment variables |
| `unset` | Remove environment variables |
| `env` | Display environment variables |
| `exit` | Exit the shell |

## Project Structure

```
minishell/
├── src/
│   ├── main.c
│   ├── lexer/           # Tokenization
│   ├── parser/          # Command parsing
│   ├── executor/        # Command execution
│   ├── builtins/        # Built-in commands
│   ├── signals/         # Signal handling
│   └── utils/           # Helper functions
├── include/
│   └── minishell.h
├── libft/               # 42 C library
└── Makefile
```

## Technical Implementation

- **Lexer**: Tokenizes user input handling quotes and special characters
- **Parser**: Builds a command structure from tokens, managing pipes and redirections
- **Executor**: Handles process creation with `fork()` and `execve()`, manages file descriptors for pipes and redirections
- **Signals**: Custom handlers for interactive shell behavior

## Testing

The shell has been tested with various edge cases including:
- Nested quotes
- Multiple pipes
- Complex redirections
- Empty variable expansion
- Signal interruption during heredocs

## Known Limitations

- No wildcard expansion (`*`, `?`)
- No logical operators (`&&`, `||`)
- No command grouping with parentheses
- No job control (`bg`, `fg`, `jobs`)

## Resources

- [Bash Reference Manual](https://www.gnu.org/software/bash/manual/bash.html)
- [42 Minishell Subject](https://projects.intra.42.fr/)

## Author

meelma 42 Student

## License

This project is part of the 42 school curriculum.
