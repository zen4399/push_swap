/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 00:00:00 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 00:00:00 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack.h"

void	push_stack(t_stack *stack, int value)
{
	stack_append(stack, value);
	stack->head = stack->head->prev;
}

static void	pop_single_node(t_stack *stack)
{
	free(stack->head);
	stack->head = NULL;
}

static void	pop_multiple_nodes(t_stack *stack, t_node *node)
{
	t_node	*last;
	t_node	*second;

	last = node->prev;
	second = node->next;
	last->next = second;
	second->prev = last;
	stack->head = second;
	free(node);
}

int	pop_stack(t_stack *stack)
{
	t_node	*node;
	int		value;

	if (!stack || stack->size == 0)
	{
		ft_printf("Error: pop from empty stack\n");
		exit(EXIT_FAILURE);
	}
	node = stack->head;
	value = node->value;
	if (stack->size == 1)
		pop_single_node(stack);
	else
		pop_multiple_nodes(stack, node);
	stack->size--;
	return (value);
}

int	peek_stack(const t_stack *stack)
{
	if (!stack || stack->size == 0)
	{
		ft_printf("Error: peek from empty stack\n");
		exit(EXIT_FAILURE);
	}
	return (stack->head->value);
}