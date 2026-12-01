/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stddef.h>
# include <unistd.h>
# include <stdlib.h>

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT
}	t_op;

typedef enum e_strat
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX
}	t_strat;

typedef struct s_stack
{
	int	*v;
	int	top;
	int	size;
	int	cap;
}	t_stack;

typedef struct s_ops
{
	unsigned char	*buf;
	int				len;
	int				cap;
}	t_ops;

typedef struct s_sort
{
	int	*val;
	int	*idx;
	int	*tmp;
	int	inv;
}	t_sort;

typedef struct s_ad
{
	t_ops	best;
	int		*seq;
	int		*tail;
	int		*prev;
	int		*keep;
	int		len;
	int		cost;
	int		ta;
	int		tb;
	int		mode;
	int		limit;
	int		split;
	int		won;
}	t_ad;

typedef struct s_ctx
{
	t_strat		strat;
	t_stack		a;
	t_stack		b;
	t_ops		ops;
	int			*input;
	int			n;
	int			bench;
	long long	mistakes;
	long long	pairs;
	const char	*name;
	const char	*cls;
}	t_ctx;

void		zero_bytes(void *p, size_t n);
int			same_text(const char *a, const char *b);
int			is_blank(char ch);
void		write_text(const char *s, int fd);
void		write_num(long long n, int fd);

void		free_stacks(t_ctx *c);
void		input_error(t_ctx *c);
void		init_stacks(t_ctx *c, int n);
void		reset_stacks(t_ctx *c);

int			next_int(char **sp, int *out);
int			token_count(char *s);
void		load_args(t_ctx *c, int argc, char **argv, int allow_flags);

int			assign_ranks(t_ctx *c, int *vals);
int			rank_at(t_stack *s, int i);
int			ascending(t_stack *s);
int			min_index(t_stack *s);
int			max_index(t_stack *s);
void		lift_rank(t_ctx *c, int pos, int on_b);

void		apply_move(t_ctx *c, t_op o);
void		record_move(t_ctx *c, t_op o);
void		repeat_move(t_ctx *c, t_op o, int times);
const char	*move_name(t_op o);
void		write_moves(t_ops *ops, int fd);

void		sort_input(t_ctx *c);
void		order_three(t_ctx *c);
void		order_small(t_ctx *c);
void		select_bands(t_ctx *c);
void		chunk_sort(t_ctx *c);
void		radix_sort(t_ctx *c);

void		insert_best(t_ctx *c, t_ad *w);
int			try_insertions(t_ctx *c, t_ad *w);
void		choose_chain(t_ctx *c, t_ad *w);
void		adaptive_sort(t_ctx *c);

void		report_moves(t_ctx *c);

#endif
