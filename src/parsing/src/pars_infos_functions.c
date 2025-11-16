/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_infos_functions.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 10:27:50 by tissad            #+#    #+#             */
/*   Updated: 2024/11/14 15:43:18 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

#define STOPCHR "  \n"

static inline bool	is_stop_char(char c)
{
	int	i;

	i = 0;
	while (STOPCHR[i])
	{
		if (c == STOPCHR[i])
			return (true);
		i++;
	}
	return (false);
}

char	*get_val_tex(char **pstr)
{
	static char	buf[1024];
	int			i;
	char		*str;

	str = *pstr;
	while (str && *str && ft_whitespace(*str))
		str++;
	i = 0;
	while (str && *str && !is_stop_char(*str))
	{
		buf[i] = *str;
		i++;
		str++;
	}
	*pstr = str;
	buf[i] = 0;
	return (ft_strdup(buf));
}

char	*get_val_color(char **pstr)
{
	static char	buf[1024];
	int			i;
	char		*str;

	str = *pstr;
	while (str && *str && *str == ' ')
		str++;
	i = 0;
	while (str && *str && *str != '\n')
	{
		while (str && *str && *str == ' ')
			str++;
		buf[i] = *str;
		i++;
		str++;
	}
	*pstr = str;
	buf[i] = 0;
	return (ft_strdup(buf));
}
