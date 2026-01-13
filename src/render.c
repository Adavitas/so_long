/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:46 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 13:59:47 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	init_window(t_game *game, t_map *map)
{
	game->display.mlx_ptr = mlx_init();
	if (!game->display.mlx_ptr)
		error_exit(game, "Graphics error: Failed to initialize MiniLibX");
	game->display.window = mlx_new_window(game->display.mlx_ptr,
			map->width * SPRITE_SIZE, map->height * SPRITE_SIZE, "so_long");
	if (!game->display.window)
		error_exit(game, "Graphics error: Failed to create window");
}

void	load_sprites(t_game *game)
{
	char	*files[5];
	int		i;

	files[0] = SPACE_IMG;
	files[1] = WALL_IMG;
	files[2] = COIN_IMG;
	files[3] = EXIT_IMG;
	files[4] = PLAYER_IMG;
	game->sprites = ft_calloc(SPRITE_COUNT, sizeof(t_sprite));
	if (!game->sprites)
		error_exit(game, "Memory error: Failed to allocate sprite array");
	i = -1;
	while (++i < SPRITE_COUNT)
	{
		game->sprites[i].image = mlx_xpm_file_to_image(game->display.mlx_ptr,
				files[i], &game->sprites[i].width, &game->sprites[i].height);
		if (!game->sprites[i].image)
			error_exit(game, "Graphics error: Failed to load sprite image");
		if (game->sprites[i].width != SPRITE_SIZE
			|| game->sprites[i].height != SPRITE_SIZE)
			error_exit(game,
				"Graphics error: Invalid sprite size (must be 32x32)");
	}
}

void	draw_tile(t_game *game, t_point position)
{
	int			sprite_index;
	char		tile;
	t_sprite	sprite;

	tile = game->map->tiles[position.y][position.x];
	if (tile == WALL)
		sprite_index = WALL_SPRITE;
	else if (tile == COIN)
		sprite_index = COIN_SPRITE;
	else if (tile == EXIT)
		sprite_index = EXIT_SPRITE;
	else if (tile == PLAYER)
		sprite_index = PLAYER_SPRITE;
	else
		sprite_index = SPACE_SPRITE;
	sprite = game->sprites[sprite_index];
	mlx_put_image_to_window(game->display.mlx_ptr, game->display.window,
		sprite.image, sprite.width * position.x, sprite.height * position.y);
}

void	draw_map(t_game *game, t_map *map)
{
	t_u32	x;
	t_u32	y;

	y = -1;
	while (++y < map->height)
	{
		x = -1;
		while (++x < map->width)
			draw_tile(game, (t_point){x, y});
	}
}
