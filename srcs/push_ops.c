/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 00:00:00 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 00:00:00 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"
#include "push_swap.h"

void	pa(t_stack *stack_a, t_stack *stack_b)
{
	int	value;

	if (!stack_b || stack_b->size == 0)
		return ;
	value = pop_stack(stack_b);
	push_stack(stack_a, value);
	ft_printf("pa\n");
}

void	pb(t_stack *stack_a, t_stack *stack_b)
{
	int	value;

	if (!stack_a || stack_a->size == 0)
		return ;
	value = pop_stack(stack_a);
	push_stack(stack_b, value);
	ft_printf("pb\n");
}