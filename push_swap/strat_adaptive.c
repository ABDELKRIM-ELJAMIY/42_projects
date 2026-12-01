/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_adaptive.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:45 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:46 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* One lap repairs disjoint neighboring inversions in at most 3n/2 moves. */
static int	repair_neighbors(t_ctx *c)
{
	int	i;

	i = 0;
	while (i < c->n)
	{
		if (rank_at(&c->a, 0) != i)
		{
			if (rank_at(&c->a, 1) != i || rank_at(&c->a, 0) != i + 1)
				return (0);
			record_move(c, SA);
		}
		record_move(c, RA);
		i++;
	}
	return (1);
}

static void	run_baseline(t_ctx *c)
{
	reset_stacks(c);
	if (5 * c->mistakes < c->pairs && repair_neighbors(c))
	{
		c->name = "Adaptive (low disorder: neighbor repair)";
		return ;
	}
	reset_stacks(c);
	if (5 * c->mistakes >= c->pairs && 2 * c->mistakes < c->pairs)
		chunk_sort(c);
	else
	{
		if (5 * c->mistakes < c->pairs)
			c->name = "Adaptive (low disorder: radix)";
		radix_sort(c);
	}
}

/*
** Work buffers. Both op buffers get room for limit + 2n + 8 ops, which a
** bounded candidates never exceed, so the log never grows
** while two buffers are alive. On failure everything is freed, then Error.
*/
static void	init_trials(t_ctx *c, t_ad *w)
{
	unsigned char	*buf;

	w->won = 0;
	w->best.cap = w->limit + 2 * c->n + 8;
	w->best.len = 0;
	w->seq = malloc(sizeof(int) * 4 * c->n);
	w->best.buf = malloc(w->best.cap);
	buf = malloc(w->best.cap);
	if (!w->seq || !w->best.buf || !buf)
	{
		free(w->seq);
		free(w->best.buf);
		free(buf);
		input_error(c);
	}
	free(c->ops.buf);
	c->ops.buf = buf;
	c->ops.cap = w->best.cap;
	c->ops.len = 0;
	w->tail = w->seq + c->n;
	w->prev = w->seq + 2 * c->n;
	w->keep = w->seq + 3 * c->n;
}

/* Run one candidate; if it beats the limit, its buffer becomes best. */
static void	test_pivot(t_ctx *c, t_ad *w, int split)
{
	t_ops	tmp;

	w->split = split;
	if (!try_insertions(c, w))
		return ;
	tmp = w->best;
	w->best = c->ops;
	c->ops = tmp;
	w->limit = w->best.len;
	w->won = 1;
	if (5 * c->mistakes < c->pairs)
		c->name = "Adaptive (low disorder: LIS insertion)";
	else if (2 * c->mistakes < c->pairs)
		c->name = "Adaptive (medium disorder: LIS insertion)";
	else
		c->name = "Adaptive (high disorder: LIS insertion)";
}

/*
** Best-of: the guaranteed method first fixes the op budget, then LIS +
** greedy insertion candidates (b not presorted, then presorted around 20%
** .. 80% of the ranks) try to beat it. The output is the shortest list, so
** it is never longer than the guaranteed bound. Guaranteed methods are
** deterministic: if no candidate wins, the guaranteed one is replayed.
*/
void	adaptive_sort(t_ctx *c)
{
	t_ad	w;
	int		k;

	run_baseline(c);
	w.limit = c->ops.len;
	init_trials(c, &w);
	choose_chain(c, &w);
	test_pivot(c, &w, 0);
	k = 2;
	while (k <= 8)
	{
		test_pivot(c, &w, c->n * k / 10);
		k++;
	}
	free(w.seq);
	if (w.won)
	{
		free(c->ops.buf);
		c->ops = w.best;
		return ;
	}
	free(w.best.buf);
	run_baseline(c);
}
