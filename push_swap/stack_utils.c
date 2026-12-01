/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Value at depth i (0 = top). Caller guarantees 0 <= i < size. */
int	rank_at(t_stack *s, int i)
{
	return (s->v[(s->top + i) % s->cap]);
}

/* Ascending from top to bottom (empty and single stacks are sorted). */
int	ascending(t_stack *s)
{
	int	i;

	i = 1;
	while (i < s->size)
	{
		if (rank_at(s, i - 1) > rank_at(s, i))
			return (0);
		i++;
	}
	return (1);
}

int	min_index(t_stack *s)
{
	int	i;
	int	best;

	i = 1;
	best = 0;
	while (i < s->size)
	{
		if (rank_at(s, i) < rank_at(s, best))
			best = i;
		i++;
	}
	return (best);
}

int	max_index(t_stack *s)
{
	int	i;
	int	best;

	i = 1;
	best = 0;
	while (i < s->size)
	{
		if (rank_at(s, i) > rank_at(s, best))
			best = i;
		i++;
	}
	return (best);
}

/* Bring the element at depth pos to the top of a (on_b = 0) or b,
** using whichever rotation direction is shorter. */
void	lift_rank(t_ctx *c, int pos, int on_b)
{
	t_stack	*s;

	s = &c->a;
	if (on_b)
		s = &c->b;
	if (pos <= s->size / 2)
		repeat_move(c, RA + on_b, pos);
	else
		repeat_move(c, RRA + on_b, s->size - pos);
}
