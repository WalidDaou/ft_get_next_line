/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wdaou <wdaou@student.42beirut.com>         +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 16:08:13 by wdaou             #+#    #+#             */
/*   Updated: 2026/12/22 17:16:54 by wdaou            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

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

char	*append_chunk(char *stash, char *buf, size_t *len, size_t *cap)
{
	size_t	buf_len;
	size_t	new_cap;
	char	*next;

	buf_len = ft_strlen(buf);
	if (*len + buf_len + 1 > *cap)
	{
		new_cap = *cap * 2;
		if (new_cap < 64)
			new_cap = 64;
		while (new_cap < *len + buf_len + 1)
			new_cap *= 2;
		next = malloc(new_cap);
		if (!next)
			return (free(stash), NULL);
		if (stash && *len > 0)
			copy_str(next, stash, *len);
		free(stash);
		stash = next;
		*cap = new_cap;
	}
	copy_str(stash + *len, buf, buf_len);
	*len += buf_len;
	stash[*len] = '\0';
	return (stash);
}

static int	fill_stash(int fd, char **stash, char *buffer)
{
	ssize_t	bytes;
	size_t	len;
	size_t	cap;

	bytes = 0;
	len = 0;
	cap = 0;
	if (*stash)
	{
		len = ft_strlen(*stash);
		cap = len + 1;
	}
	while (!*stash || !ft_strchr(*stash, '\n'))
	{
		bytes = read(fd, buffer, BUFFER_SIZE);
		if (bytes < 0)
			return (-1);
		if (bytes == 0)
			break ;
		buffer[bytes] = '\0';
		*stash = append_chunk(*stash, buffer, &len, &cap);
		if (!*stash)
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
		return (free(*stash), *stash = NULL, NULL);
	len = line_len(*stash);
	line = ft_substr(*stash, 0, len);
	if (!line)
		return (free(*stash), *stash = NULL, NULL);
	rest = ft_substr(*stash, len, ft_strlen(*stash) - len);
	free(*stash);
	if (!rest || !*rest)
	{
		free(rest);
		rest = NULL;
	}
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