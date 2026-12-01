/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dispatch.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:39:57 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:40:05 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* disorder < 0.2  <=>  5 * mistakes < pairs (exact integer comparison). */
static void	name_regime(t_ctx *c)
{
	if (!c->pairs || 5 * c->mistakes < c->pairs)
	{
		c->name = "Adaptive (low disorder: neighbor repair / LIS / radix)";
		c->cls = "O(n) target (bounded displacement), O(n log n) cap";
	}
	else if (2 * c->mistakes < c->pairs)
	{
		c->name = "Adaptive (medium disorder: chunk-bounded)";
		c->cls = "O(n\xe2\x88\x9an)";
	}
	else
	{
		c->name = "Adaptive (high disorder: radix-bounded)";
		c->cls = "O(n log n)";
	}
}

static void	name_method(t_ctx *c)
{
	if (c->strat == SIMPLE)
	{
		c->name = "Simple (selection in eight bands)";
		c->cls = "O(n\xc2\xb2)";
	}
	else if (c->strat == MEDIUM)
	{
		c->name = "Medium (chunk sort)";
		c->cls = "O(n\xe2\x88\x9an)";
	}
	else if (c->strat == COMPLEX)
	{
		c->name = "Complex (LSD radix sort)";
		c->cls = "O(n log n)";
	}
	else
		name_regime(c);
}

/* Leaves the final operation list in c->ops. */
void	sort_input(t_ctx *c)
{
	name_method(c);
	reset_stacks(c);
	if (ascending(&c->a))
	{
		if (c->strat == ADAPTIVE)
		{
			c->name = "Adaptive (already sorted, low disorder)";
			c->cls = "O(1) moves";
		}
		return ;
	}
	if (c->n <= 5 && c->strat == ADAPTIVE)
	{
		c->name = "Adaptive (small sort)";
		c->cls = "O(1) for n <= 5";
		order_small(c);
	}
	else if (c->strat == SIMPLE)
		select_bands(c);
	else if (c->strat == MEDIUM)
		chunk_sort(c);
	else if (c->strat == COMPLEX)
		radix_sort(c);
	else
		adaptive_sort(c);
}
