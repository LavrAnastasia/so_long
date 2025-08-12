/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_init_helpers.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 21:55:31 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 11:48:50 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

int	get_map_height(char **map)
{
	int	i;

	i = 0;
	while (map[i])
		i++;
	return (i);
}

void	get_pos(char **map, int *x, int *y, char obj)
{
	int	tmp_x;
	int	tmp_y;

	tmp_y = 0;
	while (map[tmp_y])
	{
		tmp_x = 0;
		while (map[tmp_y][tmp_x])
		{
			if (map[tmp_y][tmp_x] == obj)
			{
				*x = tmp_x;
				*y = tmp_y;
				return ;
			}
			tmp_x++;
		}
		tmp_y++;
	}
	return ;
}

int	count_collectibles(char **map)
{
	int	x;
	int	y;
	int	count;

	y = 0;
	count = 0;
	while (map[y])
	{
		x = 0;
		while (map[y][x])
		{
			if (map[y][x] == 'C')
				count++;
			x++;
		}
		y++;
	}
	return (count);
}

char	**copy_map(t_game *game)
{
	int		i;
	char	**new_map;

	i = 0;
	new_map = malloc(sizeof(char *) * (game->m_height + 1));
	if (new_map == NULL)
		return (NULL);
	while (i < game->m_height)
	{
		new_map[i] = ft_strdup(game->map[i]);
		if (new_map[i] == NULL)
		{
			free_map(new_map);
			return (NULL);
		}
		i++;
	}
	new_map[i] = NULL;
	return (new_map);
}

mlx_image_t	*init_player_image(t_game *game)
{
	mlx_image_t		*image;
	mlx_texture_t	*texture;

	texture = mlx_load_png("./textures/player.png");
	if (!texture)
		return (NULL);
	game->images->player_t = texture;
	image = mlx_texture_to_image(game->mlx, texture);
	mlx_delete_texture(texture);
	if (!image)
		return (NULL);
	if (!mlx_resize_image(image, SIZE_PX, SIZE_PX))
	{
		mlx_delete_image(game->mlx, image);
		return (NULL);
	}
	return (image);
}
