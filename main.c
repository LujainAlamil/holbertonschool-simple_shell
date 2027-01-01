#include "shell.h"

/**
 * print_env - Prints the current environment variables
 */
void print_env(void)
{
	int i = 0;

	while (environ && environ[i] != NULL)
	{
		printf("%s\n", environ[i]);
		i++;
	}
}

/**
 * parse_command - Splits a command into arguments
 * @line: The command entered by the user
 * @argv: Array to store command arguments
 *
 * Return: Number of arguments
 */
int parse_command(char *line, char **argv)
{
	int i = 0;
	char *token;

	token = strtok(line, " \t\n");
	while (token != NULL && i < 63)
	{
		argv[i++] = token;
		token = strtok(NULL, " \t\n");
	}
	argv[i] = NULL;
	return (i);
}

/**
 * execute_command - Executes a command
 * @line: The command entered by the user
 * @program_name: The shell program name
 *
 * Return: Exit status of the command
 */
int execute_command(char *line, char *program_name)
{
	pid_t pid;
	int status, i;
	char *argv[64], *command_path;

	i = parse_command(line, argv);
	if (i == 0)
		return (0);

	command_path = find_command(argv[0]);
	if (command_path == NULL)
	{
		fprintf(stderr, "%s: 1: %s: not found\n",
			program_name, argv[0]);
		return (127);
	}

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		free(command_path);
		return (1);
	}
	if (pid == 0)
	{
		execve(command_path, argv, environ);
		perror(program_name);
		free(command_path);
		exit(127);
	}
	waitpid(pid, &status, 0);
	free(command_path);

	if (WIFEXITED(status))
		return (WEXITSTATUS(status));

	return (128);
}

/**
 * main - Entry point for the simple shell
 * @argc: Number of arguments
 * @argv: Array of arguments
 *
 * Return: Exit status of the last executed command
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	size_t len = 0;
	ssize_t nread;
	int exit_status = 0;

	(void)argc;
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
			return (exit_status);
		}
		if (line[nread - 1] == '\n')
			line[nread - 1] = '\0';
		if (line[0] == '\0')
			continue;
		if (strcmp(line, "exit") == 0)
		{
			free(line);
			return (exit_status);
		}
		if (strcmp(line, "env") == 0)
		{
			print_env();
			exit_status = 0;
			continue;
		}
		exit_status = execute_command(line, argv[0]);
	}
}
