/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ctx.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_stacks(t_ctx *c)
{
	free(c->input);
	free(c->a.v);
	free(c->b.v);
	free(c->ops.buf);
	c->input = NULL;
	c->a.v = NULL;
	c->b.v = NULL;
	c->ops.buf = NULL;
}

void	input_error(t_ctx *c)
{
	free_stacks(c);
	write(2, "Error\n", 6);
	exit(1);
}

void	init_stacks(t_ctx *c, int n)
{
	c->n = n;
	c->input = malloc(sizeof(int) * n);
	c->a.v = malloc(sizeof(int) * n);
	c->b.v = malloc(sizeof(int) * n);
	c->ops.cap = 1024;
	c->ops.buf = malloc(c->ops.cap);
	if (!c->input || !c->a.v || !c->b.v || !c->ops.buf)
		input_error(c);
	c->a.cap = n;
	c->b.cap = n;
	c->pairs = (long long)n * (n - 1) / 2;
}

/* Restore the initial stack a, empty b, forget recorded ops. */
void	reset_stacks(t_ctx *c)
{
	int	i;

	i = 0;
	while (i < c->n)
	{
		c->a.v[i] = c->input[i];
		i++;
	}
	c->a.top = 0;
	c->a.size = c->n;
	c->b.top = 0;
	c->b.size = 0;
	c->ops.len = 0;
}
