#include "push_swap.h"
#include "stack.h"
#include <stdio.h>

int	is_sorted(t_stack *stack)
{
	t_node	*current;
	int		count;

	if (!stack || !stack->head || stack->size <= 1)
		return (1);
	current = stack->head;
	count = 0;
	while (count < stack->size - 1)
	{
		if (current->value > current->next->value)
			return (0);
		current = current->next;
		count++;
	}
	return (1);
}

int	find_min_index(t_stack *stack)
{
	t_node	*current;
	int		min_val;
	int		min_idx;
	int		current_idx;

	if (!stack || !stack->head)
		return (-1);
	current = stack->head;
	min_val = current->value;
	min_idx = 0;
	current_idx = 0;
	while (current_idx < stack->size)
	{
		if (current->value < min_val)
		{
			min_val = current->value;
			min_idx = current_idx;
		}
		current = current->next;
		current_idx++;
	}
	return (min_idx);
}

void	sort_three(t_stack *stack)
{
	t_node	*first;
	t_node	*second;
	t_node	*third;

	if (!stack || stack->size != 3)
		return ;
	first = stack->head;
	second = first->next;
	third = second->next;
	if (first->value > second->value && second->value < third->value
		&& first->value < third->value)
		sa(stack);
	else if (first->value > second->value && second->value > third->value)
	{
		sa(stack);
		rra(stack);
	}
	else if (first->value > second->value && second->value < third->value
		&& first->value > third->value)
		ra(stack);
	else if (first->value < second->value && second->value > third->value
		&& first->value < third->value)
	{
		sa(stack);
		ra(stack);
	}
	else if (first->value < second->value && second->value > third->value
		&& first->value > third->value)
		rra(stack);
}

void	sort_five(t_stack *stack_a, t_stack *stack_b)
{
	int	min_idx;

	while (stack_a->size > 3)
	{
		min_idx = find_min_index(stack_a);
		if (min_idx <= stack_a->size / 2)
		{
			while (min_idx-- > 0)
				ra(stack_a);
		}
		else
		{
			while (min_idx < stack_a->size)
			{
				rra(stack_a);
				min_idx++;
			}
		}
		pb(stack_a, stack_b);
	}
	sort_three(stack_a);
	while (stack_b->size > 0)
	{
		pa(stack_a, stack_b);
		// printf("pa[a %d, b %d]\n", stack_a->head->value,
		// stack_b->head->value);
	}
}

static void	sort_temp_array(int *arr, int *indices, int size)
{
	int	i;
	int	j;
	int	temp_val;
	int	temp_idx;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				temp_val = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp_val;
				temp_idx = indices[j];
				indices[j] = indices[j + 1];
				indices[j + 1] = temp_idx;
			}
			j++;
		}
		i++;
	}
}

void	compress_stack(t_stack *stack)
{
	int		*values;
	int		*indices;
	int		*ranks;
	t_node	*current;
	int		i;

	if (!stack || !stack->head)
		return ;
	values = malloc(sizeof(int) * stack->size);
	indices = malloc(sizeof(int) * stack->size);
	ranks = malloc(sizeof(int) * stack->size);
	if (!values || !indices || !ranks)
		exit(EXIT_FAILURE);
	current = stack->head;
	i = 0;
	while (i < stack->size)
	{
		values[i] = current->value;
		indices[i] = i;
		current = current->next;
		i++;
	}
	sort_temp_array(values, indices, stack->size);
	i = 0;
	while (i < stack->size)
	{
		ranks[indices[i]] = i;
		printf("ranks[%d] = %d, values[%d] = %d\n", indices[i], i, i,
			values[i]);
		i++;
	}
	current = stack->head;
	i = 0;
	while (i < stack->size)
	{
		current->value = ranks[i];
		current = current->next;
		i++;
	}
	free(values);
	free(indices);
	free(ranks);
}

int	get_max_bits(t_stack *stack)
{
	t_node	*current;
	int		max_val;
	int		bits;
	int		i;

	if (!stack || !stack->head)
		return (0);
	max_val = 0;
	current = stack->head;
	i = 0;
	while (i < stack->size)
	{
		if (current->value > max_val)
			max_val = current->value;
		current = current->next;
		i++;
	}
	bits = 0;
	while ((max_val >> bits) != 0)
		bits++;
	return (bits);
}

void	radix_sort(t_stack *stack_a, t_stack *stack_b)
{
	int		max_bits;
	int		bit;
	int		size;
	int		i;
	t_node	*current;

	compress_stack(stack_a);
	max_bits = get_max_bits(stack_a);
	bit = 0;
	while (bit < max_bits)
	{
		size = stack_a->size;
		i = 0;
		while (i < size)
		{
			if ((stack_a->head->value >> bit) & 1)
				ra(stack_a);
			else
				pb(stack_a, stack_b);
			i++;
		}
		while (stack_b->size > 0)
			pa(stack_a, stack_b);
		bit++;
	}
}

void	push_swap(t_stack **stack_a, t_stack **stack_b)
{
	if (!stack_a || !*stack_a || is_sorted(*stack_a))
		return ;
	if ((*stack_a)->size == 2)
	{
		if ((*stack_a)->head->value > (*stack_a)->head->next->value)
			sa(*stack_a);
	}
	else if ((*stack_a)->size == 3)
		sort_three(*stack_a);
	else if ((*stack_a)->size <= 5)
		sort_five(*stack_a, *stack_b);
	else
		radix_sort(*stack_a, *stack_b);
}