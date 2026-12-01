/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   output.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	grow_log(t_ctx *c)
{
	unsigned char	*nbuf;
	int				i;

	nbuf = malloc(c->ops.cap * 2);
	if (!nbuf)
		input_error(c);
	i = 0;
	while (i < c->ops.len)
	{
		nbuf[i] = c->ops.buf[i];
		i++;
	}
	free(c->ops.buf);
	c->ops.buf = nbuf;
	c->ops.cap *= 2;
}

/* Apply an operation to the stacks and record it (nothing is printed yet). */
void	record_move(t_ctx *c, t_op o)
{
	if (c->ops.len == c->ops.cap)
		grow_log(c);
	apply_move(c, o);
	c->ops.buf[c->ops.len++] = (unsigned char)o;
}

void	repeat_move(t_ctx *c, t_op o, int times)
{
	while (times-- > 0)
		record_move(c, o);
}

const char	*move_name(t_op o)
{
	const char	*names;

	names = "sa\0\0sb\0\0ss\0\0pa\0\0pb\0\0ra\0\0rb\0\0rr\0\0rra\0rrb\0rrr\0";
	return (names + 4 * o);
}

void	write_moves(t_ops *ops, int fd)
{
	char		buf[4096];
	int			len;
	int			i;
	const char	*name;

	len = 0;
	i = 0;
	while (i < ops->len)
	{
		if (len > 4090)
		{
			write(fd, buf, len);
			len = 0;
		}
		name = move_name(ops->buf[i++]);
		while (*name)
			buf[len++] = *name++;
		buf[len++] = '\n';
	}
	if (len > 0)
		write(fd, buf, len);
}
