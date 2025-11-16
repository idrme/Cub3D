SRC = 	src/main.c\
		src/parsing/src/read_file.c\
		src/parsing/src/pars_infos.c\
		src/parsing/src/pars_infos_functions.c\
		src/parsing/src/pars_color.c\
		src/parsing/src/pars_tex.c\
		src/parsing/src/clean_mem.c\
		src/parsing/src/pars_map_functions.c\
		src/parsing/src/pars_map.c\
		src/parsing/src/check_closed_map.c\
		src/events.c\
		src/minilibx.c\
		src/init.c\
		src/minimap.c\
		src/raycasting.c\
		src/move_player.c\
		src/texture.c\
		src/init_player_data.c\
		src/move_player_position.c\
		src/raycasting2.c
		

OBJS = $(SRC:.c=.o)

NAME = cub3D

LIBFT = libft.a
MLX = libmlx.a
INCLUDE =  -I ./include/ -I ./lib/libft/includes/ -I ./lib/minilibx-linux/

LIB = $(LIBFT) $(MLX)

BONUS = 0

all:  $(LIB) $(NAME)

$(LIBFT) :
	make -C ./lib/libft
	mv ./lib/libft/$(LIBFT) ./

$(MLX) :
	make -C ./lib/minilibx-linux
	mv ./lib/minilibx-linux/$(MLX) ./

$(NAME) : $(OBJS)
	cc -Wall -Werror -Wextra -D BONUS=$(BONUS) -o $(NAME) $(INCLUDE) $(OBJS) -g $(LIB) -lXext -lX11 -lm

%.o : %.c
	cc -Wall -Werror -Wextra -D BONUS=$(BONUS) -c $< -o $@ $(INCLUDE) -g

clean :
	make clean -C ./lib/libft
	make clean -C ./lib/minilibx-linux
	rm $(OBJS)


fclean : clean
	rm $(NAME)
	rm $(LIBFT)
	rm $(MLX)

bonus :
	make all BONUS=1

re : fclean all
