#include "push_swap.h"

int main(int argc, char **argv)
{
	t_data data;

	start_to_zero(&data);
	if (argc < 2)
		return (0);
	parse_args(&data, argc, argv);
	if (data.stack_a)
	{
		index_stack(data.stack_a);
		if (data.size_a > 1)
			data.disorder = disorder(data.stack_a);
		if (!is_sorted(data.stack_a))
			router(&data);
	}
	if (data.bench)
		bench(&data);
	free_stack(&data.stack_a);
	free_stack(&data.stack_b);
	return (0);
}