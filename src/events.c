/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:24:19 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:24:20 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	close_all_handler(t_infos *infos)
{
	clean_all(infos, infos->map.maps);
	mlx_destroy_image(infos->mlx_connection, infos->textures[0].image_ptr);
	mlx_destroy_image(infos->mlx_connection, infos->textures[1].image_ptr);
	mlx_destroy_image(infos->mlx_connection, infos->textures[2].image_ptr);
	mlx_destroy_image(infos->mlx_connection, infos->textures[3].image_ptr);
	mlx_destroy_image(infos->mlx_connection, infos->image.image_ptr);
	mlx_destroy_window(infos->mlx_connection, infos->mlx_window);
	mlx_destroy_display(infos->mlx_connection);
	free(infos->mlx_connection);
	exit(0);
}

int	key_press_handler(int key, t_infos *infos)
{
	if (key == XK_Escape)
		close_all_handler(infos);
	if (key == XK_Right)
		infos->player.rotate = -1;
	if (key == XK_Left)
		infos->player.rotate = 1;
	if (key == XK_w)
		infos->player.move_y = 1;
	if (key == XK_s)
		infos->player.move_y = -1;
	if (key == XK_a)
		infos->player.move_x = 1;
	if (key == XK_d)
		infos->player.move_x = -1;
	return (0);
}

int	key_release_handler(int key, t_infos *infos)
{
	if (key == XK_Right && infos->player.rotate == -1)
		infos->player.rotate = 0;
	if (key == XK_Left && infos->player.rotate == 1)
		infos->player.rotate = 0;
	if (key == XK_w && (infos->player.move_y == 1
			|| infos->player.move_y == -1))
		infos->player.move_y = 0;
	if (key == XK_s && (infos->player.move_y == 1
			|| infos->player.move_y == -1))
		infos->player.move_y = 0;
	if (key == XK_a && (infos->player.move_x == 1))
		infos->player.move_x = 0;
	if (key == XK_d && (infos->player.move_x == -1))
		infos->player.move_x = 0;
	return (0);
}

void	handlers_wait(t_infos *infos)
{
	mlx_hook(infos->mlx_window, DestroyNotify, StructureNotifyMask,
		close_all_handler, infos);
	mlx_hook(infos->mlx_window, KeyPress, KeyPressMask, key_press_handler,
		infos);
	mlx_hook(infos->mlx_window, KeyRelease, KeyReleaseMask, key_release_handler,
		infos);
}
