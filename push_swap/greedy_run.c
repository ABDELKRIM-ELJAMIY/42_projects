/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   greedy_run.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:10 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:14 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** Forward scan: ra over kept ranks, pb the others. With split > 0, ranks
** below split are rotated to the bottom of b (rough presort of b); that rb
** is delayed so it merges with the next ra into rr. A trailing rb is
** dropped (b's rotation does not matter). Returns 0 if over the limit.
*/
static int	scan_forward(t_ctx *c, t_ad *w, int left)
{
	int	pend;
	int	x;

	pend = 0;
	while (left > 0)
	{
		if (c->ops.len >= w->limit)
			return (0);
		x = rank_at(&c->a, 0);
		if (w->keep[x] && pend)
			record_move(c, RR);
		else if (w->keep[x])
			record_move(c, RA);
		else if (pend)
			record_move(c, RB);
		pend = (!w->keep[x] && x < w->split);
		if (!w->keep[x])
		{
			record_move(c, PB);
			left--;
		}
	}
	return (1);
}

/* Backward scan: rra, pb if not kept; used when the displaced ranks sit
** near the bottom of a. */
static int	scan_reverse(t_ctx *c, t_ad *w, int left)
{
	while (left > 0)
	{
		if (c->ops.len >= w->limit)
			return (0);
		record_move(c, RRA);
		if (!w->keep[rank_at(&c->a, 0)])
		{
			record_move(c, PB);
			left--;
		}
	}
	return (1);
}

/* 1 if scanning a backward reaches every displaced rank sooner. */
static int	prefer_reverse(t_ctx *c, t_ad *w)
{
	int	first;
	int	last;

	first = 0;
	while (first < c->n && w->keep[c->input[first]])
		first++;
	last = c->n - 1;
	while (last >= 0 && w->keep[c->input[last]])
		last--;
	return (c->n - first < last + 1);
}

/*
** One LIS + greedy-insertion candidate: push the non-LIS ranks to b, insert
** them back one by one at the cheapest place, rotate the minimum to the top.
** Returns 1 only if it finished strictly under w->limit ops. Between two
** limit checks at most n + 2 ops are added, so a buffer of limit + 2n + 8
** never grows (no reallocation while adaptive holds its second buffer).
*/
int	try_insertions(t_ctx *c, t_ad *w)
{
	int	ok;

	reset_stacks(c);
	if (w->split == 0 && prefer_reverse(c, w))
		ok = scan_reverse(c, w, c->n - w->len);
	else
		ok = scan_forward(c, w, c->n - w->len);
	while (ok && c->b.size > 0)
	{
		if (c->ops.len >= w->limit)
			return (0);
		insert_best(c, w);
	}
	if (!ok || c->ops.len >= w->limit)
		return (0);
	lift_rank(c, min_index(&c->a), 0);
	return (c->ops.len < w->limit);
}
