#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include "get_next_line.h"

int	main(int argc, char **argv)
{
	int		fd;
	int		index;
	char	*line;

	if (argc != 2)
		return (1);
	fd = open(argv[1], O_RDONLY);
	if (fd < 0)
		return (1);
	index = 1;
	line = get_next_line(fd);
	while (line)
	{
		printf("%d: %s", index++, line);
		free(line);
		line = get_next_line(fd);
	}
	close(fd);
	return (0);
}
