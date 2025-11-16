/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_infos.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 10:59:03 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 18:15:08 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

static inline bool	valid_tex(t_infos *infos)
{
	int	i;
	int	fd;

	i = 0;
	while (i < NB_TEXTURE)
	{
		if (!infos->textures[i].path)
			return (ft_putstr_fd("Error\nEmpty texture!\n", STDERR), false);
		if (!check_extension(infos->textures[i].path, "xpm"))
			return (ft_putstr_fd("Error\nBad extension texture!\n", STDERR),
				false);
		if (access(infos->textures[i].path, R_OK) != 0)
			return (perror("Error\nNot access texture!"), false);
		fd = open(infos->textures[i].path, O_RDONLY);
		if (fd == -1)
			return (perror("Error\nNot access texture!"),
				ft_putstr_fd(infos->textures[i].path, STDERR), false);
		else
			close(fd);
		i++;
	}
	return (true);
}

static inline bool	valid_cf_colors(t_infos *infos)
{
	if ((int)infos->ceiling_color < 0)
		return (ft_putstr_fd("Error\nMissing or Invalid ceiling RGB color\n",
				STDERR), false);
	if ((int)infos->floor_color < 0)
		return (ft_putstr_fd("Error\nMissing or Invalid floor RGB color\n",
				STDERR), false);
	return (true);
}

char	*get_infos(t_infos *infos, char *content)
{
	char	*cp;

	cp = content;
	while (content && *content)
	{
		while (content && *content && (ft_whitespace(*content)))
			content++;
		if (content && *content && *content == 'F')
			content = get_cf_colors(infos, &(content), 'F');
		else if (content && *content && *content == 'C')
			content = get_cf_colors(infos, &(content), 'C');
		else if (content && *content && ft_strncmp(content, "NO", 2) == 0)
			content = get_tex(infos, &content, NO);
		else if (content && *content && ft_strncmp(content, "SO", 2) == 0)
			content = get_tex(infos, &content, SO);
		else if (content && *content && ft_strncmp(content, "WE", 2) == 0)
			content = get_tex(infos, &content, WE);
		else if (content && *content && ft_strncmp(content, "EA", 2) == 0)
			content = get_tex(infos, &content, EA);
		else
			return (content);
	}
	return (content);
}

static inline void	init_tex(t_infos *infos)
{
	int	i;

	i = 0;
	while (i < NB_TEXTURE)
	{
		infos->textures[i].path = NULL;
		i++;
	}
	infos->ceiling_color = -2;
	infos->floor_color = -2;
}

char	*pars_infos(t_infos *infos, char *content)
{
	init_tex(infos);
	content = get_infos(infos, content);
	if (content && (!valid_tex(infos)))
		return (clean_textures(infos), NULL);
	if (content && !valid_cf_colors(infos))
		return (clean_textures(infos), NULL);
	if (!content)
		return (clean_textures(infos), NULL);
	return (content);
}
