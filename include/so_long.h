/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alavrukh <alavrukh@student.hive.fi>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/05 13:27:30 by alavrukh          #+#    #+#             */
/*   Updated: 2025/08/12 20:03:45 by alavrukh         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include "libft.h"
# include <MLX42/MLX42.h>
# include <fcntl.h> // for open
# include <stdbool.h>
# include <stdlib.h> // for malloc/free
# include <unistd.h> //  for close

# define SIZE_PX 64
# define GAME_TITLE "so_long"

typedef struct s_images
{
	mlx_image_t		*background;
	mlx_image_t		*player;
	mlx_image_t		*wall;
	mlx_image_t		*collectible;
	mlx_image_t		*exit;
	mlx_texture_t	*player_t;
}					t_images;

typedef struct s_game
{
	mlx_t			*mlx;
	t_images		*images;
	char			**map;
	int				m_width;
	int				m_height;
	int				pl_x;
	int				pl_y;
	int				collectibles;
	int				found;
	int				moves;

}					t_game;

int					main(int ac, char **av);
void				check_file_extention(char *filename);

void				clean_gnl_and_close(int fd);
void				free_map(char **map);
void				free_game(t_game *game);
void				on_close(void *param);
void				clean_images(t_game *game);

void				exit_with_error(char *message);
void				validation_is_wrong(char *msg, char *line);
void				game_is_wrong(char *msg, t_game *game);

void				start_game(t_game *game);
void				keyboard_hook(mlx_key_data_t button, void *param);
void				move_player(t_game *game, char direction);
void				check_game_state(t_game *game);

int					get_map_height(char **map);
void				get_pos(char **map, int *x, int *y, char obj);
int					count_collectibles(char **map);
char				**copy_map(t_game *game);
mlx_image_t			*init_player_image(t_game *game);

t_game				*open_and_parse_map(char *data);
char				*open_map(char *data);
char				*join_lines(char *s1, char *s2);
void				validate_map(char *read_in_line);
void				init_game(t_game *game);

mlx_image_t			*load_and_resize_image(mlx_t *mlx, char *path);
void				init_images(t_game *game);
void				render_game(t_game *game);
void				render_tile(t_game *game, int x, int y);
void				update_player_pos(t_game *game, bool is_add_move);

bool				is_valid_map(char *line);
bool				check_players_and_col(char *line);
bool				check_num_of_rows(char *line);
bool				check_walls(char *line);
bool				check_wall(char *line, int start, int len, int row);

bool				is_rectangular(char *line);
void				check_path(t_game *game);
void				flood_fill(char **map, int x, int y);

#endif