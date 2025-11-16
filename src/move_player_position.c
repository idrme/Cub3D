/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_player_position.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 22:55:28 by tissad            #+#    #+#             */
/*   Updated: 2024/11/14 22:55:29 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	move_forward(t_infos *infos)
{
	double	temp_x;
	double	temp_y;

	temp_x = infos->player.pos_x + infos->player.dir_x * SPEED_MOVE;
	temp_y = infos->player.pos_y + infos->player.dir_y * SPEED_MOVE;
	if (!is_wall(infos, (int)temp_x, (int)temp_y))
	{
		infos->player.pos_x = temp_x;
		infos->player.pos_y = temp_y;
	}
	return (0);
}

int	move_backward(t_infos *infos)
{
	double	temp_x;
	double	temp_y;

	temp_y = infos->player.pos_y - infos->player.dir_y * SPEED_MOVE;
	temp_x = infos->player.pos_x - infos->player.dir_x * SPEED_MOVE;
	if (!is_wall(infos, (int)temp_x, (int)temp_y))
	{
		infos->player.pos_x = temp_x;
		infos->player.pos_y = temp_y;
	}
	return (0);
}

int	move_right(t_infos *infos)
{
	double	temp_x;
	double	temp_y;

	temp_x = infos->player.pos_x + infos->player.dir_y * SPEED_MOVE;
	temp_y = infos->player.pos_y - infos->player.dir_x * SPEED_MOVE;
	if (!is_wall(infos, (int)temp_x, (int)temp_y))
	{
		infos->player.pos_x = temp_x;
		infos->player.pos_y = temp_y;
	}
	return (0);
}

int	move_left(t_infos *infos)
{
	double	temp_x;
	double	temp_y;

	temp_x = infos->player.pos_x - infos->player.dir_y * SPEED_MOVE;
	temp_y = infos->player.pos_y + infos->player.dir_x * SPEED_MOVE;
	if (!is_wall(infos, (int)temp_x, (int)temp_y))
	{
		infos->player.pos_x = temp_x;
		infos->player.pos_y = temp_y;
	}
	return (0);
}
