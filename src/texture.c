/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   texture.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:26:57 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:26:59 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Retourne la couleur du pixel (x, y) de la texture ayant l'id id
unsigned int	get_pixel(t_infos *infos, int x, int y, int id)
{
	t_texture	texture;
	int			offset;

	texture = infos->textures[id];
	offset = (texture.line_len * y) + (texture.bpp / 8) * x;
	return (*(unsigned int *)(texture.pixel_ptr + offset));
}

// Charge la texture a l'aide de la minilibx
int	init_texture(t_infos *infos, int id)
{
	void	*image_ptr;

	infos->textures[id].image_ptr = mlx_xpm_file_to_image(
			infos->mlx_connection,
			infos->textures[id].path,
			&infos->textures[id].width,
			&infos->textures[id].height);
	if (!infos->textures[id].image_ptr)
	{
		printf("Error loading texture.\n");
		return (-1);
	}
	image_ptr = infos->textures[id].image_ptr;
	infos->textures[id].pixel_ptr = mlx_get_data_addr(image_ptr,
			&infos->textures[id].bpp, &infos->textures[id].line_len,
			&infos->textures[id].endian);
	return (0);
}
