/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:25:36 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:25:38 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Affiche un bloc sur la minimap, a partir des coordonnées x et y
void	show_one_block(t_infos *infos, int x, int y, int color)
{
	int	i;
	int	z;
	int	size;

	size = infos->map.minimap_size_block;
	x = x * infos->map.minimap_size_block;
	y = y * infos->map.minimap_size_block;
	i = 0;
	z = 0;
	while (i < size)
	{
		z = 0;
		while (z < size)
		{
			put_pixel(y + i, x + z, infos->image, color);
			z++;
		}
		i++;
	}
}

// Affiche toute la grille (murs et vide) : minimap
void	show_grid(t_infos *infos)
{
	int	nb_x;
	int	x;
	int	y;

	nb_x = infos->map.nb_x;
	x = 0;
	y = 0;
	while (x < infos->map.nb_x)
	{
		y = 0;
		while (y < infos->map.nb_y)
		{
			if (is_wall(infos, x, y))
				show_one_block(infos, x, y, 0x474747);
			else
				show_one_block(infos, x, y, WHITE);
			y += 1;
		}
		x += 1;
	}
}

int	get_pixel_start(t_infos *infos, int x_or_y)
{
	double	pos_x;
	double	pos_y;
	int		pixel_start_x;
	int		pixel_start_y;

	pos_x = infos->player.pos_y;
	pos_y = infos->player.pos_x;
	pixel_start_x = ((pos_x) * infos->map.minimap_size_block
			- (infos->map.minimap_size_block * PLAYER_POINT_SIZE_MINIMAP));
	pixel_start_y = ((pos_y) * infos->map.minimap_size_block
			- (infos->map.minimap_size_block * PLAYER_POINT_SIZE_MINIMAP));
	if (x_or_y == 0)
		return (pixel_start_x);
	else
		return (pixel_start_y);
}

int	get_pixel_end(t_infos *infos, int x_or_y)
{
	double	pos_x;
	double	pos_y;
	int		pixel_end_x;
	int		pixel_end_y;

	pos_x = infos->player.pos_y;
	pos_y = infos->player.pos_x;
	pixel_end_x = ((pos_x) * infos->map.minimap_size_block
			+ (infos->map.minimap_size_block * PLAYER_POINT_SIZE_MINIMAP));
	pixel_end_y = ((pos_y) * infos->map.minimap_size_block
			+ (infos->map.minimap_size_block * PLAYER_POINT_SIZE_MINIMAP));
	if (x_or_y == 0)
		return (pixel_end_x);
	else
		return (pixel_end_y);
}

// Affiche le point 2D qui représente le joueur sur la minimap
void	show_player2d(t_infos *infos)
{
	int	i;
	int	z;

	i = get_pixel_start(infos, 0);
	z = get_pixel_start(infos, 1);
	while (i < get_pixel_end(infos, 0))
	{
		while (z < get_pixel_end(infos, 1))
		{
			put_pixel(i, z, infos->image, RED);
			z++;
		}
		z = get_pixel_start(infos, 1);
		i++;
	}
}
