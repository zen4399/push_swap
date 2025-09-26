/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate_ops.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 00:00:00 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 00:00:00 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "push_swap.h"

void	rra(t_stack *stack_a)
{
	if (!stack_a || stack_a->size < 2)
		return ;
	stack_a->head = stack_a->head->prev;
	ft_printf("rra\n");
}

void	rrb(t_stack *stack_b)
{
	if (!stack_b || stack_b->size < 2)
		return ;
	stack_b->head = stack_b->head->prev;
	ft_printf("rrb\n");
}

static void	reverse_rotate_stack(t_stack *stack)
{
	if (stack && stack->size >= 2)
		stack->head = stack->head->prev;
}

void	rrr(t_stack *stack_a, t_stack *stack_b)
{
	reverse_rotate_stack(stack_a);
	reverse_rotate_stack(stack_b);
	ft_printf("rrr\n");
}