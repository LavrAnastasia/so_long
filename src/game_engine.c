/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game_engine.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/10 23:05:21 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 12:25:52 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	start_game(t_game *game)
{
	mlx_set_setting(MLX_STRETCH_IMAGE, true);
	game->mlx = mlx_init(game->m_width * SIZE_PX, game->m_height * SIZE_PX,
			GAME_TITLE, true);
	if (!game->mlx)
		game_is_wrong("Error during game window init", game);
	init_images(game);
	render_game(game);
	mlx_key_hook(game->mlx, keyboard_hook, game);
	mlx_close_hook(game->mlx, on_close, game);
	mlx_loop(game->mlx);
}

void	keyboard_hook(mlx_key_data_t button, void *param)
{
	t_game	*game;

	game = (t_game *)param;
	if (button.key == MLX_KEY_D && button.action == MLX_PRESS)
		move_player(game, 'r');
	else if (button.key == MLX_KEY_A && button.action == MLX_PRESS)
		move_player(game, 'l');
	else if (button.key == MLX_KEY_W && button.action == MLX_PRESS)
		move_player(game, 'u');
	else if (button.key == MLX_KEY_S && button.action == MLX_PRESS)
		move_player(game, 'd');
	else if (button.key == MLX_KEY_ESCAPE && button.action == MLX_PRESS)
		mlx_close_window(game->mlx);
}

void	move_player(t_game *game, char direction)
{
	if (direction == 'r' && game->map[game->pl_y][game->pl_x + 1] != '1')
	{
		game->pl_x++;
		update_player_pos(game, 1);
	}
	else if (direction == 'l' && game->map[game->pl_y][game->pl_x - 1] != '1')
	{
		game->pl_x--;
		update_player_pos(game, 1);
	}
	else if (direction == 'u' && game->map[game->pl_y - 1][game->pl_x] != '1')
	{
		game->pl_y--;
		update_player_pos(game, 1);
	}
	else if (direction == 'd' && game->map[game->pl_y + 1][game->pl_x] != '1')
	{
		game->pl_y++;
		update_player_pos(game, 1);
	}
	check_game_state(game);
}

void	check_game_state(t_game *game)
{
	int	res;

	res = 0;
	if (game->map[game->pl_y][game->pl_x] == 'C')
	{
		res = mlx_image_to_window(game->mlx, game->images->background,
				game->pl_x * SIZE_PX, game->pl_y * SIZE_PX);
		if (res < 0)
			game_is_wrong("Background redraw failure", game);
		update_player_pos(game, 0);
		game->found++;
		game->map[game->pl_y][game->pl_x] = '0';
	}
	if (game->map[game->pl_y][game->pl_x] == 'E')
	{
		if (game->collectibles == game->found)
		{
			ft_printf("Congratulations! Treasures are collected in %d moves!\n",
				game->moves);
			mlx_close_window(game->mlx);
			exit(0);
		}
		else
			ft_printf("There is still something to collect!\n");
	}
}
