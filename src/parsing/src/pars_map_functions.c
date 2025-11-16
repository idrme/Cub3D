/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_map_functions.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 10:00:14 by tissad            #+#    #+#             */
/*   Updated: 2024/11/14 15:41:30 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

static inline int	is_orientation(char c)
{
	int	i;

	i = 0;
	while (ORIENTATION_P[i])
	{
		if (ft_strchr(ORIENTATION_P, c))
			return (1);
		i++;
	}
	return (0);
}

static inline int	is_not_valid_char(char c)
{
	int	i;

	i = 0;
	if (c == ' ')
	{
		c = '0';
		return (0);
	}
	while (AUTORISED_CHAR[i])
	{
		if (ft_strchr(AUTORISED_CHAR, c))
			return (0);
		i++;
	}
	return (1);
}

int	valid_line(t_infos *info, char *line, int h, int count)
{
	int	y;

	y = 0;
	while (line[y])
	{
		if (is_not_valid_char(line[y]))
		{
			if (is_orientation(line[y]))
			{
				count++;
				if (count > 1)
					return (MULTIPOS);
				info->player.pos_x = h;
				info->player.pos_y = y;
			}
			else
				return (FORBBIDENCHAR);
		}
		y++;
	}
	return (count);
}

t_map	*alloc_map(t_infos *info, char **content, int h, int w)
{
	int		i;
	t_map	*map;

	if (h < 3 || w < 3)
		return (NULL);
	map = &(info->map);
	map->nb_y = w;
	map->nb_x = h;
	map->maps = ft_calloc(sizeof(char *), (h + 1));
	if (!map->maps)
		return (NULL);
	i = 0;
	while (i < h)
	{
		map->maps[i] = ft_calloc(sizeof(char), (w + 1));
		if (!map->maps[i])
			return (clean_all(info, map->maps), NULL);
		ft_strcpy(map->maps[i], content[i]);
		i++;
	}
	return (map);
}
