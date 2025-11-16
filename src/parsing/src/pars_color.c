/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_color.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <imounjed@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 09:00:44 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 15:41:30 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

static inline int	rgb2int(int red, int green, int blue)
{
	if (red > 255 || green > 255 || blue > 255)
		return (-1);
	return ((red << 16) | (green << 8) | blue);
}

static inline unsigned int	pars_color(char *val)
{
	unsigned int	color;
	char			**rgb_strs;
	int				nb;

	rgb_strs = NULL;
	if (!val)
		return (-1);
	rgb_strs = ft_split(val, ',');
	free(val);
	if (!rgb_strs)
		return (-1);
	nb = 0;
	while (rgb_strs[nb])
		nb++;
	if (nb != 3)
		return (clean_tab(rgb_strs), -1);
	color = rgb2int(ft_atoi(rgb_strs[0]), ft_atoi(rgb_strs[1]),
			ft_atoi(rgb_strs[2]));
	return (clean_tab(rgb_strs), color);
}

char	*get_cf_colors(t_infos *infos, char **content, int cf)
{
	char	*val;
	char	*cp;

	cp = *content + 1;
	if (cf == 'F')
	{
		if ((int)infos->floor_color >= 0)
			return (ft_putstr_fd("Error\nExist floor color!\n", STDERR), NULL);
		val = get_val_color(&cp);
		infos->floor_color = pars_color(val);
	}
	if (cf == 'C')
	{
		if ((int)infos->ceiling_color >= 0)
			return (ft_putstr_fd("Error\n Exist ceiling color!\n", STDERR),
				NULL);
		val = get_val_color(&cp);
		infos->ceiling_color = pars_color(val);
	}
	return (cp);
}
