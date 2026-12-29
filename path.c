#include "main.h"

/**
 * get_path - get the PATH from the environment
 * Return: PATH value
 */
char *get_path(void)
{
	int i = 0;

	while (environ[i] != NULL)
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
		i++;
	}
	return ("/usr/local/sbin:/usr/local/bin:/usr/sbin:/usr/bin:/sbin:/bin");
}

/**
 * make_path - join a directory and a command
 * @dir: directory
 * @len: directory length
 * @cmd: command name
 * Return: full path or NULL
 */
char *make_path(char *dir, size_t len, char *cmd)
{
	char *full;

	full = malloc(len + strlen(cmd) + 2);
	if (full == NULL)
		return (NULL);
	if (len == 0)
		strcpy(full, cmd);
	else
	{
		memcpy(full, dir, len);
		full[len] = '/';
		strcpy(full + len + 1, cmd);
	}
	return (full);
}

/**
 * check_file - check if a file can be executed
 * @path: file path
 * @denied: permission error flag
 * Return: 1 if executable, 0 otherwise
 */
int check_file(char *path, int *denied)
{
	struct stat st;

	if (stat(path, &st) == -1)
	{
		if (errno == EACCES)
			*denied = 1;
		return (0);
	}
	if (!S_ISREG(st.st_mode) || access(path, X_OK) == -1)
	{
		*denied = 1;
		return (0);
	}
	return (1);
}

/**
 * find_path - search PATH for a command
 * @cmd: command name
 * @denied: permission error flag
 * Return: executable path or NULL
 */
char *find_path(char *cmd, int *denied)
{
	char *dir, *end, *full;
	size_t len;

	if (strchr(cmd, '/') != NULL)
	{
		if (check_file(cmd, denied))
			return (strdup(cmd));
		return (NULL);
	}
	dir = get_path();
	while (1)
	{
		end = strchr(dir, ':');
		if (end == NULL)
			len = strlen(dir);
		else
			len = end - dir;
		full = make_path(dir, len, cmd);
		if (full == NULL)
			return (NULL);
		if (check_file(full, denied))
			return (full);
		free(full);
		if (end == NULL)
			break;
		dir = end + 1;
	}
	return (NULL);
}
