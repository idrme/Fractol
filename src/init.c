/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 17:48:59 by imounjed          #+#    #+#             */
/*   Updated: 2024/06/20 17:58:37 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

void	fractal_default_values(t_fractal *fractal)
{
	fractal->min_hypothenuse = 4.0;
	fractal->zoom = 1.0;
	fractal->shift_x = 0.0;
	fractal->shift_y = 0.0;
}

void	free_error_image(t_fractal *fractal)
{
	mlx_destroy_display(fractal->mlx_connection);
	mlx_destroy_window(fractal->mlx_connection, fractal->mlx_window);
	free(fractal->mlx_connection);
	ft_putstr_fd("Malloc problem", 2);
	exit(1);
}

void	init(t_fractal *fractal)
{
	fractal->mlx_connection = mlx_init();
	if (!fractal->mlx_connection)
	{
		ft_putstr_fd("Malloc problem", 2);
		exit(1);
	}
	fractal->mlx_window = mlx_new_window(fractal->mlx_connection, WINDOW_WIDTH,
			WINDOW_HEIGHT, "Fractol 42");
	if (!fractal->mlx_window)
	{
		mlx_destroy_display(fractal->mlx_connection);
		free(fractal->mlx_connection);
		ft_putstr_fd("Malloc problem", 2);
		exit(1);
	}
	fractal->image.image_ptr = mlx_new_image(fractal->mlx_connection,
			WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!fractal->image.image_ptr)
	{
		free_error_image(fractal);
	}
	fractal->image.pixel_ptr = mlx_get_data_addr(fractal->image.image_ptr,
			&fractal->image.bpp, &fractal->image.line_len,
			&fractal->image.endian);
	fractal_default_values(fractal);
}
