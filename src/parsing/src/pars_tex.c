/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_tex.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 09:04:24 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 18:28:00 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

char	*get_tex(t_infos *infos, char **content, int orientation)
{
	char	*cp;

	cp = *content + 2;
	if (infos->textures[orientation].path)
		return (ft_putstr_fd("Error\nExist texture!\n", STDERR),
			ft_putstr_fd(infos->textures[orientation].path, STDERR),
			ft_putstr_fd("\n", STDERR), NULL);
	infos->textures[orientation].path = get_val_tex(&cp);
	return (cp);
}
