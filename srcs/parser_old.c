#include "push_swap.h"
#include "stack.h"
#include <limits.h>
#include <errno.h>

static void	free_split(char **items)
{
	size_t	i;

	if (!items)
		return ;
	i = 0;
	while (items[i])
		free(items[i++]);
	free(items);
}

static void	print_error_exit(void)
{
	write(2, "Error\n", 6);
	exit(EXIT_FAILURE);
}

static int	is_valid_number(const char *str)
{
	int	i;

	if (!str || !*str)
		return (0);
	i = 0;
	if (str[i] == '+' || str[i] == '-')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static long	ft_atol(const char *str)
{
	long	result;
	int		sign;
	int		i;

	result = 0;
	sign = 1;
	i = 0;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i])
	{
		if (result > (LONG_MAX - (str[i] - '0')) / 10)
			return (LONG_MAX);
		result = result * 10 + (str[i] - '0');
		i++;
	}
	return (result * sign);
}

static int	check_duplicates(t_stack *stack)
{
	t_node	*current;
	t_node	*checker;
	int		count;
	int		inner_count;

	if (!stack || !stack->head || stack->size <= 1)
		return (1);
	current = stack->head;
	count = 0;
	while (count < stack->size)
	{
		checker = current->next;
		inner_count = 0;
		while (inner_count < stack->size - count - 1)
		{
			if (current->value == checker->value)
				return (0);
			checker = checker->next;
			inner_count++;
		}
		current = current->next;
		count++;
	}
	return (1);
}

static void	validate_and_add_number(t_stack *stack, const char *str)
{
	long	num;

	if (!is_valid_number(str))
		print_error_exit();
	num = ft_atol(str);
	if (num > INT_MAX || num < INT_MIN)
		print_error_exit();
	push_stack(stack, (int)num);
	if (!check_duplicates(stack))
		print_error_exit();
}

void	fill_stack_a(t_stack *a, char **argv, int argc)
{
	int		i;
	char	**cleanup;
	int		should_free;

	if (argc < 2)
		return ;
	cleanup = NULL;
	should_free = 0;
	if (argc == 2)
	{
		if (!argv[1] || !*argv[1])
			print_error_exit();
		cleanup = ft_split(argv[1], ' ');
		if (!cleanup || !cleanup[0])
		{
			if (cleanup)
				free_split(cleanup);
			print_error_exit();
		}
		should_free = 1;
	}
	else
		cleanup = argv + 1;
	i = 0;
	while (cleanup[i])
		i++;
	while (i-- > 0)
		validate_and_add_number(a, cleanup[i]);
	if (should_free)
		free_split(cleanup);
}
