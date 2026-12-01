/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   greedy.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:17 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:19 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/*
** a is a rotated sorted sequence whose minimum is at depth pmin: binary
** search the depth of the successor of x (or of the minimum if x is the
** new maximum). Pushing x on top of that element keeps a rotated sorted.
*/
static int	successor(t_stack *a, int pmin, int x)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = a->size;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (rank_at(a, (pmin + mid) % a->size) < x)
			lo = mid + 1;
		else
			hi = mid;
	}
	return ((pmin + lo) % a->size);
}

/*
** Rotations to bring depth ta of a and depth tb of b to the tops:
** mode 0 ra/rb (shared as rr), 1 rra/rrb (shared as rrr), 2 ra+rrb,
** 3 rra+rb. Returns the cheapest count and stores its mode.
*/
static int	turn_cost(t_ctx *c, int ta, int tb, int *mode)
{
	int	v[4];
	int	ua;
	int	ub;
	int	i;

	ua = c->a.size - ta;
	ub = c->b.size - tb;
	v[0] = ta;
	if (tb > ta)
		v[0] = tb;
	v[1] = ua;
	if (ub > ua)
		v[1] = ub;
	v[2] = ta + ub;
	v[3] = ua + tb;
	*mode = 0;
	i = 1;
	while (i < 4)
	{
		if (v[i] < v[*mode])
			*mode = i;
		i++;
	}
	return (v[*mode]);
}

static void	price_insert(t_ctx *c, t_ad *w, int pmin, int tb)
{
	int	ta;
	int	cost;
	int	mode;

	ta = successor(&c->a, pmin, rank_at(&c->b, tb));
	cost = turn_cost(c, ta, tb, &mode);
	if (cost < w->cost)
	{
		w->cost = cost;
		w->ta = ta;
		w->tb = tb;
		w->mode = mode;
	}
}

static void	turn_stacks(t_ctx *c, int x, int y, int mode)
{
	t_op	ra;
	t_op	rb;
	t_op	rr;

	ra = RA;
	rb = RB;
	rr = RR;
	if (mode == 1)
		rr = RRR;
	if (mode == 1 || mode == 3)
		ra = RRA;
	if (mode == 1 || mode == 2)
		rb = RRB;
	while (mode < 2 && x > 0 && y > 0)
	{
		record_move(c, rr);
		x--;
		y--;
	}
	repeat_move(c, ra, x);
	repeat_move(c, rb, y);
	record_move(c, PA);
}

/*
** Insert the b element with the cheapest total rotation cost. A depth d
** from either end of b costs at least d, so the scan stops once d reaches
** the best cost found: usually far fewer than |b| candidates are checked.
*/
void	insert_best(t_ctx *c, t_ad *w)
{
	int	d;
	int	pmin;
	int	x;
	int	y;

	pmin = min_index(&c->a);
	w->cost = 2 * c->n + 2;
	d = 0;
	while (d < w->cost && 2 * d < c->b.size)
	{
		price_insert(c, w, pmin, d);
		price_insert(c, w, pmin, c->b.size - 1 - d);
		d++;
	}
	x = w->ta;
	y = w->tb;
	if (w->mode == 1 || w->mode == 3)
		x = c->a.size - x;
	if (w->mode == 1 || w->mode == 2)
		y = c->b.size - y;
	turn_stacks(c, x, y, w->mode);
}
