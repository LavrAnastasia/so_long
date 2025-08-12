/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/08 11:50:12 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 12:04:12 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

bool	is_valid_map(char *line)
{
	int	i;

	i = 0;
	while (line[i])
	{
		if (!ft_strchr("01PCE\n", line[i]))
			return (0);
		i++;
	}
	return (1);
}

bool	check_players_and_col(char *line)
{
	int	player;
	int	collectible;
	int	exit;
	int	i;

	player = 0;
	collectible = 0;
	exit = 0;
	i = 0;
	while (line[i])
	{
		if (line[i] == 'P')
			player++;
		else if (line[i] == 'C')
			collectible++;
		else if (line[i] == 'E')
			exit++;
		i++;
	}
	if (player == 1 && collectible >= 1 && exit == 1)
		return (1);
	return (0);
}

bool	check_num_of_rows(char *line)
{
	int	i;
	int	rows;

	i = 0;
	rows = 0;
	while (line[i])
	{
		if (line[i] == '\n')
			rows++;
		i++;
	}
	if (rows < 2 || rows > 32)
		return (0);
	return (1);
}

bool	check_walls(char *line)
{
	int	i;
	int	start;
	int	len;
	int	row;

	i = 0;
	row = 0;
	while (line[i])
	{
		start = i;
		len = 0;
		while (line[i] != '\n' && line[i] != '\0')
		{
			len++;
			i++;
		}
		if (!check_wall(line, start, len, row))
			return (0);
		if (line[i] == '\n')
			i++;
		row++;
	}
	return (1);
}

bool	check_wall(char *line, int start, int len, int row)
{
	int	i;
	int	is_last_row;

	i = 0;
	is_last_row = (line[start + len] == '\0');
	if (row == 0 || is_last_row)
	{
		while (i < len)
		{
			if (line[start + i] != '1')
				return (0);
			i++;
		}
	}
	else
	{
		if (line[start] != '1' || line[start + len - 1] != '1')
			return (0);
	}
	return (1);
}
