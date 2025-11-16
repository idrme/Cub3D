/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:53:36 by imounjed          #+#    #+#             */
/*   Updated: 2024/11/15 16:53:41 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include "../lib/minilibx-linux/mlx.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <errno.h>
# include <fcntl.h>
# include <libft.h>
# include <math.h>
# include <stdbool.h>
# include <stdio.h>
# include <stdlib.h>
# include <unistd.h>

# define WINDOW_WIDTH 1280
# define WINDOW_HEIGHT 720

# define BLACK 0x000000 // RGB(0, 0, 0)
# define WHITE 0xFFFFFF // RGB(255, 255, 255)
# define RED 0xFF0000   // RGB(255, 0, 0)
# define GREEN 0x00FF00 // RGB(0, 255, 0)
# define BLUE 0x0000FF  // RGB(0, 0, 255)
# define GRAY 0x282828
# define GRAY2 0x101010

# define PLAYER_POINT_SIZE_MINIMAP 0.1
	// Taille du point representant le player sur la minimap
# define MINIMAP_SIZE 4

# define NB_TEXTURE 4
# define SPEED 0.02
# define SPEED_MOVE 0.06

# ifndef BONUS
#  define BONUS 1
# endif

enum				e_orientations
{
	NO,
	SO,
	WE,
	EA
};
typedef struct s_player
{
	double			pos_x;
	double			pos_y;
	double			dir_x;
	double			dir_y;
	int				map_x;
	int				map_y;
	double			plan_x;
	double			plan_y;
	double			raydir_x;
	double			raydir_y;
	double			camera_x;
	double			sidedist_x;
	double			sidedist_y;
	double			deltadist_x;
	double			deltadist_y;
	int				step_x;
	int				step_y;
	int				hit;
	int				side;
	double			perpwalldist;
	int				lineheight;
	int				drawstart;
	int				drawend;
	int				x;
	int				rotate;
	int				move_y;
	int				move_x;
	char			orientation;
}					t_player;

typedef struct s_map
{
	char			**maps;
	int				nb_x;
	int				nb_y;
	int				minimap_max_height;
	int				minimap_size_block;
}					t_map;

typedef struct s_image
{
	void			*image_ptr;
	char			*pixel_ptr;
	int				bpp;
	int				line_len;
	int				endian;
}					t_image;

typedef struct s_texture
{
	void			*image_ptr;
	char			*pixel_ptr;
	int				bpp;
	int				line_len;
	int				endian;
	char			*name;
	char			*path;
	int				width;
	int				height;
}					t_texture;

typedef struct s_infos
{
	t_map			map;
	t_player		player;
	void			*mlx_connection;
	void			*mlx_window;
	t_image			image;
	t_texture		textures[5];
	unsigned int	ceiling_color;
	unsigned int	floor_color;
}					t_infos;

// Events
int					close_all_handler(t_infos *infos);
void				handlers_wait(t_infos *infos);

// Minilibx
void				mlx_lib_init(t_infos *infos);
void				put_pixel(int x, int y, t_image image, int color);

// Inits
void				init_map(t_infos *infos, char *file_name);
void				init_player(t_infos *infos);
void				init_minimap(t_infos *infos);

// Minimap
void				show_one_block(t_infos *infos, int x, int y, int color);
void				show_grid(t_infos *infos);
void				show_player2d(t_infos *infos);

// Raycasting
void				raycasting(t_infos *infos);

// Le rendu
int					render(t_infos *infos);

// Mouvements
int					move_player(t_infos *infos);

// Textures
int					init_texture(t_infos *infos, int id);
unsigned int		get_pixel(t_infos *infos, int x, int y, int id);
void				clean_all(t_infos *info, char **tab);

// Raycasting 2
void				prepare_dda(t_infos *infos, int x);
void				prepare_dda2(t_infos *infos);
void				dda(t_infos *infos);
void				get_height(t_infos *infos);
int					get_texture_id(t_infos *infos);

// Move position
int					move_forward(t_infos *infos);
int					move_backward(t_infos *infos);
int					move_right(t_infos *infos);
int					move_left(t_infos *infos);
int					is_wall(t_infos *infos, int x, int y);

// Init player data
void				init_player_1(t_infos *infos);
void				init_player_2(t_infos *infos);
void				init_player_all(t_infos *infos);

#endif
