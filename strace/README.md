# 0x0B. Strace

A small reimplementation of `strace`, built on top of `ptrace`.

## Requirements

- Ubuntu 20.04 LTS, `gcc 9.4.0` with `-Wall -Werror -Wextra -pedantic`
- Betty coding style, no global variables, at most 5 functions per file

## Files

| File | Description |
|---|---|
| `strace.h` | Include-guarded header (includes and prototypes) |
| `strace_0.c` | Step 0: executes a command and prints each syscall number |
| `strace_1.c` | Step 1: executes a command and prints each syscall name |
| `syscalls.h` | Syscalls table provided by the project (names, numbers, prototypes) |
| `Makefile` | Provides the `strace_0` and `strace_1` rules |

## Step 0 - Syscall number

```
make strace_0
./strace_0 command [args...]
```

`command` must be a full path (e.g. `/bin/ls`). The program forks; the child
calls `ptrace(PTRACE_TRACEME)`, stops itself with `kill(getpid(), SIGSTOP)`, then runs
`execve`. The parent resumes the child with `PTRACE_SYSCALL` (twice per
syscall: entry and return), reads the registers with `PTRACE_GETREGS` and
prints `orig_rax` (the syscall number) once per syscall, at entry.

## Example

```
$ ./strace_0 /bin/ls
59
12
21
...
231
```

## Step 1 - Syscall name

```
make strace_1
./strace_1 command [args...]
```

Same tracing loop as step 0, but each syscall is printed by **name**
(`execve`, `brk`, `write`, ...) instead of by number. The name comes from
`syscalls.h` (provided by the project): `syscalls_64_g` is indexed by syscall
number. If a number is not in the table, the number itself is printed.

```
$ ./strace_1 /bin/pwd
execve
brk
access
...
write
close
close
exit_group
```
