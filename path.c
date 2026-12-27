#include "shell.h"

/**
 * search_path - Searches for a command in PATH directories
 * @command: The command to search for
 * @path: The PATH value
 *
 * Return: Full command path, or NULL
 */
char *search_path(char *command, char *path)
{
	char *dir, *full_path;
	size_t len;

	dir = strtok(path, ":");
	while (dir != NULL)
	{
		len = strlen(dir) + strlen(command) + 2;
		full_path = malloc(len);
		if (full_path == NULL)
			return (NULL);

		strcpy(full_path, dir);
		strcat(full_path, "/");
		strcat(full_path, command);

		if (access(full_path, X_OK) == 0)
			return (full_path);

		free(full_path);
		dir = strtok(NULL, ":");
	}
	return (NULL);
}

/**
 * find_command - Finds a command in PATH
 * @command: The command to search for
 *
 * Return: Full command path, or NULL
 */
char *find_command(char *command)
{
	char **env;
	char *path, *result;

	if (strchr(command, '/') != NULL)
	{
		if (access(command, X_OK) != 0)
			return (NULL);
		result = malloc(strlen(command) + 1);
		if (result == NULL)
			return (NULL);
		strcpy(result, command);
		return (result);
	}

	env = environ;
	while (*env != NULL && strncmp(*env, "PATH=", 5) != 0)
		env++;

	if (*env == NULL)
		return (NULL);

	path = malloc(strlen(*env + 5) + 1);
	if (path == NULL)
		return (NULL);
	strcpy(path, *env + 5);

	result = search_path(command, path);
	free(path);
	return (result);
}
