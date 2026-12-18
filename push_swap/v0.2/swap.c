/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 21:11:12 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/18 17:26:14 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	swap(t_node **stack)
{
	t_node	*node1;
	t_node	*node2;

	if (!stack || !*stack || !(*stack)->next)
		return ;
	node1 = *stack;
	node2 = node1->next;
	node1->next = node2->next;
	if (node1->next)
		node1->next->prev = node1;
	node2->next = node1;
	node1->prev = node2;
	node2->prev = NULL;
	*stack = node2;
}

void	sa(t_data *data)
{
	if (!data || !data->stack_a || !data->stack_a->next)
		return ;
	swap(&data->stack_a);
	if (data->bench != 2)
		write(1, "sa\n", 3);
	data->total_count++;
	data->sa_count++;
}

void	sb(t_data *data)
{
	if (!data || !data->stack_b || !data->stack_b->next)
		return ;
	swap(&data->stack_b);
	if (data->bench != 2)
		write(1, "sb\n", 3);
	data->total_count++;
	data->sb_count++;
}

void	ss(t_data *data)
{
	int	swapped;

	if (!data)
		return ;
	swapped = 0;
	if (data->stack_a && data->stack_a->next)
	{
		swap(&data->stack_a);
		swapped = 1;
	}
	if (data->stack_b && data->stack_b->next)
	{
		swap(&data->stack_b);
		swapped = 1;
	}
	if (swapped)
	{
		if (data->bench != 2)
			write(1, "ss\n", 3);
		data->total_count++;
		data->ss_count++;
	}
}
