/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:26:08 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:26:11 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_wall(t_infos *infos, int x, int y)
{
	if (infos->map.maps[x][y] == '1')
		return (1);
	else
		return (0);
}

int	rotate(t_infos *infos, double rotspeed)
{
	double	temp;

	temp = infos->player.dir_x;
	infos->player.dir_x = infos->player.dir_x * cos(rotspeed)
		- infos->player.dir_y * sin(rotspeed);
	infos->player.dir_y = temp * sin(rotspeed) + infos->player.dir_y
		* cos(rotspeed);
	temp = infos->player.plan_x;
	infos->player.plan_x = infos->player.plan_x * cos(rotspeed)
		- infos->player.plan_y * sin(rotspeed);
	infos->player.plan_y = temp * sin(rotspeed) + infos->player.plan_y
		* cos(rotspeed);
	return (0);
}

int	move_player(t_infos *infos)
{
	if (infos->player.rotate != 0)
	{
		rotate(infos, SPEED * infos->player.rotate);
	}
	if (infos->player.move_y == 1)
	{
		move_forward(infos);
	}
	if (infos->player.move_y == -1)
	{
		move_backward(infos);
	}
	if (infos->player.move_x == -1)
	{
		move_right(infos);
	}
	if (infos->player.move_x == 1)
	{
		move_left(infos);
	}
	return (0);
}
