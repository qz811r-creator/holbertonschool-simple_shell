#include "main.h"

int main(void)
{
char *line = NULL;
int i = 0;
size_t n = 0;
ssize_t l = 0;
char **arr = NULL;
char *token;
pid_t pid;

while (1)
{
	write(1, "$ ", 2);
	l = getline(&line, &n, stdin);
	if (l == -1)
		break;
	i = 0;
	token = strtok(line, " \n\t");
	arr = malloc(sizeof(char *) * 20);
	while (token != NULL)
	{
		arr[i] = token;
		token = strtok(NULL, " \n\t");
		i++;
	}
	arr[i] = NULL;
	pid = fork();
	if (pid == 0)
	{
		execve(arr[0], arr, environ);
		exit(0);
	}
	else
		wait(NULL);
	free(arr);
}

free(line);
return(0);
}
