/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Returns 1 if s is a known flag (and records it), 0 otherwise.
** Two different strategy selectors are rejected with -1. */
static int	parse_option(t_ctx *c, char *s, int *strat_seen)
{
	t_strat	st;

	if (same_text(s, "--bench"))
	{
		c->bench = 1;
		return (1);
	}
	if (same_text(s, "--simple"))
		st = SIMPLE;
	else if (same_text(s, "--medium"))
		st = MEDIUM;
	else if (same_text(s, "--complex"))
		st = COMPLEX;
	else if (same_text(s, "--adaptive"))
		st = ADAPTIVE;
	else
		return (0);
	if (*strat_seen && c->strat != st)
		return (-1);
	*strat_seen = 1;
	c->strat = st;
	return (1);
}

static int	is_option(char *s)
{
	return (s[0] == '-' && s[1] == '-');
}

/* First pass: handle flags, reject empty arguments, count numbers. */
static int	input_size(t_ctx *c, int argc, char **argv, int allow_flags)
{
	int	i;
	int	n;
	int	words;
	int	strat_seen;

	i = 1;
	n = 0;
	strat_seen = 0;
	while (i < argc)
	{
		if (allow_flags && is_option(argv[i]))
		{
			if (parse_option(c, argv[i], &strat_seen) != 1)
				input_error(c);
		}
		else
		{
			words = token_count(argv[i]);
			if (words == 0)
				input_error(c);
			n += words;
		}
		i++;
	}
	return (n);
}

static int	load_values(int argc, char **argv, int *vals, int allow_flags)
{
	int		i;
	int		k;
	char	*s;

	i = 0;
	k = 0;
	while (++i < argc)
	{
		if (allow_flags && is_option(argv[i]))
			continue ;
		s = argv[i];
		while (*s)
		{
			while (*s && is_blank(*s))
				s++;
			if (*s && !next_int(&s, &vals[k++]))
				return (0);
		}
	}
	return (1);
}

/* Fills c->input with ranks; c->n stays 0 when there are no numbers. */
void	load_args(t_ctx *c, int argc, char **argv, int allow_flags)
{
	int	n;
	int	*vals;

	n = input_size(c, argc, argv, allow_flags);
	if (n == 0)
		return ;
	init_stacks(c, n);
	vals = malloc(sizeof(int) * n);
	if (!vals)
		input_error(c);
	if (!load_values(argc, argv, vals, allow_flags) || !assign_ranks(c, vals))
	{
		free(vals);
		input_error(c);
	}
	free(vals);
}
