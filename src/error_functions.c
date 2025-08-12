/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/06 11:28:51 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 11:48:24 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	exit_with_error(char *msg)
{
	ft_putstr_fd("Error\n", 2);
	if (msg && *msg)
		ft_putendl_fd(msg, 2);
	exit(1);
}

void	validation_is_wrong(char *msg, char *line)
{
	if (line)
		free(line);
	exit_with_error(msg);
}

void	game_is_wrong(char *msg, t_game *game)
{
	free_game(game);
	exit_with_error(msg);
}
