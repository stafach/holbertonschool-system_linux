#include "strace.h"
#include "syscalls.h"

/**
 * run_child - code executed by the tracee
 * @argv: command and its arguments (NULL terminated)
 * @envp: environment
 *
 * Return: EXIT_FAILURE (only reached if execve fails)
 */
int run_child(char **argv, char **envp)
{
	ptrace(PTRACE_TRACEME, 0, NULL, NULL);
	kill(getpid(), SIGSTOP);
	execve(argv[0], argv, envp);
	perror("execve");
	return (EXIT_FAILURE);
}

/**
 * wait_syscall - resumes the tracee until the next syscall stop
 * @child: pid of the tracee
 *
 * Return: 0 if a syscall stop was reached, 1 if the tracee is gone
 */
int wait_syscall(pid_t child)
{
	int status;

	while (1)
	{
		if (ptrace(PTRACE_SYSCALL, child, NULL, NULL) == -1)
			return (1);
		if (waitpid(child, &status, 0) == -1)
			return (1);
		if (WIFSTOPPED(status) && (WSTOPSIG(status) & 0x80))
			return (0);
		if (WIFEXITED(status) || WIFSIGNALED(status))
			return (1);
	}
}

/**
 * print_syscall - prints the name of a syscall, without a new line
 * @nr: syscall number
 *
 * Description: the table is indexed by syscall number. If the number is
 * not in the table, the number itself is printed. The new line is printed
 * by the caller once the syscall has returned, so that the output of the
 * tracee comes right after the name
 */
void print_syscall(unsigned long nr)
{
	size_t max = sizeof(syscalls_64_g) / sizeof(syscalls_64_g[0]);

	if (nr < max)
		printf("%s", syscalls_64_g[nr].name);
	else
		printf("%lu", nr);
	fflush(stdout);
}

/**
 * trace_child - prints the name of every syscall made by the tracee
 * @child: pid of the tracee
 *
 * Return: EXIT_SUCCESS, or EXIT_FAILURE on error
 */
int trace_child(pid_t child)
{
	int status, gone;
	struct user_regs_struct regs;

	if (waitpid(child, &status, 0) == -1)
		return (EXIT_FAILURE);
	if (ptrace(PTRACE_SETOPTIONS, child, NULL,
		   (long)PTRACE_O_TRACESYSGOOD) == -1)
		return (EXIT_FAILURE);
	while (1)
	{
		if (wait_syscall(child))
			break;
		if (ptrace(PTRACE_GETREGS, child, NULL, &regs) == -1)
			return (EXIT_FAILURE);
		print_syscall((unsigned long)regs.orig_rax);
		gone = wait_syscall(child);
		printf("\n");
		fflush(stdout);
		if (gone)
			break;
	}
	return (EXIT_SUCCESS);
}

/**
 * main - executes and traces a command
 * @argc: argument count
 * @argv: argument vector
 * @envp: environment
 *
 * Return: EXIT_SUCCESS, or EXIT_FAILURE on error
 */
int main(int argc, char **argv, char **envp)
{
	pid_t child;

	if (argc < 2)
	{
		fprintf(stderr, "Usage: %s command [args...]\n", argv[0]);
		return (EXIT_FAILURE);
	}
	child = fork();
	if (child == -1)
	{
		perror("fork");
		return (EXIT_FAILURE);
	}
	if (child == 0)
		return (run_child(argv + 1, envp));
	return (trace_child(child));
}
