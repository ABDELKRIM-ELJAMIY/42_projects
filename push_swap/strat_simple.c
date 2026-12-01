/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   strat_simple.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:40:58 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:41:01 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

/* Visit eight rank bands from largest to smallest. One full lap keeps
** the survivors in order. Prepend each band by selecting maxima from b. */
void	select_bands(t_ctx *c)
{
	int	band;
	int	left;

	band = 8;
	while (band-- > 0)
	{
		left = c->a.size;
		while (left-- > 0)
		{
			if ((long long)rank_at(&c->a, 0) * 8 / c->n == band)
				record_move(c, PB);
			else
				record_move(c, RA);
		}
		while (c->b.size > 0)
		{
			lift_rank(c, max_index(&c->b), 1);
			record_move(c, PA);
		}
	}
}
