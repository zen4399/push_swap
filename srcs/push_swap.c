#include "push_swap.h"
#include "stack.h"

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