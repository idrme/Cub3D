/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <imounjed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:24:52 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:53:08 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Affiche le sol
void	show_floor(t_infos *infos)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (x < WINDOW_WIDTH)
	{
		y = 0;
		while (y < WINDOW_HEIGHT / 2)
		{
			put_pixel(x, y, infos->image, infos->ceiling_color);
			y++;
		}
		x++;
	}
}

// Affiche le plafond
void	show_ceiling(t_infos *infos)
{
	int	x;
	int	y;

	x = 0;
	y = 0;
	while (x < WINDOW_WIDTH)
	{
		y = 0;
		while (y < WINDOW_HEIGHT / 2)
		{
			put_pixel(x, y + (WINDOW_HEIGHT / 2), infos->image,
				infos->floor_color);
			y++;
		}
		x++;
	}
}

// Affiche le contenu a chaque frame
int	render(t_infos *infos)
{
	move_player(infos);
	show_floor(infos);
	show_ceiling(infos);
	raycasting(infos);
	if (BONUS)
	{
		show_grid(infos);
		show_player2d(infos);
	}
	mlx_put_image_to_window(infos->mlx_connection, infos->mlx_window,
		infos->image.image_ptr, 0, 0);
	return (0);
}

int	main(int argc, char **argv)
{
	t_infos	infos;

	if (argc != 2)
	{
		write(2, "Invalid args!\n", 14);
		exit(EXIT_FAILURE);
	}
	init_map(&infos, argv[1]);
	init_player(&infos);
	init_minimap(&infos);
	mlx_lib_init(&infos);
	init_texture(&infos, NO);
	init_texture(&infos, SO);
	init_texture(&infos, WE);
	init_texture(&infos, EA);
	handlers_wait(&infos);
	mlx_loop_hook(infos.mlx_connection, render, &infos);
	mlx_loop(infos.mlx_connection);
	return (0);
}
