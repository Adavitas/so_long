/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:48 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 18:07:42 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_tile	tile_at(t_game *game, t_point position)
{
	return (game->map->tiles[position.y][position.x]);
}

static void	setup_hooks(t_game *game)
{
	mlx_hook(game->display.window, ON_KEYPRESS, KEYPRESS_MASK,
		handle_keypress, game);
	mlx_hook(game->display.window, ON_CLOSE, CLOSE_MASK,
		exit_game, game);
	mlx_loop(game->display.mlx_ptr);
}

static void	init_game(char *filename)
{
	t_game	game;

	ft_bzero(&game, sizeof(t_game));
	read_map(&game, filename);
	validate_map(&game);
	init_window(&game, game.map);
	load_sprites(&game);
	draw_map(&game, game.map);
	setup_hooks(&game);
}

int	main(int argc, char **argv)
{
	if (argc != 2)
		error_exit(NULL, "Usage: ./so_long <map_file.ber>");
	validate_file_extension(argv[1]);
	init_game(argv[1]);
	return (0);
}
