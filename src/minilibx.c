/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minilibx.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:25:19 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:25:22 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	error_libx(void)
{
	write(2, "Error\n", 6);
	write(2, "libx", 4);
	exit(1);
}

void	mlx_lib_init(t_infos *infos)
{
	infos->mlx_connection = mlx_init();
	if (!infos->mlx_connection)
		error_libx();
	infos->mlx_window = mlx_new_window(infos->mlx_connection, WINDOW_WIDTH,
			WINDOW_HEIGHT, "Cub3D");
	if (!infos->mlx_window)
	{
		mlx_destroy_display(infos->mlx_connection);
		free(infos->mlx_connection);
		error_libx();
	}
	infos->image.image_ptr = mlx_new_image(infos->mlx_connection, WINDOW_WIDTH,
			WINDOW_HEIGHT);
	if (!infos->image.image_ptr)
	{
		mlx_destroy_display(infos->mlx_connection);
		mlx_destroy_window(infos->mlx_connection, infos->mlx_window);
		free(infos->mlx_connection);
		error_libx();
	}
	infos->image.pixel_ptr = mlx_get_data_addr(infos->image.image_ptr,
			&infos->image.bpp, &infos->image.line_len, &infos->image.endian);
}

void	put_pixel(int x, int y, t_image image, int color)
{
	int	offset;

	offset = (image.line_len * y) + (image.bpp / 8) * x;
	*(unsigned int *)(image.pixel_ptr + offset) = color;
}
