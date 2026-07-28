/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/20 15:14:54 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 17:26:29 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

static int	is_valid_number(const char *s)
{
	int	i;

	if (s == NULL || s[0] == '\0')
		return (0);
	i = 0;
	while (s[i] != '\0')
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	str_to_ll(const char *s, long long *out)
{
	long long	value;
	int			i;

	value = 0;
	i = 0;
	while (s[i] != '\0')
	{
		if (value > (9223372036854775807LL - (s[i] - '0')) / 10)
			return (0);
		value = value * 10 + (s[i] - '0');
		i++;
	}
	*out = value;
	return (1);
}

static int	parse_numeric_arg(const char *s, long long *out, const char *name)
{
	if (!is_valid_number(s))
	{
		fprintf(stderr, "codexion: invalid %s: '%s'\n", name, s);
		return (0);
	}
	if (!str_to_ll(s, out))
	{
		fprintf(stderr, "codexion: %s out of range: '%s'\n", name, s);
		return (0);
	}
	return (1);
}

static int	parse_scheduler(const char *s, int *out)
{
	if (strcmp(s, "fifo") == 0)
	{
		*out = SCHED_FIFO_MODE;
		return (1);
	}
	if (strcmp(s, "edf") == 0)
	{
		*out = SCHED_EDF_MODE;
		return (1);
	}
	fprintf(stderr, "codexion: scheduler must be 'fifo' or 'edf', got '%s'\n", s);
	return (0);
}

int	parse_args(int argc, char **argv, t_config *cfg)
{
	long long	tmp;

	if (argc != 9)
	{
		fprintf(stderr, "usage: %s number_of_coders time_to_burnout "
			"time_to_compile time_to_debug time_to_refactor "
			"number_of_compiles_required dongle_cooldown scheduler\n",
			argv[0]);
		return (0);
	}
	if (!parse_numeric_arg(argv[1], &tmp, "number_of_coders"))
		return (0);
	if (tmp < 1)
	{
		fprintf(stderr, "codexion: number_of_coders must be >= 1\n");
		return (0);
	}
	cfg->number_of_coders = (int)tmp;
	if (!parse_numeric_arg(argv[2], &cfg->time_to_burnout, "time_to_burnout")
		|| !parse_numeric_arg(argv[3], &cfg->time_to_compile, "time_to_compile")
		|| !parse_numeric_arg(argv[4], &cfg->time_to_debug, "time_to_debug")
		|| !parse_numeric_arg(argv[5], &cfg->time_to_refactor, "time_to_refactor"))
		return (0);
	if (!parse_numeric_arg(argv[6], &tmp, "number_of_compiles_required"))
		return (0);
	cfg->number_of_compiles_required = (int)tmp;
	if (!parse_numeric_arg(argv[7], &cfg->dongle_cooldown, "dongle_cooldown"))
		return (0);
	if (!parse_scheduler(argv[8], &cfg->scheduler))
		return (0);
	return (1);
}
