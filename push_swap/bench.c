/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	show_disorder(t_ctx *c)
{
	long long	hundredths;

	hundredths = 0;
	if (c->pairs > 0)
		hundredths = (c->mistakes * 20000 + c->pairs) / (2 * c->pairs);
	write_text("[bench] disorder: ", 2);
	write_num(hundredths / 100, 2);
	write_text(".", 2);
	if (hundredths % 100 < 10)
		write_text("0", 2);
	write_num(hundredths % 100, 2);
	write_text("%\n", 2);
}

static void	show_count(t_op o, long long n, const char *sep)
{
	write_text(sep, 2);
	write_text(move_name(o), 2);
	write_text(": ", 2);
	write_num(n, 2);
}

static void	show_counts(t_ctx *c)
{
	long long	counts[OP_COUNT];
	int			i;

	zero_bytes(counts, sizeof(counts));
	i = 0;
	while (i < c->ops.len)
	{
		counts[c->ops.buf[i]]++;
		i++;
	}
	write_text("[bench]", 2);
	i = SA;
	while (i < OP_COUNT)
	{
		if (i == RA)
			write_text("\n[bench]", 2);
		show_count(i, counts[i], " ");
		i++;
	}
	write_text("\n", 2);
}

void	report_moves(t_ctx *c)
{
	show_disorder(c);
	write_text("[bench] strategy: ", 2);
	write_text(c->name, 2);
	write_text(" / ", 2);
	write_text(c->cls, 2);
	write_text("\n[bench] total_ops: ", 2);
	write_num(c->ops.len, 2);
	write_text("\n", 2);
	show_counts(c);
}
