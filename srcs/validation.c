#include "push_swap.h"
#include "stack.h"
#include <limits.h>

int	is_valid_number(const char *str)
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

long	ft_atol(const char *str)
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

int	check_duplicates(t_stack *stack)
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

void	validate_and_add_number(t_stack *stack, const char *str)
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