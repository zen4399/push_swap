#include "push_swap.h"
#include "stack.h"

int	main(int argc, char **argv)
{
	t_stack *stack_a;
	t_stack *stack_b;

	stack_a = init_stack();
	stack_b = init_stack();
	fill_stack_a(stack_a, argv, argc);

	push_swap(&stack_a, &stack_b);

	free_stack(stack_a);
	free_stack(stack_b);
}