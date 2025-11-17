/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   maths.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: imounjed <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/20 16:21:54 by imounjed          #+#    #+#             */
/*   Updated: 2024/06/20 16:21:56 by imounjed         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "fractol.h"

double	map(double value, double new_min, double new_max, double old_max)
{
	return ((new_max - new_min) * (value) / (old_max) + new_min);
}

t_complex	complex_sum(t_complex z1, t_complex z2)
{
	t_complex	result;

	result.x = z1.x + z2.x;
	result.y = z1.y + z2.y;
	return (result);
}

t_complex	complex_square(t_complex z)
{
	t_complex	result;

	result.x = (z.x * z.x) - (z.y * z.y);
	result.y = 2 * z.x * z.y;
	return (result);
}

double	hypothenuse(t_complex z)
{
	return ((z.x * z.x) + (z.y * z.y));
}

int	ft_strcmp(char *first, char *second)
{
	while (*first && *second == *first)
	{
		first++;
		second++;
	}
	return (*first - *second);
}
