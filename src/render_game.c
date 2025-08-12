/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_game.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/11 01:37:39 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 13:20:10 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

mlx_image_t	*load_and_resize_image(mlx_t *mlx, char *path)
{
	mlx_image_t		*image;
	mlx_texture_t	*texture;

	texture = mlx_load_png(path);
	if (!texture)
		return (NULL);
	image = mlx_texture_to_image(mlx, texture);
	mlx_delete_texture(texture);
	if (!image)
		return (NULL);
	if (!mlx_resize_image(image, SIZE_PX, SIZE_PX))
	{
		mlx_delete_image(mlx, image);
		return (NULL);
	}
	return (image);
}

void	init_images(t_game *game)
{
	game->images = malloc(sizeof(t_images));
	if (!game->images)
		exit_with_error("Game images malloc failure");
	game->images->background = load_and_resize_image(game->mlx,
			"./textures/background.png");
	game->images->collectible = load_and_resize_image(game->mlx,
			"./textures/collectible.png");
	game->images->exit = load_and_resize_image(game->mlx,
			"./textures/exit.png");
	game->images->player = init_player_image(game);
	game->images->wall = load_and_resize_image(game->mlx,
			"./textures/walls.png");
	if (!game->images->background || !game->images->collectible
		|| !game->images->exit || !game->images->player || !game->images->wall)
		game_is_wrong("Images loading failure", game);
}

void	render_game(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->m_height)
	{
		x = 0;
		while (x < game->m_width)
		{
			render_tile(game, x, y);
			x++;
		}
		y++;
	}
}

void	render_tile(t_game *game, int x, int y)
{
	if (mlx_image_to_window(game->mlx, game->images->background, x * SIZE_PX, y
			* SIZE_PX) < 0)
		game_is_wrong("Failed to draw background", game);
	if (game->map[y][x] == '1')
		mlx_image_to_window(game->mlx, game->images->wall, x * SIZE_PX, y
			* SIZE_PX);
	else if (game->map[y][x] == 'E')
		mlx_image_to_window(game->mlx, game->images->exit, x * SIZE_PX, y
			* SIZE_PX);
	else if (game->map[y][x] == 'C')
		mlx_image_to_window(game->mlx, game->images->collectible, x * SIZE_PX, y
			* SIZE_PX);
	else if (game->map[y][x] == 'P')
		mlx_image_to_window(game->mlx, game->images->player, x * SIZE_PX, y
			* SIZE_PX);
}

void	update_player_pos(t_game *game, bool is_add_move)
{
	int	res;

	res = 0;
	if (game->images->player)
		mlx_delete_image(game->mlx, game->images->player);
	game->images->player = init_player_image(game);
	if (!game->images->player)
		game_is_wrong("Player image update failure", game);
	res = mlx_image_to_window(game->mlx, game->images->player, game->pl_x
			* SIZE_PX, game->pl_y * SIZE_PX);
	if (res < 0)
		game_is_wrong("Player redraw failure", game);
	if (is_add_move)
	{
		game->moves++;
		if (game->moves < 0)
			game_is_wrong("Moves counter overload", game);
		ft_printf("Moves number: %d\n", game->moves);
	}
}
