SRCS = src/main.c src/render.c src/init.c src/maths.c src/events.c
OBJS = $(SRCS:.c=.o)
NAME = fractol
LIBFT = libft.a
MLX = libmlx.a
INCLUDE =  -I ./include/ -I ./libft/ -I ./minilibx-linux/

all:  $(LIBFT) $(MLX) $(NAME)

$(LIBFT) :
	make -C ./libft
	mv libft/$(LIBFT) ./

$(MLX) :
	make -C ./minilibx-linux
	mv minilibx-linux/$(MLX) ./

$(NAME) : $(OBJS)
	cc -Wall -Werror -Wextra -o $(NAME) $(OBJS) libft.a libmlx.a -lXext -lX11 -lm $(INCLUDE)

%.o : %.c
	cc -c  $< -o $@ $(INCLUDE)

clean :
	make clean -C ./libft
	make clean -C ./minilibx-linux
	rm $(OBJS)

fclean : clean
	rm $(NAME)
	rm $(LIBFT)
	rm $(MLX)

re : fclean all