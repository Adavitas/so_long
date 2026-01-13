/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_validate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:40 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 16:42:57 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	flood_fill_recursive(t_point pos, char **path, int *c, int *e)
{
	if (path[pos.y][pos.x] == WALL)
		return ;
	if (path[pos.y][pos.x] == COIN)
		(*c)++;
	else if (path[pos.y][pos.x] == EXIT)
		*e = 1;
	path[pos.y][pos.x] = WALL;
	flood_fill_recursive((t_point){pos.x + 1, pos.y}, path, c, e);
	flood_fill_recursive((t_point){pos.x - 1, pos.y}, path, c, e);
	flood_fill_recursive((t_point){pos.x, pos.y + 1}, path, c, e);
	flood_fill_recursive((t_point){pos.x, pos.y - 1}, path, c, e);
}

int	flood_fill(t_map *map, t_point start, char **path)
{
	int	c;
	int	e;

	c = 0;
	e = 0;
	flood_fill_recursive(start, path, &c, &e);
	return (c == (int)map->coin_count && e == 1);
}

int	error_exit(t_game *game, char *message)
{
	free_game(game);
	ft_printf("Error\n%s\n", message);
	exit(EXIT_FAILURE);
}

void	validate_file_extension(char *filename)
{
	size_t	len;

	len = ft_strlen(filename);
	if (len <= 4 || !ft_strnstr(filename + len - 4, ".ber", 4))
		error_exit(NULL, "Invalid file: Map must have .ber extension");
}

int	validate_screen_size(t_map *map)
{
	if (map->width * SPRITE_SIZE > MAX_WIDTH)
		return (0);
	if (map->height * SPRITE_SIZE > MAX_HEIGHT)
		return (0);
	return (1);
}
