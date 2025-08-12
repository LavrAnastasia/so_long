/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 13:27:26 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 11:50:16 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	check_file_extention(char *filename)
{
	int	len;

	len = ft_strlen(filename);
	if (len <= 4 || ft_strncmp(filename + len - 4, ".ber", 4) != 0)
		exit_with_error("A valid .ber file is required");
}

int	main(int ac, char **av)
{
	t_game	*game;

	if (ac != 2)
		exit_with_error("Invalid amount of inputs");
	check_file_extention(av[1]);
	game = open_and_parse_map(av[1]);
	start_game(game);
	return (0);
}
