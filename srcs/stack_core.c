/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_core.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 00:00:00 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 00:00:00 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "stack.h"

t_stack	*init_stack(void)
{
	t_stack	*stack;

	stack = malloc(sizeof(t_stack));
	if (!stack)
		return (NULL);
	stack->head = NULL;
	stack->size = 0;
	return (stack);
}

void	free_stack(t_stack *stack)
{
	t_node	*current;
	t_node	*tmp;
	int		count;

	if (!stack)
		return ;
	if (stack->head)
	{
		current = stack->head;
		count = 0;
		while (count < stack->size)
		{
			tmp = current->next;
			free(current);
			current = tmp;
			count++;
		}
	}
	free(stack);
}

void	stack_append(t_stack *stack, int value)
{
	t_node	*node;
	t_node	*tail;

	node = malloc(sizeof(*node));
	if (!node)
		exit(EXIT_FAILURE);
	node->value = value;
	if (stack->size == 0)
	{
		node->next = node;
		node->prev = node;
		stack->head = node;
	}
	else
	{
		tail = stack->head->prev;
		node->next = stack->head;
		node->prev = tail;
		tail->next = node;
		stack->head->prev = node;
	}
	stack->size++;
}