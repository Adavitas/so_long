/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_load.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:37 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 18:19:05 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

#define MAX_MAP_ROWS 1000

t_map	*allocate_map(t_u32 width, t_u32 height)
{
	t_map	*map;

	map = ft_calloc(1, sizeof(t_map));
	if (!map)
		return (NULL);
	map->tiles = ft_calloc(height + 1, sizeof(char *));
	if (!map->tiles)
	{
		free(map);
		return (NULL);
	}
	map->width = width;
	map->height = height;
	return (map);
}

char	**read_map_lines(int fd, t_u32 *row_count)
{
	char	*line;
	char	**lines;

	lines = malloc(sizeof(char *) * MAX_MAP_ROWS);
	if (!lines)
		return (NULL);
	*row_count = 0;
	line = get_next_line(fd);
	while (line)
	{
		lines[*row_count] = ft_strtrim(line, "\n");
		free(line);
		if (!lines[*row_count])
			return (NULL);
		(*row_count)++;
		line = get_next_line(fd);
	}
	return (lines);
}

void	read_map(t_game *game, char *filename)
{
	int		fd;
	char	**lines;
	t_u32	index;
	t_u32	row_count;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		error_exit(game, "File error: Cannot open map file");
	lines = read_map_lines(fd, &row_count);
	close(fd);
	if (!lines)
		error_exit(game, "Memory error: Failed to allocate memory for map");
	game->map = allocate_map(0, row_count);
	if (!game->map)
		error_exit(game, "Memory error: Failed to create map structure");
	index = -1;
	while (++index < row_count)
		game->map->tiles[index] = lines[index];
	free(lines);
}

int	validate_rectangle(t_map *map)
{
	t_u32	index;
	t_u32	first_row_len;

	index = 0;
	first_row_len = ft_strlen(map->tiles[0]);
	while (index < map->height)
	{
		if (ft_strlen(map->tiles[index++]) != first_row_len)
			return (0);
	}
	map->width = first_row_len;
	return (1);
}

char	**duplicate_map(t_map *map, t_game *game)
{
	char	**tiles;
	t_u32	index;

	tiles = ft_calloc(map->height + 1, sizeof(char *));
	if (!tiles)
		error_exit(game,
			"Memory error: Failed to allocate memory for path validation");
	index = 0;
	while (index < map->height)
	{
		tiles[index] = ft_strdup(map->tiles[index]);
		if (!tiles[index])
		{
			free_tiles(tiles);
			error_exit(game,
				"Memory error: Failed to duplicate map for validation");
		}
		index++;
	}
	return (tiles);
}
