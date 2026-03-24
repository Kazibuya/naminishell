# 🐚 Naminishell

> A POSIX-compliant shell implemented in C, built as part of the 42 school curriculum.

**Authors:** `namichel` · `lviravon`

---

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Architecture](#architecture)
- [File Structure](#file-structure)
- [Installation](#installation)
- [Usage](#usage)
- [Builtins](#builtins)
- [Parsing Pipeline](#parsing-pipeline)
- [Execution Pipeline](#execution-pipeline)
- [Signal Handling](#signal-handling)
- [Memory Management](#memory-management)

---

## Overview

Naminishell is a minimal shell written in C that replicates core Bash behavior. It reads user input via `readline`, parses it into a command list, and executes it — handling pipes, redirections, environment variables, heredocs, quotes, and all standard builtins.

---

## Features

- Interactive prompt with command history (`readline`)
- Full quote handling: single quotes `'...'` and double quotes `"..."`
- Environment variable expansion (`$VAR`, `$?`)
- Pipe chaining (`cmd1 | cmd2 | cmd3`)
- Input/output redirections: `<`, `>`, `>>`
- Heredoc support (`<<`)
- All standard builtins
- Signal handling (`Ctrl+C`, `Ctrl+\`, `Ctrl+D`)
- Proper exit status propagation (`$?`)
- Environment duplication and mutation

---

## Architecture

```
minishell
├── main.c                  # Entry point, main loop
├── minishell.h             # All types and prototypes
│
├── parsing/
│   ├── parsing.c           # Top-level parsing orchestrator
│   ├── parsing_utils.c     # parsing_line() pre-processing
│   ├── parse_env.c         # Variable expansion (expand())
│   ├── parse_env_utils.c   # env_name(), len(), ft_strndup()
│   ├── parse_exitval.c     # $? substitution
│   ├── parse_quote.c       # Quote stripping (verif_quote())
│   ├── parse_quote_utils.c # count_supr_quote(), simple_quotes()
│   ├── parse_space.c       # Spacing around redirections
│   ├── parse_space_utils.c # count(), putstr(), loop()
│   ├── parse_cut_space.c   # Pipe spacing (cut_space())
│   ├── parse_cut_space_utils.c  # ok_or_not(), quote context checks
│   ├── token_split.c       # Tokenizer (token_split())
│   ├── args_cmd.c          # Argument building (cmd_dup(), concatanate())
│   ├── handle_cmd.c        # Per-token dispatch (args/pipes/redirections)
│   ├── file.c              # Redirection setup (infile/outfile/heredoc/append)
│   ├── heredoc.c           # Heredoc input loop
│   ├── heredoc_utils.c     # heredoc_cmp(), print(), sig_inheredoc()
│   ├── set_cmd.c           # Command list builder (set_cmd())
│   ├── set_cmd_utils.c     # is_redirections(), pipe_count(), new_split_()
│   └── path.c              # PATH resolution (path(), my_getenv())
│
├── exec/
│   ├── exec.c              # exec_cmd() main loop
│   ├── exec_builtin_or_not.c  # is_builtin(), exec_builtin(), exec_in_fork()
│   ├── exec_failure.c      # failure(), err_msg()
│   ├── exec_process.c      # process_child(), process_in_fork(), process_out_of_fork()
│   ├── exec_process_utils.c   # process_pipe()
│   └── exec_setup.c        # setup_exec(), close_exec(), apply_redirections(), wait_all()
│
├── builtins/
│   ├── cd.c / cd_utils.c
│   ├── echo.c
│   ├── env.c
│   ├── exit.c
│   ├── export.c / export_eq_plus.c / export_the_void.c / export_utils.c
│   ├── pwd.c
│   └── unset.c
│
└── global/
    ├── duplicate_env.c     # dup_env()
    ├── free_utils.c        # free_string(), free_tab(), free_cmds(), free_inputs()
    └── signal.c            # sig_int(), sig_int_fork(), sig_quit()
```

---

## File Structure

```
.
├── Makefile
├── minishell.h
├── main.c
├── libft/
├── parsing/
├── exec/
├── builtins/
└── global/
```

---

## Installation

**Requirements:** `gcc`, `make`, `readline` library

```bash
git clone <repo_url> minishell
cd minishell
make
```

To clean:

```bash
make clean    # Remove object files
make fclean   # Remove object files + binary
make re       # Full rebuild
```

---

## Usage

```bash
./minishell
```

You will be greeted with the prompt:

```
Naminishell$>
```

Type any command as you would in Bash:

```bash
Naminishell$> echo "Hello, World!"
Naminishell$> ls -la | grep .c
Naminishell$> cat < input.txt > output.txt
Naminishell$> VAR=hello && echo $VAR
Naminishell$> cat << EOF
```

---

## Builtins

The following builtins are implemented natively (without forking):

| Command | Description |
|---|---|
| `echo [-n]` | Print arguments to stdout; `-n` suppresses newline |
| `cd [path]` | Change directory; updates `PWD` and `OLDPWD` in env |
| `pwd` | Print current working directory |
| `export [VAR=val]` | Set or display environment variables; supports `+=` appending |
| `unset VAR` | Remove a variable from the environment |
| `env` | Display all exported environment variables |
| `exit [n]` | Exit the shell with optional numeric exit code |

---

## Parsing Pipeline

User input goes through a multi-stage pipeline before execution:

```
readline input
     │
     ▼
cut_space()          ← space pipes: "a|b" → "a | b"
     │
     ▼
exitval()            ← replace $? with current exit code
     │
     ▼
space()              ← space redirections: "a>b" → "a > b"
     │
     ▼
token_split()        ← split on whitespace, respect quotes
     │
     ▼
tab_syntax()         ← validate syntax (no leading |, no empty redirections)
     │
     ▼
skip_voidarg()       ← remove empty tokens
     │
     ▼
set_cmd()            ← build linked list of t_cmd structs
     │
     ▼
exec_cmd()           ← execute
```

Each `t_cmd` node holds:
- `cmd` — resolved binary path
- `arg` — argument array
- `in` / `out` — file descriptors and flags for redirections
- `next` — pointer to next command in pipe chain

---

## Execution Pipeline

For each command in the linked list:

1. **`process_pipe()`** — create a pipe if a next command exists
2. **`process_redirections()`** — open infile/outfile
3. **`fork_needed()`** — builtins at the end of the chain run without forking
4. **`process_in_fork()`** — fork, set up stdin/stdout with `dup2`, call `execve`
5. **`process_out_of_fork()`** — run builtins directly in the parent process
6. **`wait_all()`** — wait for all child PIDs and collect exit status

---

## Signal Handling

| Signal | Context | Behavior |
|---|---|---|
| `SIGINT` (Ctrl+C) | Prompt | New line, redisplay prompt, `g_exit = 130` |
| `SIGINT` (Ctrl+C) | In fork | Print `^C`, `g_exit = 130` |
| `SIGINT` (Ctrl+C) | Heredoc | Close stdin, print `>>>^C`, break loop |
| `SIGQUIT` (Ctrl+\\) | Prompt | Ignored |
| `SIGQUIT` (Ctrl+\\) | In fork | Print `Quit`, `g_exit = 131` |
| `EOF` (Ctrl+D) | Prompt | Print `exit`, terminate shell |

---

## Memory Management

All heap allocations are tracked and freed:

- `free_string()` — free a single `char *` and NULL it
- `free_tab()` — free a `char **` array and all its strings
- `free_cmds()` — recursively free the `t_cmd` linked list
- `free_inputs()` — free the `t_inputs` struct contents

The environment array is duplicated at startup with `dup_env()` and owned by the shell for the lifetime of the process.

---

## Global Variable

```c
int g_exit;  // Holds the exit status of the last command
```

This is the only global variable, used to propagate `$?` and signal codes across the process.

---

## Notes

- The shell uses `termios` to suppress `^C` / `^\` echo on the terminal.
- Heredoc content is stored in a temporary file under `/tmp/.minishell_<random>`.
- `export` without arguments displays all variables sorted alphabetically, prefixed with `declare -x`.
- `export VAR+=value` appends to an existing variable.
