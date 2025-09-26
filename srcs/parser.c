#include "push_swap.h"
#include "stack.h"

void	free_split(char **items)
{
	size_t	i;

	if (!items)
		return ;
	i = 0;
	while (items[i])
		free(items[i++]);
	free(items);
}

void	print_error_exit(void)
{
	write(2, "Error\n", 6);
	exit(EXIT_FAILURE);
}

static void	handle_single_arg(t_stack *a, char *arg)
{
	char	**cleanup;
	int		i;

	if (!arg || !*arg)
		print_error_exit();
	cleanup = ft_split(arg, ' ');
	if (!cleanup || !cleanup[0])
	{
		if (cleanup)
			free_split(cleanup);
		print_error_exit();
	}
	i = 0;
	while (cleanup[i])
		i++;
	while (i-- > 0)
		validate_and_add_number(a, cleanup[i]);
	free_split(cleanup);
}

static void	handle_multiple_args(t_stack *a, char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
		i++;
	while (i-- > 1)
		validate_and_add_number(a, argv[i]);
}

void	fill_stack_a(t_stack *a, char **argv, int argc)
{
	if (argc < 2)
		return ;
	if (argc == 2)
		handle_single_arg(a, argv[1]);
	else
		handle_multiple_args(a, argv);
}