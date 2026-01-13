/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_check.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:35 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 18:30:32 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	validate_walls(t_map *map)
{
	t_u32	index;

	index = 0;
	while (index < map->height)
	{
		if (map->tiles[index][0] != WALL
			|| map->tiles[index][map->width - 1] != WALL)
			return (0);
		index++;
	}
	index = 0;
	while (index < map->width)
	{
		if (map->tiles[0][index] != WALL
			|| map->tiles[map->height - 1][index] != WALL)
			return (0);
		index++;
	}
	return (1);
}

static void	process_tile(t_map *map, t_game *game, t_u32 index, t_u32 j)
{
	if (map->tiles[index][j] == PLAYER)
	{
		map->player_count++;
		game->pos = (t_point){j, index};
		game->saved_tile = SPACE;
	}
	else if (map->tiles[index][j] == EXIT)
		map->exit_count++;
	else if (map->tiles[index][j] == COIN)
		map->coin_count++;
}

int	validate_elements(t_map *map, t_game *game)
{
	t_u32	index;
	t_u32	jdex;

	index = 0;
	while (index < map->height)
	{
		jdex = 0;
		while (jdex < map->width)
		{
			if (!ft_strchr(VALID_TILES, map->tiles[index][jdex]))
				return (0);
			process_tile(map, game, index, jdex);
			jdex++;
		}
		index++;
	}
	return (map->player_count == 1 && map->exit_count == 1
		&& map->coin_count >= 1);
}

int	validate_path(t_map *map, t_game *game)
{
	int		result;
	char	**tiles;

	tiles = duplicate_map(map, game);
	result = flood_fill(map, game->pos, tiles);
	free_tiles(tiles);
	return (result);
}

void	validate_map(t_game *game)
{
	if (!game->map->height)
		error_exit(game, "Empty map: Map file is empty");
	if (!validate_rectangle(game->map))
		error_exit(game, "Invalid format: Map must be rectangular");
	if (!validate_screen_size(game->map))
		error_exit(game, "Map too large: Exceeds screen resolution limits");
	if (!validate_walls(game->map))
		error_exit(game, "Invalid walls: Map must be enclosed by walls");
	if (!validate_elements(game->map, game))
		error_exit(game,
			"Invalid tiles: Must have 1 player, 1 exit, 1+ collectible");
	if (!validate_path(game->map, game))
		error_exit(game,
			"Invalid path: No valid path to collect all items and exit");
}
