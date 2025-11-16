/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player_data.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 22:54:48 by tissad            #+#    #+#             */
/*   Updated: 2024/11/14 22:54:49 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	init_player_1(t_infos *infos)
{
	infos->player.pos_x = 0;
	infos->player.pos_y = 0;
	infos->player.dir_y = 0;
	infos->player.dir_x = 0;
	infos->player.map_x = 0;
	infos->player.map_y = 0;
	infos->player.plan_x = 0;
	infos->player.plan_y = 0;
	infos->player.raydir_y = 0;
	infos->player.raydir_x = 0;
	infos->player.camera_x = 0;
	infos->player.sidedist_x = 0;
	infos->player.sidedist_y = 0;
	infos->player.deltadist_y = 0;
	infos->player.deltadist_x = 0;
}

void	init_player_2(t_infos *infos)
{
	infos->player.step_x = 0;
	infos->player.step_y = 0;
	infos->player.hit = 0;
	infos->player.side = 0;
	infos->player.perpwalldist = 0;
	infos->player.lineheight = 0;
	infos->player.drawstart = 0;
	infos->player.drawend = 0;
	infos->player.x = 0;
	infos->player.rotate = 0;
	infos->player.move_y = 0;
	infos->player.move_x = 0;
}

// Met tout a zero dans le joueur au tout début
void	init_player_all(t_infos *infos)
{
	init_player_1(infos);
	init_player_2(infos);
}
