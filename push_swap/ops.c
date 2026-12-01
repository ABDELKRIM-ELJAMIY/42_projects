/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap_top(t_stack *s)
{
	int	i;
	int	j;
	int	tmp;

	if (s->size < 2)
		return ;
	i = s->top;
	j = (s->top + 1) % s->cap;
	tmp = s->v[i];
	s->v[i] = s->v[j];
	s->v[j] = tmp;
}

static void	transfer_top(t_stack *dst, t_stack *src)
{
	int	x;

	if (src->size == 0)
		return ;
	x = src->v[src->top];
	src->top = (src->top + 1) % src->cap;
	src->size--;
	dst->top = (dst->top - 1 + dst->cap) % dst->cap;
	dst->v[dst->top] = x;
	dst->size++;
}

/* First element becomes last. */
static void	roll_up(t_stack *s)
{
	if (s->size < 2)
		return ;
	s->v[(s->top + s->size) % s->cap] = s->v[s->top];
	s->top = (s->top + 1) % s->cap;
}

/* Last element becomes first. */
static void	roll_down(t_stack *s)
{
	if (s->size < 2)
		return ;
	s->top = (s->top - 1 + s->cap) % s->cap;
	s->v[s->top] = s->v[(s->top + s->size) % s->cap];
}

void	apply_move(t_ctx *c, t_op o)
{
	if (o == SA || o == SS)
		swap_top(&c->a);
	if (o == SB || o == SS)
		swap_top(&c->b);
	if (o == PA)
		transfer_top(&c->a, &c->b);
	if (o == PB)
		transfer_top(&c->b, &c->a);
	if (o == RA || o == RR)
		roll_up(&c->a);
	if (o == RB || o == RR)
		roll_up(&c->b);
	if (o == RRA || o == RRR)
		roll_down(&c->a);
	if (o == RRB || o == RRR)
		roll_down(&c->b);
}
