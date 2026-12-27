#ifndef SHELL_H
#define SHELL_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <string.h>

extern char **environ;

char *find_command(char *command);
char *search_path(char *command, char *path);
int parse_command(char *line, char **argv);
void execute_command(char *line, char *program_name);

#endif
