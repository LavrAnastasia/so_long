/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 21:21:18 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 11:55:04 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static int	line_len(const char *s)
{
	int	len;
	int	i;

	len = 0;
	i = 0;
	while (s[i] && s[i] != '\n' && s[i] != '\0')
	{
		len++;
		i++;
	}
	return (len);
}

bool	is_rectangular(char *line)
{
	int	i;
	int	current_line_len;
	int	expected_len;

	i = 0;
	expected_len = line_len(line);
	if (expected_len == 0 || expected_len > 61)
		return (0);
	i = expected_len;
	if (line[i] == '\n')
		i++;
	while (line[i])
	{
		current_line_len = line_len(&(line[i]));
		if (current_line_len != expected_len)
			return (0);
		i += current_line_len;
		if (line[i] == '\n')
			i++;
	}
	return (1);
}

void	check_path(t_game *game)
{
	int		x;
	int		y;
	char	**map_copy;

	y = 0;
	map_copy = copy_map(game);
	if (map_copy == NULL)
		game_is_wrong("Malloc error during map copy", game);
	flood_fill(map_copy, game->pl_x, game->pl_y);
	while (y < game->m_height)
	{
		x = 0;
		while (x < game->m_width)
		{
			if (map_copy[y][x] != '1' && map_copy[y][x] != '0'
				&& map_copy[y][x] != '*')
			{
				free_map(map_copy);
				game_is_wrong("Path validation failure", game);
			}
			x++;
		}
		y++;
	}
	free_map(map_copy);
}

void	flood_fill(char **map, int x, int y)
{
	if (map[y][x] == '1' || map[y][x] == '*')
		return ;
	if (map[y][x] == 'E')
	{
		map[y][x] = '1';
		return ;
	}
	if (map[y][x] == '0' || map[y][x] == 'P' || map[y][x] == 'C')
		map[y][x] = '*';
	flood_fill(map, x - 1, y);
	flood_fill(map, x + 1, y);
	flood_fill(map, x, y - 1);
	flood_fill(map, x, y + 1);
}
