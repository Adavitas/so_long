/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_moves.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:43 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 18:38:47 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	is_valid_move(t_game *game, t_point next_pos)
{
	return (tile_at(game, next_pos) != WALL);
}

static void	move_player(t_game *game, t_point next_pos)
{
	t_tile	next_tile;

	next_tile = game->map->tiles[next_pos.y][next_pos.x];
	game->map->tiles[game->pos.y][game->pos.x]
		= game->saved_tile;
	if (next_tile == COIN)
	{
		game->saved_tile = SPACE;
		game->collected++;
	}
	else if (next_tile == EXIT)
		game->saved_tile = EXIT;
	else
		game->saved_tile = next_tile;
	game->map->tiles[next_pos.y][next_pos.x] = PLAYER;
	draw_tile(game, game->pos);
	draw_tile(game, next_pos);
	game->pos = next_pos;
	ft_printf("Moves: %d\n", ++game->move_count);
	if (next_tile == EXIT && game->collected == game->map->coin_count)
	{
		ft_printf("You won! Total moves: %d\n", game->move_count);
		exit_game(game);
	}
}

int	handle_keypress(int key, t_game *game)
{
	t_point	next_pos;

	next_pos = game->pos;
	if (key == ESC)
		exit_game(game);
	else if (key == KEY_W || key == 'z' || key == 'Z' || key == KEY_UP)
		next_pos.y--;
	else if (key == KEY_S || key == 's' || key == KEY_DOWN)
		next_pos.y++;
	else if (key == KEY_A || key == 'q' || key == 'Q' || key == KEY_LEFT)
		next_pos.x--;
	else if (key == KEY_D || key == 'd' || key == KEY_RIGHT)
		next_pos.x++;
	if (is_valid_move(game, next_pos))
		move_player(game, next_pos);
	return (0);
}
