/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_ops.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 00:00:00 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 00:00:00 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "push_swap.h"

void	ra(t_stack *stack_a)
{
	if (!stack_a || stack_a->size < 2)
		return ;
	stack_a->head = stack_a->head->next;
	ft_printf("ra\n");
}

void	rb(t_stack *stack_b)
{
	if (!stack_b || stack_b->size < 2)
		return ;
	stack_b->head = stack_b->head->next;
	ft_printf("rb\n");
}

static void	rotate_stack(t_stack *stack)
{
	if (stack && stack->size >= 2)
		stack->head = stack->head->next;
}

void	rr(t_stack *stack_a, t_stack *stack_b)
{
	rotate_stack(stack_a);
	rotate_stack(stack_b);
	ft_printf("rr\n");
}