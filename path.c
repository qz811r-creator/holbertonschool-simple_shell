#include "main.h"

char *get_path(void)
{
	int i = 0;

	if (!environ)
		return (NULL);
	while (environ[i])
	{
		if (strncmp(environ[i], "PATH=", 5) == 0)
			return (environ[i] + 5);
		i++;
	}
	return (NULL);
}

char *make_path(char *dir, size_t len, char *cmd)
{
	char *full;

	full = malloc(len + strlen(cmd) + 2);
	if (!full)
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

char *find_path(char *cmd, int *denied)
{
	char *dir, *end, *full;
	size_t len;

	if (strchr(cmd, '/'))
	{
		if (check_file(cmd, denied))
			return (strdup(cmd));
		return (NULL);
	}
	dir = get_path();
	if (!dir || *dir == '\0')
		return (NULL);
	while (1)
	{
		end = strchr(dir, ':');
		if (!end)
			len = strlen(dir);
		else
			len = end - dir;
		full = make_path(dir, len, cmd);
		if (!full)
			return (NULL);
		if (check_file(full, denied))
			return (full);
		free(full);
		if (!end)
			break;
		dir = end + 1;
	}
	return (NULL);
}
