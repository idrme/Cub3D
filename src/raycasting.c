/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:26:44 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:26:45 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Calcule le point sur l'écran a partir duquel on commence le mur (vertical)
int	get_drawstart(t_infos *infos)
{
	int	drawstart;

	drawstart = -infos->player.lineheight / 2 + WINDOW_HEIGHT / 2;
	if (drawstart < 0)
		drawstart = 0;
	return (drawstart);
}

// Calcule le point sur l'écran jusquou va le mur (vertical)
int	get_drawend(t_infos *infos)
{
	int	drawend;

	drawend = infos->player.lineheight / 2 + WINDOW_HEIGHT / 2;
	if (drawend >= WINDOW_HEIGHT)
		drawend = WINDOW_HEIGHT;
	return (drawend);
}

// Appelé depuis show_one_height pour afficher
void	show_real(t_infos *infos, int x, int tex_x, int texture_id)
{
	double	step;
	double	tex_pos;
	int		y;
	int		tex_y;

	step = 1.0 * infos->textures[texture_id].height / infos->player.lineheight;
	tex_pos = (get_drawstart(infos) - WINDOW_HEIGHT / 2
			+ infos->player.lineheight / 2) * step;
	y = get_drawstart(infos);
	while (y < get_drawend(infos))
	{
		tex_y = (int)tex_pos & (infos->textures[texture_id].height - 1);
		tex_pos = tex_pos + step;
		put_pixel(x, y, infos->image, get_pixel(infos, tex_x, tex_y,
				texture_id));
		y++;
	}
}

// Affiche une colonne (verticale) représentant un mur AVEC UNE TEXTURE
void	show_one_height_wall_with_texture(t_infos *infos, int x)
{
	double	wall_x;
	int		tex_x;
	int		texture_id;

	texture_id = get_texture_id(infos);
	if (infos->player.side == 0)
		wall_x = infos->player.pos_y + infos->player.perpwalldist
			* infos->player.raydir_y;
	else
		wall_x = infos->player.pos_x + infos->player.perpwalldist
			* infos->player.raydir_x;
	wall_x = wall_x - floor(wall_x);
	tex_x = (int)(wall_x * (double)infos->textures[texture_id].width);
	if (infos->player.side == 0 && infos->player.raydir_x > 0)
		tex_x = infos->textures[texture_id].width - tex_x - 1;
	if (infos->player.side == 1 && infos->player.raydir_y < 0)
		tex_x = infos->textures[texture_id].width - tex_x - 1;
	show_real(infos, x, tex_x, texture_id);
}

// Boucle principale du raycasting
void	raycasting(t_infos *infos)
{
	int	x;

	x = 0;
	while (x < WINDOW_WIDTH)
	{
		prepare_dda(infos, x);
		prepare_dda2(infos);
		dda(infos);
		get_height(infos);
		show_one_height_wall_with_texture(infos, x);
		x++;
	}
}
