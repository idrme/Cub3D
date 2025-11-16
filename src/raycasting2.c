/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting2.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <imounjed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 22:56:03 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 17:13:48 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

// Prepare le DDA (1e partie) : calcule raydir, camera_x et deltadist
void	prepare_dda(t_infos *infos, int x)
{
	infos->player.camera_x = (2 * x / (double)WINDOW_WIDTH) - 1;
	infos->player.raydir_x = infos->player.dir_x + infos->player.plan_x
		* infos->player.camera_x;
	infos->player.raydir_y = infos->player.dir_y + infos->player.plan_y
		* infos->player.camera_x;
	infos->player.map_x = (int)infos->player.pos_x;
	infos->player.map_y = (int)infos->player.pos_y;
	infos->player.deltadist_x = fabs(1 / infos->player.raydir_x);
	infos->player.deltadist_y = fabs(1 / infos->player.raydir_y);
	infos->player.hit = 0;
}

// Prepare le DDA (2e partie) : calcule sidedist et step_x
void	prepare_dda2(t_infos *infos)
{
	if (infos->player.raydir_x < 0)
	{
		infos->player.step_x = -1;
		infos->player.sidedist_x = (infos->player.pos_x - infos->player.map_x)
			* infos->player.deltadist_x;
	}
	else
	{
		infos->player.step_x = 1;
		infos->player.sidedist_x = (infos->player.map_x + 1.0
				- infos->player.pos_x) * infos->player.deltadist_x;
	}
	if (infos->player.raydir_y < 0)
	{
		infos->player.step_y = -1;
		infos->player.sidedist_y = (infos->player.pos_y - infos->player.map_y)
			* infos->player.deltadist_y;
	}
	else
	{
		infos->player.step_y = 1;
		infos->player.sidedist_y = (infos->player.map_y + 1.0
				- infos->player.pos_y) * infos->player.deltadist_y;
	}
}

// Algo qui permet dobtenir la distance (1e partie) et nombre de case
void	dda(t_infos *infos)
{
	int	map_x;
	int	map_y;

	map_x = infos->player.map_x;
	map_y = infos->player.map_y;
	while (infos->player.hit == 0)
	{
		if (infos->player.sidedist_x < infos->player.sidedist_y)
		{
			infos->player.sidedist_x += infos->player.deltadist_x;
			map_x += infos->player.step_x;
			infos->player.side = 0;
		}
		else
		{
			infos->player.sidedist_y += infos->player.deltadist_y;
			map_y += infos->player.step_y;
			infos->player.side = 1;
		}
		if (infos->map.maps[map_x][map_y] == '1')
			infos->player.hit = 1;
	}
}

// Permet d'obtenir la taille du mur sur la colonne (verticale) actuelle
void	get_height(t_infos *infos)
{
	if (infos->player.side == 0)
		infos->player.perpwalldist = infos->player.sidedist_x
			- infos->player.deltadist_x;
	else
		infos->player.perpwalldist = infos->player.sidedist_y
			- infos->player.deltadist_y;
	infos->player.lineheight = (int)(WINDOW_HEIGHT
			/ infos->player.perpwalldist);
}

// Permet d'obtenir l'id de la texture a afficher pour un mur
int	get_texture_id(t_infos *infos)
{
	int	texture_id;

	if (infos->player.side == 0)
	{
		if (infos->player.raydir_x < 0)
			texture_id = SO;
		else
			texture_id = NO;
	}
	else
	{
		if (infos->player.raydir_y < 0)
			texture_id = EA;
		else
			texture_id = WE;
	}
	return (texture_id);
}
