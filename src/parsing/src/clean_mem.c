/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_mem.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/11 17:50:03 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 14:06:42 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

void	clean_tab(char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	if (tab)
		free(tab);
}

void	clean_textures(t_infos *info)
{
	int	i;

	i = 0;
	while (i < NB_TEXTURE)
	{
		if (info->textures[i].path)
		{
			free(info->textures[i].path);
			info->textures[i].path = NULL;
		}
		i++;
	}
}

void	clean_all(t_infos *infos, char **lines)
{
	clean_textures(infos);
	clean_tab(lines);
}

bool	print_error(t_infos *info, char **content, int error)
{
	if (error == MULTIPOS)
		ft_putstr_fd("Error\nInvalid map: Multiple player Orientations!\n",
			STDERR);
	if (error == FORBBIDENCHAR)
		ft_putstr_fd("Error\nInvalid map: Invalid char dectetd!\n", STDERR);
	if (error > 1)
	{
		clean_all(info, content);
		return (true);
	}
	return (false);
}
