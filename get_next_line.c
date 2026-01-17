/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ajeloyan <ajeloyan@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/08 13:45:39 by armenag           #+#    #+#             */
/*   Updated: 2026/01/17 18:54:14 by ajeloyan         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_free(char *buf, char *stash)
{
	if (buf)
		free(buf);
	if (stash)
	{
		free(stash);
		stash = NULL;
	}
	return (NULL);
}

char	*ft_read_to_stash(int fd, char *stash)
{
	char	*buf;
	int		bytes_left;

	buf = malloc(sizeof(char) * (BUFFER_SIZE + 1));
	if (!buf)
		return (ft_free(buf, stash));
	bytes_left = 1;
	while ((ft_strchr(stash, '\n') == NULL) && (bytes_left != 0))
	{
		bytes_left = read(fd, buf, BUFFER_SIZE);
		if (bytes_left == -1)
			return (ft_free(buf, stash));
		buf[bytes_left] = '\0';
		stash = ft_strjoin_gnl(stash, buf);
		if (!stash)
			break ;
	}
	free(buf);
	return (stash);
}

char	*ft_get_line(char *stash)
{
	char	*line;
	size_t	len;

	len = 0;
	if (!stash || stash[0] == '\0')
		return (NULL);
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		line = ft_substr(stash, 0, len + 1);
	else
		line = ft_substr(stash, 0, len);
	return (line);
}

char	*ft_clean_stash(char *stash)
{
	size_t	i;
	size_t	len;
	char	*temp;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (!stash[i])
	{
		free(stash);
		return (NULL);
	}
	len = ft_strlen(stash);
	temp = ft_substr(stash, i + 1, (len - i - 1));
	free(stash);
	return (temp);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (BUFFER_SIZE <= 0 || fd < 0)
		return (NULL);
	stash = ft_read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	if (stash[0] == '\0')
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	line = ft_get_line(stash);
	if (!line)
	{
		free(stash);
		stash = NULL;
		return (NULL);
	}
	stash = ft_clean_stash(stash);
	return (line);
}
