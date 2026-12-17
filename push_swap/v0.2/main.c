/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:03:55 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/17 15:04:02 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 2)
		return (0);
	start_to_zero(&data);
	parse_args(&data, argc, argv);
	index_stack(data.stack_a);
	data.disorder = disorder(data.stack_a);
	data.size_a = stack_size(data.stack_a);
	router(&data);
	if (data.bench >= 1)
		bench(&data);
	free_stack(&data.stack_a);
	free_stack(&data.stack_b);
	return (0);
}
