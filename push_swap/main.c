/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **argv)
{
	t_ctx	c;

	zero_bytes(&c, sizeof(c));
	load_args(&c, argc, argv, 1);
	if (c.n > 0)
	{
		sort_input(&c);
		write_moves(&c.ops, 1);
		if (c.bench)
			report_moves(&c);
	}
	free_stacks(&c);
	return (0);
}
