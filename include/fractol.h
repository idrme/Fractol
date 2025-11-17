/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fractol.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 16:03:58 by imounjed          #+#    #+#             */
/*   Updated: 2024/06/20 17:54:14 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FRACTOL_H
# define FRACTOL_H

# include "libft.h"
# include <X11/X.h>
# include <X11/keysym.h>
# include <mlx.h>
# include <stdio.h>

# define WINDOW_WIDTH 600
# define WINDOW_HEIGHT 600
# define BLACK 0x000000
# define PSYCHEDELIC_PURPLE 0x660066
# define LAVA_RED 0xFF3300
# define MAX_ITERATIONS 50

typedef struct s_image
{
	void	*image_ptr;
	char	*pixel_ptr;
	int		bpp;
	int		line_len;
	int		endian;
}			t_image;

typedef struct s_complex
{
	double	x;
	double	y;
}			t_complex;

typedef struct s_fractal
{
	char	*name;
	void	*mlx_connection;
	void	*mlx_window;
	t_image	image;
	double	min_hypothenuse;
	double	shift_x;
	double	shift_y;
	double	zoom;
	double	julia_x;
	double	julia_y;

}			t_fractal;

void		render_fractal(t_fractal *fractal);
void		fractal_default_values(t_fractal *fractal);
void		init(t_fractal *fractal);

t_complex	complex_sum(t_complex z1, t_complex z2);
double		map(double value, double new_min, double new_max, double old_max);
t_complex	complex_square(t_complex z);
double		hypothenuse(t_complex z);
int			ft_strcmp(char *first, char *second);

int			close_all_handler(t_fractal *fractal);
void		handlers_wait(t_fractal *fractal);
#endif
