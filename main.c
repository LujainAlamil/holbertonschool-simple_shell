#include "shell.h"

/**
 * execute_command - Executes a command
 * @line: The command entered by the user
 *
 * Return: Nothing
 */
void execute_command(char *line)
{
	pid_t pid;
	int status, i = 0;
	char *argv[64];
	char *token;

	token = strtok(line, " \t\n");

	while (token != NULL && i < 63)
	{
		argv[i] = token;
		i++;
		token = strtok(NULL, " \t\n");
	}
	argv[i] = NULL;
	if (i == 0)
		return;

	pid = fork();


	if (pid == -1)
	{
		perror("fork");
		return;
	}

	if (pid == 0)
	{
		execve(argv[0], argv, environ);
		perror("./hsh");
		exit(127);
	}

	waitpid(pid, &status, 0);
}

/**
 * main - Entry point for the simple shell
 *
 * Return: Always 0
 */
int main(void)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;

	while (1)
	{
		if (isatty(STDIN_FILENO))
		{
			printf("#cisfun$ ");
			fflush(stdout);
		}

		nread = getline(&line, &len, stdin);

		if (nread == -1)
		{
			free(line);
			return (0);
		}

		if (line[nread - 1] == '\n')
			line[nread - 1] = '\0';

		if (line[0] == '\0')
			continue;

		execute_command(line);
	}
}
