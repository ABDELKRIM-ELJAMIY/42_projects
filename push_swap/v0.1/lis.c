/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lis.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:29 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:32 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* First k in [0, len) with seq[tail[k]] >= x (patience binary search). */
static int	find_tail(t_ad *w, int len, int x)
{
	int	lo;
	int	hi;
	int	mid;

	lo = 0;
	hi = len;
	while (lo < hi)
	{
		mid = (lo + hi) / 2;
		if (w->seq[w->tail[mid]] < x)
			lo = mid + 1;
		else
			hi = mid;
	}
	return (lo);
}

/* LIS length of the input read circularly from start s, O(n log n). */
static int	build_chain(t_ad *w, int *in, int n, int s)
{
	int	i;
	int	k;
	int	len;

	i = 0;
	len = 0;
	while (i < n)
	{
		w->seq[i] = in[(s + i) % n];
		k = find_tail(w, len, w->seq[i]);
		w->prev[i] = -1;
		if (k > 0)
			w->prev[i] = w->tail[k - 1];
		w->tail[k] = i;
		if (k == len)
			len++;
		i++;
	}
	return (len);
}

static void	mark_chain(t_ad *w, int n, int len)
{
	int	i;

	i = 0;
	while (i < n)
		w->keep[i++] = 0;
	i = w->tail[len - 1];
	while (i >= 0)
	{
		w->keep[w->seq[i]] = 1;
		i = w->prev[i];
	}
}

static void	test_start(t_ctx *c, t_ad *w, int s)
{
	int	len;

	len = build_chain(w, c->input, c->n, s);
	if (len > w->len)
	{
		w->len = len;
		mark_chain(w, c->n, len);
	}
}

/*
** Longest increasing subsequence of a read circularly: the kept ranks form
** a rotated sorted sequence, whatever the start. The start at the minimum
** is tried first (it gives len = n when a is already a rotated sort).
** shortcut: at most ~512 starts (O(512 n log n) CPU), all of them up to
** n = 512; raise the cap only if circular LIS quality matters for big n.
*/
void	choose_chain(t_ctx *c, t_ad *w)
{
	int	s;
	int	step;

	w->len = 0;
	s = 0;
	while (c->input[s] != 0)
		s++;
	test_start(c, w, s);
	step = 1 + c->n / 512;
	s = 0;
	while (s < c->n)
	{
		test_start(c, w, s);
		s += step;
	}
}
