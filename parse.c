/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:16 by aamajjou          #+#    #+#             */
/*   Updated: 2026/04/24 18:29:17 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	my_special_atoi(const char *s, unsigned int *out)
{
	unsigned long	v;
	int				sign;

	if (!s || !*s)
		return (-1);
	sign = 1;
	if (*s == '+')
		s++;
	else if (*s == '-')
	{
		sign = -1;
		s++;
	}
	v = 0;
	while (*s)
	{
		if (*s < '0' || *s > '9')
			return (-1);
		v = (v * 10 + (unsigned long)(*s - '0')) * sign;
		if (v > 2147483647 || v < 0)
			return (-1);
		s++;
	}
	*out = (unsigned int)v;
	return (0);
}

static int	parse_times(char **argv, t_data *out)
{
	unsigned int	v;

	if (my_special_atoi(argv[2], &v) != 0)
		return (-1);
	out->time_to_burnout = (int)v;
	if (my_special_atoi(argv[3], &v) != 0)
		return (-1);
	out->time_to_compile = (int)v;
	if (my_special_atoi(argv[4], &v) != 0)
		return (-1);
	out->time_to_debug = (int)v;
	if (my_special_atoi(argv[5], &v) != 0)
		return (-1);
	out->time_to_refactor = (int)v;
	return (0);
}

static int	parse_mix(char **argv, t_data *out)
{
	unsigned int	v;

	if (my_special_atoi(argv[6], &v) != 0)
		return (-1);
	out->number_of_compiles_required = (int)v;
	if (my_special_atoi(argv[7], &v) != 0)
		return (-1);
	out->dongle_cooldown = (int)v;
	if (!strcmp(argv[8], "fifo"))
		out->scheduler_type = 0;
	else if (!strcmp(argv[8], "edf"))
		out->scheduler_type = 1;
	else
		return (-1);
	return (0);
}

int	parse_args(int argc, char **argv, t_data *out)
{
	unsigned int	v;

	if (argc != 9)
		return (-1);
	if (my_special_atoi(argv[1], &v) != 0 || v == 0)
		return (-1);
	out->number_of_coders = (int)v;
	if (parse_times(argv, out) != 0)
		return (-1);
	if (parse_mix(argv, out) != 0)
		return (-1);
	return (0);
}
