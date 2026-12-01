/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_complex.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:48 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:49 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* One stable partition pass on bit `bit` of the ranks: 0 -> b, 1 -> stays
** in a (rotated to the bottom), then everything comes back on top. */
static void	split_bit(t_ctx *c, int bit)
{
	int	left;

	left = c->a.size;
	while (left-- > 0)
	{
		if ((rank_at(&c->a, 0) >> bit) & 1)
			record_move(c, RA);
		else
			record_move(c, PB);
	}
	repeat_move(c, PA, c->b.size);
}

/*
** LSD binary radix sort on ranks 0..n-1. There are B = ceil(log2 n) bits;
** each pass costs n ops (pb or ra per element) + |b| ops (pa), so the total
** is <= B * (n + n) = O(n log n). Passes stop as soon as a is sorted.
*/
void	radix_sort(t_ctx *c)
{
	int	bit;

	bit = 0;
	while (((c->n - 1) >> bit) != 0 && !ascending(&c->a))
	{
		split_bit(c, bit);
		bit++;
	}
}
