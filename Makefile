NAME := so_long

CC := cc
CFLAGS := -Wall -Wextra -Werror

SRC_DIR := src
OBJ_DIR := obj
INC_DIR := include

LIBFT_DIR := ./libft
LIBFT := $(LIBFT_DIR)/libft.a

MLX42_DIR := ./MLX42
MLX42_LIB := $(MLX42_DIR)/build/libmlx42.a
MLX_LIBS := $(MLX42_LIB) -ldl -lglfw -pthread -lm

INCLUDE_FLAGS := -I $(INC_DIR) -I $(LIBFT_DIR) -I . -I $(MLX42_DIR)/include

SRCS := \
	main.c \
	error_functions.c \
	game_init_helpers.c \
	parse_map.c \
	validate_map.c \
	validate_map2.c \
	game_engine.c \
	clean_functions.c \
	render_game.c

OBJ := $(addprefix $(OBJ_DIR)/,$(SRCS:.c=.o))

HDR := $(wildcard $(INC_DIR)/so_long.h so_long.h) $(wildcard $(LIBFT_DIR)/libft.h)

.PHONY: all clean fclean re libft mlx

all: $(NAME)

$(NAME): $(OBJ) $(LIBFT)
	$(CC) $(CFLAGS) $(OBJ) -L $(LIBFT_DIR) -lft $(MLX_LIBS) -o $(NAME)

$(LIBFT):
	$(MAKE) -C $(LIBFT_DIR)

mlx: $(MLX42_LIB)

$(MLX42_DIR):
	git clone https://github.com/codam-coding-college/MLX42.git $(MLX42_DIR)

$(MLX42_LIB): | $(MLX42_DIR)
	cmake -S $(MLX42_DIR) -B $(MLX42_DIR)/build
	$(MAKE) -C $(MLX42_DIR)/build -j4

$(OBJ_DIR)/%.o: $(SRC_DIR)/%.c $(HDR)
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) $(INCLUDE_FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ_DIR)
	$(MAKE) -C $(LIBFT_DIR) clean


fclean: clean
	rm -f $(NAME)
	$(MAKE) -C $(LIBFT_DIR) fclean

re: fclean all
