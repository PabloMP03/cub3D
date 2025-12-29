/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:37:26 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/12/23 20:36:31 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# define WIN_WIDTH 1024
# define WIN_HEIGHT 768
# define TILE_SIZE 256
# define MINIMAP_SCALE 0.2
# define MINIMAP_TILE 8

# include <stdlib.h>
# include <unistd.h>
# include <stdio.h>
# include <string.h>
# include <math.h>
# include <stdbool.h>
# include <X11/X.h>
# include <X11/keysym.h>
# include "libft/libft.h"
# include "minilibx_linux/mlx.h"

typedef struct s_point
{
	int	i;
	int	j;
}	t_point;

typedef struct s_pos
{
	double	x;
	double	y;
}	t_pos;

typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
	int		width;
	int		height;
}	t_img;

typedef struct s_raycast
{
	double		ray_dir_x;
	double		ray_dir_y;
	int			map_x;
	int			map_y;
	double		delta_dist_x;
	double		delta_dist_y;
	double		side_dist_x;
	double		side_dist_y;
	double		perp_wall_dist;
	int			line_height;
	int			tex_x;
	int			tex_y;
	double		tex_pos;
	int			side;
	int			draw_start;
	int			draw_end;
	double		step;
	t_pos		grid_pos;
	t_img		current_tex;
}	t_raycast;

typedef struct s_player
{
	t_pos	position;
	double	angle;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	double	move_speed;
	double	turn_rate;
	bool	key_w;
	bool	key_s;
	bool	key_a;
	bool	key_d;
	bool	key_left;
	bool	key_right;
}	t_player;

typedef struct s_textures
{
	char	*no_path;
	char	*so_path;
	char	*we_path;
	char	*ea_path;
	t_img	north;
	t_img	south;
	t_img	west;
	t_img	east;
	t_img	door_open;
	t_img	door_closed;
}	t_textures;

typedef struct s_colors
{
	char	id;
	int		r_code;
	int		g_code;
	int		b_code;
}	t_colors;

typedef struct s_game
{
	void		*mlx_ptr;
	void		*win_ptr;
	char		**grid;
	int			map_width;
	int			map_height;
	int			floor_color;
	int			ceiling_color;
	t_img		img;
	t_player	player;
	t_textures	textures;
	t_colors	floor;
	t_colors	ceiling;
	t_raycast	raycast;
}	t_game;

// init
void	start_engine(t_game *eng);
int		input_checker(char *fname);

// parser
int		parse_line(t_game *eng, int fd, char *raw);
void	parser(t_game *eng, char *filepath);

// parser_utils
void	drain_fd(int fd);
int		skip_ws(char *raw);
void	fail_and_exit(t_game *eng, char *clean_line, int fd);

// color_parser
int		color_parser(t_game *eng, char *raw);

// texture_parser
int		texture_parser(t_game *eng, char *raw);

// map_parser
int		parse_map(t_game *eng, int fd, char *raw);
int		build_grid(t_game *eng, t_list *line_list, int width, int height);

// validate_map
int		val_map(t_game *eng);

// map_utils
void	align_row(char *dest, const char *src, int width);
void	set_facing(t_game *eng, int row, int col);
int	check_map_exists(t_game *eng);

// events
int		keypress(int keycode, t_game *game);
int		keyrelease(int keycode, t_player *player);
int		exit_game(t_game *game);
void	handle_movement(t_game *game);
void	rotate_player(t_player *player, double turn_rate);
void	door_state(t_game *game, t_player *player);

// raycast
void	raycast(t_game *eng, int shade);

// raycast_utils
void	setup_raycast(t_raycast *rc, t_player *player, t_game *eng);
void	setup_dda(t_raycast *rc, t_player *player, int x);

// render
int		render_loop(t_game *eng);
int		get_texture(t_img *tex, int x, int y);

// minimap
void	draw_minimap(t_game *eng);

// clean
void	clean_eng(t_game *eng);

// utils
void	bind_events(t_game *eng);
void	load_textures(t_game *eng);
void	put_pixel(t_img *img, int x, int y, int shade);
void	handle_error(t_game *eng, char *message, int flag);

#endif
