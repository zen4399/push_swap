/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 00:07:30 by izen              #+#    #+#             */
/*   Updated: 2025/09/22 20:37:28 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// #include "ft_printf.h"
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

void	push_stack(t_stack *stack, int value)
{
	stack_append(stack, value);
	stack->head = stack->head->prev;
}

int	pop_stack(t_stack *stack)
{
	t_node	*node;
	int		value;
		t_node *last;
		t_node *second;

	if (!stack || stack->size == 0)
	{
		ft_printf("Error: pop from empty stack\n");
		exit(EXIT_FAILURE);
	}
	node = stack->head;
	value = node->value;
	if (stack->size == 1)
		stack->head = NULL;
	else
	{
		last = node->prev;
		second = node->next;
		last->next = second;
		second->prev = last;
		stack->head = second;
	}
	free(node);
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

void	print_stack(const t_stack *stack)
{
	t_node	*current;

	if (!stack)
		return ;
	current = stack->head;
	ft_printf("STACK [");
	while (current)
	{
		ft_printf("%d", current->value);
		if (current->next)
			ft_printf(", ");
		current = current->next;
	}
	ft_printf("]\n");
}
