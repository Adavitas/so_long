/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:30 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 18:32:25 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	free_tiles(char **tiles)
{
	size_t	index;

	if (!tiles)
		return ;
	index = 0;
	while (tiles[index])
	{
		free(tiles[index]);
		index++;
	}
	free(tiles);
}

void	free_map(t_map *map)
{
	if (!map)
		return ;
	free_tiles(map->tiles);
	free(map);
}

void	free_sprites(t_game *game)
{
	int	index;

	index = 0;
	while (index < SPRITE_COUNT)
	{
		if (game->sprites[index].image)
			mlx_destroy_image(game->display.mlx_ptr,
				game->sprites[index].image);
		index++;
	}
	free(game->sprites);
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	if (game->map)
		free_map(game->map);
	if (game->sprites)
		free_sprites(game);
	if (game->display.window)
		mlx_destroy_window(game->display.mlx_ptr, game->display.window);
	if (game->display.mlx_ptr)
	{
		mlx_destroy_display(game->display.mlx_ptr);
		free(game->display.mlx_ptr);
	}
}

int	exit_game(t_game *game)
{
	free_game(game);
	exit(EXIT_SUCCESS);
}
