/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 07:59:10 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 18:27:44 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

#define CUB "cub"

bool	check_extension(const char *file_name, const char *ext)
{
	const char	*point;

	point = ft_strrchr(file_name, '.');
	if (!point || point == file_name)
		return (false);
	return (ft_strcmp(point + 1, ext) == 0);
}

static inline char	*get_content(int fd)
{
	char	*line;
	char	*content;
	char	*tmp;

	content = NULL;
	tmp = ft_strdup("");
	line = get_next_line(fd);
	if (!line)
		free(tmp);
	while (line)
	{
		content = ft_strjoin(tmp, line);
		if (!content)
			return (free(tmp), free(line), exit(-1), NULL);
		(free(tmp), free(line));
		tmp = content;
		line = get_next_line(fd);
	}
	return (content);
}

char	*read_file(const char *file_name)
{
	int		fd;
	char	*content;

	content = NULL;
	if (!check_extension(file_name, CUB))
		return (ft_putstr_fd("Error\nWrong extension\n", STDERR),
			ft_putstr_fd(file_name, STDERR), ft_putstr_fd("\n", STDERR),
			exit(EXIT_FAILURE), NULL);
	fd = open(file_name, O_RDONLY);
	if (fd == -1)
		return (perror("Error\nOPEN"), exit(EXIT_FAILURE), NULL);
	content = get_content(fd);
	if (close(fd) == -1)
		return (perror("Error\nCLOSE"), free(content), exit(EXIT_FAILURE),
			NULL);
	return (content);
}
