#include <stdio.h>
#include <stdlib.h>

typedef struct s_node
{
	int				value;
	struct s_node	*next;
	struct s_node	*prev;
}					t_node;

typedef struct s_stack
{
	t_node			*head;
	int				size;
}					t_stack;

int	main(int argc, char **argv)
{
	t_stack statck_a;
	t_stack stack_b;

	int i;

	t_stack *stack = NULL;
	stack = malloc(sizeof(t_stack) * (argc - 1));
	if (!stack)
		return (1);
	i = 0;
	while (i < argc - 1)
	{
		stack[i].value = atoi(argv[i + 1]);
		stack[i].index = i;
		stack[i].next = NULL;
		printf("stack[%d]: value=%d, index=%d\n", i, stack[i].value,
			stack[i].index);
		i++;
	}
	free(stack);
	return (0);
}