/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/17 15:21:40 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/17 15:21:42 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "checker_bonus.h"

static int	add_number_bonus(t_data *data, char *tokens)
{
	long	num;
	t_node	*new_node;

	if (!is_valid_number(tokens))
		return (0);
	num = ft_atol(tokens);
	if (num < INT_MIN || num > INT_MAX)
		return (0);
	if (check_duplicate(data->stack_a, (int) num))
		return (0);
	new_node = node_new((int) num);
	if (!new_node)
		return (0);
	node_add_back(&data->stack_a, new_node);
	return (1);
}

static int	process_tokens_bonus(t_data *data, char **tokens)
{
	int	j;

	j = 0;
	while (tokens[j])
	{
		if (!add_number_bonus(data, tokens[j]))
			return (0);
		j++;
	}
	return (1);
}

static void	parse_bonus(t_data *data, int argc, char **argv)
{
	int		i;
	char	**tokens;

	i = 1;
	while (i < argc)
	{
		tokens = ft_split(argv[i]);
		if (!tokens || !tokens[0] || !process_tokens_bonus(data, tokens))
		{
			free_split(tokens);
			handle_error(data);
		}
		free_split(tokens);
		i++;
	}
	if (!data->stack_a)
		handle_error(data);
}

int	main(int argc, char **argv)
{
	t_data	data;

	if (argc < 2)
		return (0);
	start_to_zero(&data);
	data.bench = 2;
	parse_bonus(&data, argc, argv);
	data.size_a = stack_size(data.stack_a);
	read_and_exec(&data);
	if (is_sorted(data.stack_a) && data.stack_b == NULL)
		write(1, "OK\n", 3);
	else
		write(1, "KO\n", 3);
	free_stack(&data.stack_a);
	free_stack(&data.stack_b);
	return (0);
}
