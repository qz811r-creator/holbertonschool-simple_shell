#ifndef MAIN_H
#define MAIN_H

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <sys/wait.h>

extern char **environ;

char **split_line(char *line);
char *find_path(char *cmd, int *denied);
int run_command(char **arr, char *line, char *name, int count);

#endif
