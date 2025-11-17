/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 18:05:17 by imounjed          #+#    #+#             */
/*   Updated: 2024/06/20 18:05:40 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"
#include <stdio.h>

double	ft_atod2(const char *str, int from_index)
{
	int		i;
	double	decimal;
	double	power;

	i = from_index;
	power = 1;
	decimal = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		power = power / 10;
		decimal = decimal + (str[i++] - '0') * power;
	}
	return (decimal);
}

double	ft_atod(const char *str)
{
	int		nb;
	int		i;
	int		sign;
	double	decimal;

	nb = 0;
	sign = 1;
	i = 0;
	decimal = 0;
	while (str[i] == ' ' || (str[i] >= '\t' && str[i] <= '\r'))
		i++;
	if (str[i] == '+')
		i++;
	else if (str[i] == '-')
	{
		sign *= -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
		nb = nb * 10 + str[i++] - '0';
	if (str[i++] == '.')
		decimal = ft_atod2(str, i);
	return ((nb + decimal) * sign);
}

int	julia_param_ok(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] == '.')
		return (0);
	while (str[i])
	{
		if (ft_isdigit(str[i]))
			i++;
		else if (str[i++] == '.')
		{
			while (str[i])
			{
				if (ft_isdigit(str[i]))
					i++;
				else
					return (0);
			}
		}
		else
			return (0);
	}
	return (1);
}

void	show_error(void)
{
	ft_putstr_fd("No correct parameters specified\n", 2);
	ft_putstr_fd("Parameters :\n", 2);
	ft_putstr_fd("mandelbrot\n", 2);
	ft_putstr_fd("julia <real> <imaginary>\n", 2);
	ft_putstr_fd("Example : ./fractol julia 0.3 0.5\n", 2);
	exit(1);
}

int	main(int argc, char **argv)
{
	t_fractal	fractal;

	if (argc == 2 && !ft_strcmp("mandelbrot", argv[1]))
	{
		init(&fractal);
		fractal.name = "mandelbrot";
	}
	else if (argc == 4 && !ft_strcmp("julia", argv[1]))
	{
		if (!julia_param_ok(argv[2]) || !julia_param_ok(argv[3]))
			show_error();
		fractal.name = "julia";
		init(&fractal);
		fractal.julia_x = ft_atod(argv[2]);
		fractal.julia_y = ft_atod(argv[3]);
	}
	else
		show_error();
	handlers_wait(&fractal);
	render_fractal(&fractal);
	mlx_loop(fractal.mlx_connection);
	return (0);
}
