/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validation_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alcacere <alcacere@student.42madrid.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/31 21:47:11 by alcacere          #+#    #+#             */
/*   Updated: 2026/01/31 21:47:13 by alcacere         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "philo.h"

static int		ft_isblanc(char c)
{
	return (c == ' ' || (c >= 7 && c <= 13));
}

static int		ft_isdigit(char c)
{
	return (c >= '0' && c <= '9');
}

long	ft_atol(const char *str)
{
	long	result;
	int		sign;

	result = 0;
	sign = 1;
	while (ft_isblanc(*str))
		str++;
	if (*str == '+' || *str == '-')
	{
		if (*str == '-')
			return (-1);
		str++;
	}
	while (*str && ft_isdigit(*str))
	{
		result = result * 10 + (*str - '0');
		if (result >= INT_MAX)
			return (-1);
		str++;
	}
	if (*str != '\0')
		return (-1);
	return (result * sign);
}
