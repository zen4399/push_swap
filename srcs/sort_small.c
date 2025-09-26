#include "push_swap.h"
#include "stack.h"

static void	sort_three_cases(t_stack *stack, t_node *first,
	t_node *second, t_node *third)
{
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
	sort_three_cases(stack, first, second, third);
}

static void	move_min_to_top(t_stack *stack_a, int min_idx)
{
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
}

void	sort_five(t_stack *stack_a, t_stack *stack_b)
{
	int	min_idx;

	while (stack_a->size > 3)
	{
		min_idx = find_min_index(stack_a);
		move_min_to_top(stack_a, min_idx);
		pb(stack_a, stack_b);
	}
	sort_three(stack_a);
	while (stack_b->size > 0)
		pa(stack_a, stack_b);
}