/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pars.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tissad <tissad@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 08:46:56 by tissad            #+#    #+#             */
/*   Updated: 2024/11/14 20:00:50 by tissad           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PARS_H

# define PARS_H
# include <cub3d.h>
# define ORIENTATION_P "NEWS"
# define AUTORISED_CHAR "0 1"
# define DEFAULT_CEILING_COLOR 0x0000FF
# define DEFAULT_FLOOR_COLOR 0x282828

# define NOPLYER 0
# define MULTIPOS 2
# define EMPTYLINE 3
# define FORBBIDENCHAR 4
# define STDERR 2

// read file .cub
char	*read_file(const char *file_name);
bool	check_extension(const char *file_name, const char *ext);
// pars ifos map functions
char	*get_val_tex(char **pstr);
char	*get_val_color(char **pstr);
// pars color
char	*get_cf_colors(t_infos *infos, char **content, int cf);
// pars textures
char	*get_tex(t_infos *infos, char **content, int orientation);
// pars map infos
char	*get_infos(t_infos *infos, char *content);
char	*pars_infos(t_infos *infos, char *content);
// pars map description
int		valid_line(t_infos *info, char *line, int h, int count);
t_map	*alloc_map(t_infos *info, char **content, int h, int w);
void	pars_map(t_infos *infos, char *content);
bool	is_valid(t_infos *info);
// clean memory functions
void	clean_textures(t_infos *info);
void	clean_tab(char **tab);
void	clean_all(t_infos *infos, char **lines);
bool	print_error(t_infos *info, char **content, int error);

#endif