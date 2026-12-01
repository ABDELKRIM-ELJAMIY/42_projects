/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_medium.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:51 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:53 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Window width ~ 2 * sqrt(n) (rounded up integer square root). */
static int	band_width(int n)
{
	int	r;

	r = 1;
	while (r * r < n)
		r++;
	return (2 * r);
}

static int	in_band(int v, int lo, int hi)
{
	return (v >= lo && v < hi);
}

/* Push every rank of [lo, hi) to b, scanning a with ra only (one lap of a
** at most). The lower half of the window is sent to b's bottom (rb, or rr
** when a must rotate anyway) so b stays ordered by half-windows. */
static void	send_band(t_ctx *c, int lo, int hi)
{
	int	left;
	int	mid;

	left = hi - lo;
	mid = lo + (hi - lo) / 2;
	while (left > 0)
	{
		if (!in_band(rank_at(&c->a, 0), lo, hi))
		{
			record_move(c, RA);
			continue ;
		}
		record_move(c, PB);
		left--;
		if (rank_at(&c->b, 0) >= mid || c->b.size < 2)
			continue ;
		if (left > 0 && !in_band(rank_at(&c->a, 0), lo, hi))
			record_move(c, RR);
		else
			record_move(c, RB);
	}
}

/* b holds ranks 0..|b|-1: bring the max up (shorter way) and pa it. */
static void	collect_max(t_ctx *c)
{
	while (c->b.size > 0)
	{
		lift_rank(c, max_index(&c->b), 1);
		record_move(c, PA);
	}
}

/*
** Chunk sort. a is cut into k = n / w windows of w ~ 2*sqrt(n) consecutive
** ranks. Pushing a window costs at most one lap of a (<= n ra), so phase 1
** is <= k * n + 2n = O(n sqrt n). In b, half-windows are stacked in order
** (upper halves on top, lower halves at the bottom): the ranks of the
** current window form one cyclic arc of b of length <= w that contains the
** top, so each max is <= w rotations away: phase 2 <= n * (w + 1).
*/
void	chunk_sort(t_ctx *c)
{
	int	w;
	int	lo;
	int	hi;

	w = band_width(c->n);
	lo = 0;
	while (lo < c->n)
	{
		hi = lo + w;
		if (hi > c->n)
			hi = c->n;
		send_band(c, lo, hi);
		lo = hi;
	}
	collect_max(c);
}
