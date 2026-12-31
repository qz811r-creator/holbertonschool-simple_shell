#include "main.h"

/**
 * print_env - print the current environment
 * Return: 0 on success, 1 on failure
 */
int print_env(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		printf("%s\n", environ[i]);
		i++;
	}
	if (fflush(stdout) == EOF)
		return (1);
	return (0);
}

/**
 * main - read and execute commands
 * @argc: number of arguments
 * @argv: arguments of the shell
 * Return: last command status
 */
int main(int argc, char **argv)
{
	char *line = NULL;
	char **arr;
	size_t n = 0;
	int count = 0;
	int status = 0;

	(void)argc;
	while (1)
	{
		if (isatty(STDIN_FILENO))
			write(STDOUT_FILENO, "$ ", 2);
		if (getline(&line, &n, stdin) == -1)
			break;
		count++;
		arr = split_line(line);
		if (arr == NULL)
		{
			perror("malloc");
			status = 1;
			break;
		}
		if (arr[0] != NULL && strcmp(arr[0], "exit") == 0)
		{
			free(arr);
			free(line);
			return (status);
		}
		if (arr[0] != NULL && strcmp(arr[0], "env") == 0)
			status = print_env();
		else if (arr[0] != NULL)
			status = run_command(arr, line, argv[0], count);
		free(arr);
	}
	if (isatty(STDIN_FILENO))
		write(STDOUT_FILENO, "\n", 1);
	free(line);
	return (status);
}

/**
 * split_line - split a line into words
 * @line: command line
 * Return: array of arguments or NULL
 */
char **split_line(char *line)
{
	char **arr;
	char *token;
	int i = 0;

	arr = malloc(sizeof(char *) * (strlen(line) + 1));
	if (arr == NULL)
		return (NULL);
	token = strtok(line, " \n\t");
	while (token != NULL)
	{
		arr[i] = token;
		token = strtok(NULL, " \n\t");
		i++;
	}
	arr[i] = NULL;
	return (arr);
}
