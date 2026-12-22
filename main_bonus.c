#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line_bonus.h"

int	main(int argc, char **argv)
{
	int		*fds;
	char	*line;
	int		open_files;
	int		i;

	if (argc < 2)
		return (1);
	fds = malloc(sizeof(int) * (argc - 1));
	if (!fds)
		return (1);
	i = 0;
	while (i < argc - 1)
	{
		fds[i] = open(argv[i + 1], O_RDONLY);
		if (fds[i] < 0)
		{
			free(fds);
			return (1);
		}
		i++;
	}
	open_files = argc - 1;
	while (open_files > 0)
	{
		i = 0;
		while (i < argc - 1)
		{
			if (fds[i] >= 0)
			{
				line = get_next_line(fds[i]);
				if (line)
					printf("%s: %s", argv[i + 1], line);
				else
				{
					close(fds[i]);
					fds[i] = -1;
					open_files--;
				}
				free(line);
			}
			i++;
		}
	}
	free(fds);
	return (0);
}
