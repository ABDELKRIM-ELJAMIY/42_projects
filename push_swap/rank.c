/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rank.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Merge step; every time a right-half element jumps ahead of the
** (mid - i) remaining left elements, those are inverted pairs. */
static void	merge_runs(t_sort *s, int lo, int mid, int hi)
{
	int	i;
	int	j;
	int	k;

	i = lo;
	j = mid;
	k = lo;
	while (i < mid || j < hi)
	{
		if (j >= hi || (i < mid && s->val[s->idx[i]] <= s->val[s->idx[j]]))
			s->tmp[k++] = s->idx[i++];
		else
		{
			s->inv += mid - i;
			s->tmp[k++] = s->idx[j++];
		}
	}
	while (lo < hi)
	{
		s->idx[lo] = s->tmp[lo];
		lo++;
	}
}

static void	sort_ranks(t_sort *s, int lo, int hi)
{
	int	mid;

	if (hi - lo < 2)
		return ;
	mid = lo + (hi - lo) / 2;
	sort_ranks(s, lo, mid);
	sort_ranks(s, mid, hi);
	merge_runs(s, lo, mid, hi);
}

static int	rank_error(t_sort *s)
{
	free(s->idx);
	free(s->tmp);
	return (0);
}

/* O(n log n): sorts positions by value, counting inversions (= disorder
** mistakes), detects duplicates, and replaces values by ranks 0..n-1.
** Returns 0 on duplicate or allocation failure. */
int	assign_ranks(t_ctx *c, int *vals)
{
	t_sort	s;
	int		k;

	s.val = vals;
	s.inv = 0;
	s.idx = malloc(sizeof(int) * c->n);
	s.tmp = malloc(sizeof(int) * c->n);
	if (!s.idx || !s.tmp)
		return (rank_error(&s));
	k = -1;
	while (++k < c->n)
		s.idx[k] = k;
	sort_ranks(&s, 0, c->n);
	k = -1;
	while (++k < c->n)
	{
		if (k > 0 && vals[s.idx[k]] == vals[s.idx[k - 1]])
			return (rank_error(&s));
		c->input[s.idx[k]] = k;
	}
	c->mistakes = s.inv;
	rank_error(&s);
	return (1);
}
