/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 17:49:11 by imounjed          #+#    #+#             */
/*   Updated: 2024/06/20 18:07:28 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	put_pixel(int x, int y, t_image image, int color)
{
	int	offset;

	offset = (image.line_len * y) + (image.bpp / 8) * x;
	*(unsigned int *)(image.pixel_ptr + offset) = color;
}

void	set_c(t_complex *z, t_complex *c, t_fractal *fractal)
{
	if (ft_strcmp(fractal->name, "julia") == 0)
	{
		c->x = fractal->julia_x;
		c->y = fractal->julia_y;
	}
	else
	{
		c->x = z->x;
		c->y = z->y;
	}
}

void	handle_pixel(int x, int y, t_fractal *fractal)
{
	t_complex	z;
	t_complex	c;
	int			i;
	int			color;

	i = 0;
	z.x = map(x, -2, 2, WINDOW_WIDTH) * fractal->zoom + fractal->shift_x;
	z.y = map(y, 2, -2, WINDOW_HEIGHT) * fractal->zoom + fractal->shift_y;
	set_c(&z, &c, fractal);
	while (i < MAX_ITERATIONS)
	{
		z = complex_sum((complex_square(z)), c);
		if (hypothenuse(z) > fractal->min_hypothenuse)
		{
			color = map(i, LAVA_RED, PSYCHEDELIC_PURPLE, MAX_ITERATIONS);
			put_pixel(x, y, fractal->image, color);
			return ;
		}
		i++;
	}
	put_pixel(x, y, fractal->image, BLACK);
}

void	render_fractal(t_fractal *fractal)
{
	int	x;
	int	y;

	y = 0;
	while (y < WINDOW_HEIGHT)
	{
		x = 0;
		while (x < WINDOW_WIDTH)
		{
			handle_pixel(x, y, fractal);
			x++;
		}
		y++;
	}
	mlx_put_image_to_window(fractal->mlx_connection, fractal->mlx_window,
		fractal->image.image_ptr, 0, 0);
}
