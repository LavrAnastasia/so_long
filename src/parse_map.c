/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 15:30:58 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 12:25:59 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

t_game	*open_and_parse_map(char *data)
{
	t_game	*game;
	char	**map;
	char	*read_in_line;

	map = 0;
	read_in_line = open_map(data);
	if (!read_in_line || !read_in_line[0])
		exit_with_error("Map is empty");
	validate_map(read_in_line);
	map = ft_split(read_in_line, '\n');
	free(read_in_line);
	if (!map)
		exit_with_error("Malloc error in map ft_split");
	game = malloc(sizeof(t_game));
	if (!game)
		exit_with_error("Game struct malloc failure");
	ft_memset(game, 0, sizeof(t_game));
	game->map = map;
	init_game(game);
	check_path(game);
	return (game);
}

char	*open_map(char *data)
{
	int		fd;
	char	*map_in_one_line;
	char	*line;
	char	*tmp;

	map_in_one_line = NULL;
	fd = open(data, O_RDONLY);
	if (fd == -1)
		exit_with_error("Cannot open the map");
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		tmp = join_lines(map_in_one_line, line);
		if (!tmp)
		{
			clean_gnl_and_close(fd);
			exit_with_error("Malloc error");
		}
		map_in_one_line = tmp;
	}
	clean_gnl_and_close(fd);
	free(line);
	return (map_in_one_line);
}

char	*join_lines(char *s1, char *s2)
{
	char	*joined_line;

	if (!s1 && !s2)
		return (NULL);
	if (!s1)
		joined_line = ft_strdup(s2);
	else if (!s2)
		joined_line = ft_strdup(s1);
	else
		joined_line = ft_strjoin(s1, s2);
	free(s1);
	free(s2);
	return (joined_line);
}

void	validate_map(char *line)
{
	if (!is_valid_map(line))
		validation_is_wrong("The map contains extraneous symbols", line);
	else if (!is_rectangular(line))
		validation_is_wrong("Map is not rectangular", line);
	else if (!check_num_of_rows(line))
		validation_is_wrong("Incorrect number of rows in the map", line);
	else if (!check_players_and_col(line))
		validation_is_wrong("Not valid players, collectible or exit", line);
	else if (!check_walls(line))
		validation_is_wrong("Walls are broken", line);
}

void	init_game(t_game *game)
{
	game->m_width = ft_strlen(game->map[0]);
	game->m_height = get_map_height(game->map);
	get_pos(game->map, &(game->pl_x), &(game->pl_y), 'P');
	game->collectibles = count_collectibles(game->map);
	game->found = 0;
	game->mlx = NULL;
	game->moves = 0;
}
