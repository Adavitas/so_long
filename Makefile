# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2025/10/07 14:00:00 by adavitas          #+#    #+#              #
#    Updated: 2025/10/07 16:50:47 by adavitas         ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

OUT = so_long

SRC = src/so_long.c src/map_load.c src/cleanup.c \
	src/map_check.c src/render.c src/player_moves.c src/map_validate.c

OBJS = ${SRC:.c=.o}

CC = cc
RM = rm -f
CFLAGS = -Wall -Wextra -Werror -g
INCLUDE = -I include -I ${MLX_PATH}
MAKE = make -C

LIBFT_PATH = libraries/libft
FT_PRINTF_PATH = libraries/ft_printf
MLX_PATH = libraries/minilibx-linux

LIBFT = -L ${LIBFT_PATH} -lft
FT_PRINTF = -L ${FT_PRINTF_PATH} -lftprintf
MLX	= -L ${MLX_PATH} -lmlx -I ${MLX_PATH} -lXext -lX11 -lm

%.o: %.c
		${CC} ${CFLAGS} ${INCLUDE} -c $< -o $@

$(OUT): ${OBJS}
		${MAKE} ${LIBFT_PATH}
		${MAKE} ${FT_PRINTF_PATH}
		${MAKE} ${MLX_PATH}
		${CC} ${OBJS} ${LIBFT} ${FT_PRINTF} ${MLX} -o ${OUT}
		@echo "✅ $(OUT) built successfully!"
		@echo "📁 Resources: resources/maps/valid/ (8 maps), resources/maps/invalid/ (13 error tests)"
		@echo "🎮 Usage: ./$(OUT) resources/maps/valid/small.ber"

all:	${OUT}

clean:
		${MAKE} ${LIBFT_PATH} clean
		${MAKE} ${FT_PRINTF_PATH} clean
		@if [ -f ${MLX_PATH}/Makefile.gen ]; then \
			${MAKE} ${MLX_PATH} clean; \
		fi
		${RM} ${OBJS}
		@echo "🧹 Cleaned object files"

fclean: clean
		${MAKE} ${LIBFT_PATH} fclean
		${MAKE} ${FT_PRINTF_PATH} fclean
		${RM} ${OUT}
		@echo "🧹 Cleaned executable"

re: fclean all

test: ${OUT}
		@echo "🎮 Running with test map..."
		@./$(OUT) resources/maps/valid/small.ber

maps:
		@echo "📁 Valid maps (resources/maps/valid/):"
		@ls -1 resources/maps/valid/
		@echo ""
		@echo "❌ Invalid maps (resources/maps/invalid/):"
		@ls -1 resources/maps/invalid/

.PHONY: all clean fclean re test maps test-invalid test-size
test-invalid: ${OUT}
	@echo "🧪 Testing all invalid maps..."
	@./test_invalid_maps.sh

test-size: ${OUT}
	@echo "📏 Testing screen size validation..."
	@echo "1. Testing too wide map:"
	@./$(OUT) resources/maps/invalid/error_too_wide.ber || true
	@echo ""
	@echo "2. Testing too tall map:"
	@./$(OUT) resources/maps/invalid/error_too_tall.ber || true
	@echo ""
	@echo "3. Testing too large map:"
	@./$(OUT) resources/maps/invalid/error_too_large.ber || true
