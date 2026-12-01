/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	read_sign(char **sp)
{
	if (**sp == '-')
	{
		(*sp)++;
		return (-1);
	}
	if (**sp == '+')
		(*sp)++;
	return (1);
}

/* Parse one integer token at *sp (no leading spaces), advance past it.
** Returns 0 on a malformed token or a value outside the int range. */
int	next_int(char **sp, int *out)
{
	long	val;
	int		sign;
	int		digits;

	sign = read_sign(sp);
	val = 0;
	digits = 0;
	while (**sp >= '0' && **sp <= '9')
	{
		val = val * 10 + (**sp - '0');
		if (val > 2147483648L)
			return (0);
		(*sp)++;
		digits++;
	}
	if (digits == 0 || (**sp && !is_blank(**sp)))
		return (0);
	val *= sign;
	if (val > 2147483647L)
		return (0);
	*out = (int)val;
	return (1);
}

int	token_count(char *s)
{
	int	words;

	words = 0;
	while (*s)
	{
		while (*s && is_blank(*s))
			s++;
		if (*s)
			words++;
		while (*s && !is_blank(*s))
			s++;
	}
	return (words);
}
