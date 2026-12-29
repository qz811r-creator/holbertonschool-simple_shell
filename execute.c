#include "main.h"

/**
 * run_child - execute a command in the child process
 * @path: executable path
 * @arr: command arguments
 * @line: input line
 * @name: shell name
 * @count: line number
 */
void run_child(char *path, char **arr, char *line, char *name, int count)
{
	int status = 126;

	execve(path, arr, environ);
	if (errno == ENOENT)
	{
		fprintf(stderr, "%s: %d: %s: not found\n",
			name, count, arr[0]);
		status = 127;
	}
	else
		fprintf(stderr, "%s: %d: %s: %s\n",
			name, count, arr[0], strerror(errno));
	free(path);
	free(arr);
	free(line);
	_exit(status);
}

/**
 * run_command - find and execute a command
 * @arr: command arguments
 * @line: input line
 * @name: shell name
 * @count: line number
 * Return: exit status
 */
int run_command(char **arr, char *line, char *name, int count)
{
	char *path;
	pid_t pid;
	int status;
	int denied = 0;

	path = find_path(arr[0], &denied);
	if (path == NULL)
	{
		if (denied)
			fprintf(stderr, "%s: %d: %s: Permission denied\n",
				name, count, arr[0]);
		else
			fprintf(stderr, "%s: %d: %s: not found\n",
				name, count, arr[0]);
		if (denied && strchr(arr[0], '/') != NULL)
			return (126);
		return (127);
	}
	pid = fork();
	if (pid == 0)
		run_child(path, arr, line, name, count);
	free(path);
	if (pid == -1 || waitpid(pid, &status, 0) == -1)
	{
		perror(name);
		return (1);
	}
	if (WIFEXITED(status))
		return (WEXITSTATUS(status));
	return (128 + WTERMSIG(status));
}
