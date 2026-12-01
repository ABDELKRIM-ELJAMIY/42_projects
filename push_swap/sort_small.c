/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_small.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:39 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:41 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Sorts a stack a of exactly 2 or 3 elements in at most 2 ops:
** max on top -> ra, max in the middle -> rra, then sa if the top is out
** of order. Covers the 6 permutations of 3 (0, 1 or 2 ops). */
void	order_three(t_ctx *c)
{
	int	mx;

	if (c->a.size == 3)
	{
		mx = max_index(&c->a);
		if (mx == 0)
			record_move(c, RA);
		else if (mx == 1)
			record_move(c, RRA);
	}
	if (rank_at(&c->a, 0) > rank_at(&c->a, 1))
		record_move(c, SA);
}

/* n <= 5: push the smallest elements to b (shortest rotation each), sort
** the last 3, push back. Worst cases: n=3 -> 2, n=4 -> 6, n=5 -> 10 ops. */
void	order_small(t_ctx *c)
{
	while (c->a.size > 3)
	{
		lift_rank(c, min_index(&c->a), 0);
		record_move(c, PB);
	}
	order_three(c);
	repeat_move(c, PA, c->b.size);
}
