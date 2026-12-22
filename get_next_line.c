/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wdaou <wdaou@student.42beirut.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:08:13 by wdaou             #+#    #+#             */
/*   Updated: 2026/12/22 16:17:32 by wdaou            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
// #include <fcntl.h>
// #include <stdio.h>
// #include <stdlib.h>
// #include <unistd.h>

static size_t	line_len(const char *s)
{
	size_t	len;

	len = 0;
	while (s[len] && s[len] != '\n')
		len++;
	if (s[len] == '\n')
		len++;
	return (len);
}

static int	fill_stash(int fd, char **stash, char *buffer)
{
	ssize_t	bytes;
	char	*joined;

	bytes = 1;
	while (bytes > 0 && !ft_strchr(*stash, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (-1);
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		joined = ft_strjoin(*stash, buffer);
		free(*stash);
		*stash = joined;
		if (!joined)
			return (-1);
	}
	return (1);
}

static char	*extract_line(char **stash)
{
	char	*line;
	char	*rest;
	size_t	len;

	if (!*stash || !**stash)
	{
		free(*stash);
		*stash = NULL;
		return (NULL);
	}
	len = line_len(*stash);
	line = ft_substr(*stash, 0, len);
	rest = ft_substr(*stash, len, ft_strlen(*stash) - len);
	free(*stash);
	*stash = NULL;
	if (!line || !rest)
	{
		free(line);
		line = NULL;
	}
	if (!line || !*rest)
		free(rest);
	else
		*stash = rest;
	return (line);
}

char	*get_next_line(int fd)
{
	static char	*stash = NULL;
	char		*buffer;
	int			status;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	status = fill_stash(fd, &stash, buffer);
	free(buffer);
	if (status < 0)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	return (extract_line(&stash));
}

// int	main(void)
// {
// 	int		fd;
// 	char	*line;
// 	int		line_num;

// 	fd = open("test.txt", O_RDONLY);
// 	if (fd < 0)
// 	{
// 		perror("open");
// 		return (1);
// 	}
// 	line_num = 1;
// 	while ((line = get_next_line(fd)) != NULL)
// 	{
// 		printf("Line %d: %s \n", line_num++, line);
// 		free(line);
// 	}
// 	close(fd);
// 	return (0);
// }