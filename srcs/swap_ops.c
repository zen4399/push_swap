/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 00:00:00 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 00:00:00 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "push_swap.h"

void	sa(t_stack *stack_a)
{
	int	tmp;

	if (!stack_a || stack_a->size < 2)
		return ;
	tmp = stack_a->head->value;
	stack_a->head->value = stack_a->head->next->value;
	stack_a->head->next->value = tmp;
	ft_printf("sa\n");
}

void	sb(t_stack *stack_b)
{
	int	tmp;

	if (!stack_b || stack_b->size < 2)
		return ;
	tmp = stack_b->head->value;
	stack_b->head->value = stack_b->head->next->value;
	stack_b->head->next->value = tmp;
	ft_printf("sb\n");
}

static void	swap_stack(t_stack *stack)
{
	int	tmp;

	if (stack && stack->size >= 2)
	{
		tmp = stack->head->value;
		stack->head->value = stack->head->next->value;
		stack->head->next->value = tmp;
	}
}

void	ss(t_stack *stack_a, t_stack *stack_b)
{
	swap_stack(stack_a);
	swap_stack(stack_b);
	ft_printf("ss\n");
}