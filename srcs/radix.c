#include "push_swap.h"
#include "stack.h"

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

static void	process_bit_level(t_stack *stack_a, t_stack *stack_b, int bit)
{
	int	size;
	int	i;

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
}

void	radix_sort(t_stack *stack_a, t_stack *stack_b)
{
	int	max_bits;
	int	bit;

	compress_stack(stack_a);
	max_bits = get_max_bits(stack_a);
	bit = 0;
	while (bit < max_bits)
	{
		process_bit_level(stack_a, stack_b, bit);
		bit++;
	}
}