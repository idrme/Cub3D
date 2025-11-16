/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_closed_map.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 14:42:27 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 14:06:21 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

static inline bool	is_valid_cell(int x, int y, t_map *map)
{
	return (x >= 0 && x < map->nb_x && y >= 0 && y < map->nb_y
		&& map->maps[x][y] != '1');
}

static inline void	dfs(int x, int y, t_map *map)
{
	static const int	directions[4][2] = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
	int					nx;
	int					ny;
	int					i;

	if (is_valid_cell(x, y, map))
		map->maps[x][y] = '1';
	else
		return ;
	i = 0;
	while (i < 4)
	{
		nx = x + directions[i][0];
		ny = y + directions[i][1];
		if (is_valid_cell(nx, ny, map))
			dfs(nx, ny, map);
		i++;
	}
	return ;
}

static inline bool	is_close(t_map *map)
{
	int	i;

	i = 0;
	while (i < map->nb_x)
	{
		if (ft_strchr(map->maps[i], '0'))
			return (true);
		i++;
	}
	return (false);
}

static inline bool	check_error(t_infos *info)
{
	t_map	*map;
	int		i;

	map = &(info->map);
	if (!is_close(map))
	{
		ft_putstr_fd("Error\nInvalid map: Open maze!\n", STDERR);
		return (false);
	}
	i = 0;
	while (ORIENTATION_P[i])
	{
		if (map->maps[(int)info->player.pos_x][(int)info->player.pos_y] == \
		ORIENTATION_P[i])
			return (true);
		i++;
	}
	ft_putstr_fd("Error\nInvalid map: Player is outside the maze!\n", STDERR);
	return (false);
}

bool	is_valid(t_infos *info)
{
	t_map	*map;
	int		i;

	i = 0;
	map = &(info->map);
	while (i < map->nb_y)
	{
		dfs(0, i, map);
		dfs(map->nb_x - 1, i, map);
		i++;
	}
	i = 0;
	while (i < map->nb_x)
	{
		dfs(i, 0, map);
		dfs(i, map->nb_y - 1, map);
		i++;
	}
	return (check_error(info));
}
