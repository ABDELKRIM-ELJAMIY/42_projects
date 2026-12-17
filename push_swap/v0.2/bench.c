/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bench.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:09:13 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/17 15:09:38 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	print_disorder(double disorder)
{
	int	val;
	int	val_int;
	int	val_dec;

	val = (int)(disorder * 10000 + 0.5);
	val_int = val / 100;
	val_dec = val % 100;
	ft_putstr_fd("[bench] disorder: ", 2);
	ft_putnbr_fd(val_int, 2);
	write(2, ".", 1);
	if (val_dec < 10)
		write(2, "0", 1);
	ft_putnbr_fd(val_dec, 2);
	write(2, "%\n", 2);
}

static void	print_strategy(t_data *s_data)
{
	ft_putstr_fd("[bench] strategy: ", 2);
	if (s_data->strategy == SIMPLE)
		ft_putstr_fd("Simple / O(n²)\n", 2);
	else if (s_data->strategy == MEDIUM)
		ft_putstr_fd("Medium / O(n√n)\n", 2);
	else if (s_data->strategy == COMPLEX)
		ft_putstr_fd("Complex / O(n log n)\n", 2);
	else if (s_data->strategy == ADAPTIVE)
	{
		ft_putstr_fd("Adaptive ", 2);
		if (s_data->disorder < 0.2)
			ft_putstr_fd("/ O(n²)\n", 2);
		else if (s_data->disorder < 0.5)
			ft_putstr_fd("/ O(n√n)\n", 2);
		else
			ft_putstr_fd("/ O(n log n)\n", 2);
	}
}

static void	print_metric(char *label, int count)
{
	ft_putstr_fd(label, 2);
	ft_putnbr_fd(count, 2);
}

static void	print_ops(t_data *s_data)
{
	ft_putstr_fd("[bench]", 2);
	print_metric(" sa: ", s_data->sa_count);
	print_metric(" sb: ", s_data->sb_count);
	print_metric(" ss: ", s_data->ss_count);
	print_metric(" pa: ", s_data->pa_count);
	print_metric(" pb: ", s_data->pb_count);
	write(2, "\n", 1);
	ft_putstr_fd("[bench]", 2);
	print_metric(" ra: ", s_data->ra_count);
	print_metric(" rb: ", s_data->rb_count);
	print_metric(" rr: ", s_data->rr_count);
	print_metric(" rra: ", s_data->rra_count);
	print_metric(" rrb: ", s_data->rrb_count);
	print_metric(" rrr: ", s_data->rrr_count);
	write(2, "\n", 1);
}

void	bench(t_data *s_data)
{
	if (!s_data)
		return ;
	if (s_data->bench == 2)
	{
		ft_putnbr_fd(s_data->total_count, 2);
		write(2, "\n", 1);
		return ;
	}
	print_disorder(s_data->disorder);
	print_strategy(s_data);
	print_metric("[bench] total_ops: ", s_data->total_count);
	write(2, "\n", 1);
	print_ops(s_data);
}
