/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 17:48:52 by imounjed          #+#    #+#             */
/*   Updated: 2024/06/20 17:56:20 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

int	close_all_handler(t_fractal *fractal)
{
	mlx_destroy_image(fractal->mlx_connection, fractal->image.image_ptr);
	mlx_destroy_window(fractal->mlx_connection, fractal->mlx_window);
	mlx_destroy_display(fractal->mlx_connection);
	free(fractal->mlx_connection);
	exit(0);
}

int	key_handler(int keysim, t_fractal *fractal)
{
	if (keysim == XK_Escape)
		close_all_handler(fractal);
	if (keysim == XK_Left)
		fractal->shift_x -= (fractal->zoom * 0.5);
	if (keysim == XK_Right)
		fractal->shift_x += (fractal->zoom * 0.5);
	if (keysim == XK_Down)
		fractal->shift_y -= (fractal->zoom * 0.5);
	if (keysim == XK_Up)
		fractal->shift_y += (fractal->zoom * 0.5);
	render_fractal(fractal);
	return (0);
}

int	mouse_handler(int button, int x, int y, t_fractal *fractal)
{
	if (button == Button4)
		fractal->zoom *= 0.9;
	if (button == Button5)
		fractal->zoom *= 1.1;
	render_fractal(fractal);
	return (0);
}

void	handlers_wait(t_fractal *fractal)
{
	mlx_key_hook(fractal->mlx_window, key_handler, fractal);
	mlx_mouse_hook(fractal->mlx_window, mouse_handler, fractal);
	mlx_hook(fractal->mlx_window, DestroyNotify, StructureNotifyMask,
		close_all_handler, fractal);
}
