/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/14 11:16:11 by tissad            #+#    #+#             */
/*   Updated: 2024/11/15 18:08:14 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/pars.h"

static inline bool	check_empty_line(char *content)
{
	char	*nl;

	nl = ft_strrchr(content, '\n');
	if (nl && *nl && !*(nl + 1))
	{
		while (*nl && ft_whitespace(*nl))
		{
			*nl = 0;
			nl--;
		}
	}
	while (content && *content)
	{
		if (*content == '\n')
		{
			content++;
			while (*content && *content == ' ')
				content++;
			if (*content && *content == '\n')
				return (true);
		}
		content++;
	}
	return (false);
}

static inline bool	get_map(t_infos *info, char **content)
{
	int	len;
	int	ct;
	int	witdh;
	int	i;

	witdh = 0;
	ct = 0;
	i = 0;
	while (content[i])
	{
		ct = valid_line(info, content[i], i, ct);
		if (print_error(info, content, ct) == true)
			return (false);
		len = ft_strlen(content[i]);
		if (len > witdh)
			witdh = len;
		i++;
	}
	if (ct == NOPLYER)
		return (ft_putstr_fd("Error\nInvalid map: No player!\n", STDERR),
			clean_all(info, content), false);
	if (!alloc_map(info, content, i, witdh))
		return (ft_putstr_fd("Error\nMem alloc!\n", STDERR), clean_all(info,
				content), false);
	return (true);
}

void	pars_map(t_infos *infos, char *content)
{
	char	**lines;
	char	*cp;

	cp = content;
	content = pars_infos(infos, content);
	if (!content || !*content)
		return (free(cp), clean_textures(infos), exit(EXIT_FAILURE));
	if (check_empty_line(content))
		return (ft_putstr_fd("Error\nInvalid map: Empty line detected!\n", \
		STDERR), free(cp), clean_textures(infos), exit(EXIT_FAILURE));
	lines = ft_split(content, '\n');
	free(cp);
	if (!lines)
		return (ft_putstr_fd("Error\nInvalid map: Empty map!\n", STDERR),
			clean_textures(infos), exit(EXIT_FAILURE));
	if (get_map(infos, lines) == false)
		return (clean_textures(infos), exit(EXIT_FAILURE));
	clean_tab(lines);
	if (is_valid(infos) == false)
		return (clean_all(infos, infos->map.maps), exit(EXIT_FAILURE));
}
