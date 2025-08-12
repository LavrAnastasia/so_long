/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_functions.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 01:24:24 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 11:48:12 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	clean_gnl_and_close(int fd)
{
	close(fd);
	clean_remainder();
}

void	free_map(char **map)
{
	int	i;

	i = 0;
	if (!map)
		return ;
	while (map[i])
	{
		free(map[i]);
		i++;
	}
	free(map);
}

void	clean_images(t_game *game)
{
	if (game->images->background)
		mlx_delete_image(game->mlx, game->images->background);
	if (game->images->collectible)
		mlx_delete_image(game->mlx, game->images->collectible);
	if (game->images->exit)
		mlx_delete_image(game->mlx, game->images->exit);
	if (game->images->player)
		mlx_delete_image(game->mlx, game->images->player);
	if (game->images->wall)
		mlx_delete_image(game->mlx, game->images->wall);
	if (game->images->player_t)
		mlx_delete_texture(game->images->player_t);
	free(game->images);
}

void	free_game(t_game *game)
{
	if (!game)
		return ;
	free_map(game->map);
	if (game->images)
		clean_images(game);
	if (game->mlx)
	{
		mlx_close_window(game->mlx);
		mlx_terminate(game->mlx);
	}
	free(game);
}

void	on_close(void *param)
{
	free_game((t_game *)param);
}
