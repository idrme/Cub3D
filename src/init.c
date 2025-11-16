/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:24:32 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:24:35 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./parsing/inc/pars.h"

void	init_map(t_infos *infos, char *file_name)
{
	char	*cxt;

	cxt = read_file(file_name);
	if (!cxt)
		return (ft_putstr_fd("Error\nEmpty file\n", 2), exit(EXIT_FAILURE));
	pars_map(infos, cxt);
}

// Met en place les valeurs de la minimap (taille max)
void	init_minimap(t_infos *infos)
{
	if (WINDOW_HEIGHT < WINDOW_WIDTH)
		infos->map.minimap_max_height = WINDOW_WIDTH / MINIMAP_SIZE;
	else
		infos->map.minimap_max_height = WINDOW_HEIGHT / MINIMAP_SIZE;
	infos->map.minimap_size_block = infos->map.minimap_max_height
		/ infos->map.nb_x;
	if (infos->map.nb_x > infos->map.nb_y)
	{
		infos->map.minimap_size_block = infos->map.minimap_max_height
			/ infos->map.nb_x;
	}
	else
	{
		infos->map.minimap_size_block = infos->map.minimap_max_height
			/ infos->map.nb_y;
	}
}

// Met le joueur dans la bonne direction (dirx)
void	init_player_nswe(t_infos *infos, char letter)
{
	if (letter == 'N')
		infos->player.dir_x = -1;
	if (letter == 'S')
		infos->player.dir_x = 1;
	if (letter == 'W')
		infos->player.dir_y = -1;
	if (letter == 'E')
		infos->player.dir_y = 1;
	if (letter == 'N')
		infos->player.plan_y = 0.66;
	if (letter == 'S')
		infos->player.plan_y = -0.66;
	if (letter == 'W')
		infos->player.plan_x = -0.66;
	if (letter == 'E')
		infos->player.plan_x = 0.66;
}

// Met tout a zero puis assigne les cases (map et pos)
void	init_player(t_infos *infos)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	init_player_all(infos);
	while (x < infos->map.nb_x)
	{
		y = 0;
		while (y < infos->map.nb_y)
		{
			if (infos->map.maps[x][y] == 'N' || infos->map.maps[x][y] == 'S'
				|| infos->map.maps[x][y] == 'W' || infos->map.maps[x][y] == 'E')
			{
				(&(infos->player))->map_x = x;
				(&(infos->player))->map_y = y;
				(&(infos->player))->pos_x = x + 0.5;
				(&(infos->player))->pos_y = y + 0.5;
				init_player_nswe(infos, infos->map.maps[x][y]);
				break ;
			}
			y++;
		}
		x++;
	}
}
