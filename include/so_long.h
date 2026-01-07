/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 14:00:11 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 18:38:47 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft.h"
# include "ft_printf.h"
# include "mlx.h"
# include <fcntl.h>

# define SPRITE_SIZE	32
# define SPRITE_COUNT	5
# define MAX_WIDTH		3840
# define MAX_HEIGHT		2160
# define VALID_TILES	"01CEP"

# define WALL_IMG		"resources/sprites/wall.xpm"
# define SPACE_IMG		"resources/sprites/floor.xpm"
# define COIN_IMG		"resources/sprites/collectible.xpm"
# define EXIT_IMG		"resources/sprites/exit.xpm"
# define PLAYER_IMG		"resources/sprites/player.xpm"

# define ESC			65307
# define KEY_W			'w'
# define KEY_A			'a'
# define KEY_S			's'
# define KEY_D			'd'
# define KEY_UP			65362
# define KEY_DOWN		65364
# define KEY_LEFT		65361
# define KEY_RIGHT		65363

# define ON_KEYPRESS	2
# define ON_CLOSE		17
# define KEYPRESS_MASK	1L
# define CLOSE_MASK		131072L

typedef unsigned int	t_u32;

typedef enum e_tile
{
	SPACE = '0',
	WALL = '1',
	COIN = 'C',
	EXIT = 'E',
	PLAYER = 'P'
}	t_tile;

typedef enum e_sprite_index
{
	SPACE_SPRITE,
	WALL_SPRITE,
	COIN_SPRITE,
	EXIT_SPRITE,
	PLAYER_SPRITE
}	t_sprite_index;

typedef struct s_point
{
	t_u32	x;
	t_u32	y;
}	t_point;

typedef struct s_display
{
	void	*mlx_ptr;
	void	*window;
}	t_display;

typedef struct s_sprite
{
	void	*image;
	int		width;
	int		height;
}	t_sprite;

typedef struct s_map
{
	char	**tiles;
	t_u32	width;
	t_u32	height;
	t_u32	coin_count;
	t_u32	exit_count;
	t_u32	player_count;
}	t_map;

typedef struct s_game
{
	t_map		*map;
	t_point		pos;
	t_display	display;
	t_sprite	*sprites;
	t_u32		collected;
	t_u32		move_count;
	t_tile		saved_tile;
}	t_game;

t_tile	tile_at(t_game *game, t_point position);
void	flood_fill_recursive(t_point pos, char **path, int *c, int *e);
int		flood_fill(t_map *map, t_point start, char **path);
int		error_exit(t_game *game, char *message);
void	validate_file_extension(char *filename);
int		validate_screen_size(t_map *map);

void	free_tiles(char **tiles);
void	free_game(t_game *game);
int		exit_game(t_game *game);

void	validate_map(t_game *game);
int		validate_rectangle(t_map *map);
char	**duplicate_map(t_map *map, t_game *game);
char	**read_map_lines(int fd, t_u32 *row_count);
void	read_map(t_game *game, char *filename);

void	init_window(t_game *game, t_map *map);
void	load_sprites(t_game *game);
void	draw_tile(t_game *game, t_point position);
void	draw_map(t_game *game, t_map *map);

int		handle_keypress(int key, t_game *game);

#endif