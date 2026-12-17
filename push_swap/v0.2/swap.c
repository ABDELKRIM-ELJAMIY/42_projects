/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 21:11:12 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/12 21:11:12 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
static void swap(t_node **stack)
{
    t_node *node1;
    t_node *node2;
    if(!stack || !*stack || !(*stack)->next)
    return;
    node1 = *stack;
    node2 = node1->next;
    node1->next = node2->next;
    if (node1->next)
    {
        node1->next->prev=node1;
        node2->next=node1;
        node1->prev=node2;
        node2->prev=NULL;
        *stack=node2;
        return;
    }
    void    sa(t_data *s_data)
    {
        if(!s_data->stack_a || !s_data->stack_a->next)
        return;
        swap(&s_data->stack_a);
        write(1, "sa\n", 3);
        s_data->total_cout;
        s_data->sa_count;
    }
}