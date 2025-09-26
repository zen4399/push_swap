/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 00:03:52 by izen              #+#    #+#             */
/*   Updated: 2025/09/18 01:30:30 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STACK_H
# define STACK_H

# include <stdio.h>
# include <stdlib.h>
# include "ft_printf.h"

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

t_stack				*init_stack(void);
void				free_stack(t_stack *stack);
void				stack_append(t_stack *stack, int value);

void				push_stack(t_stack *stack, int value);
int					pop_stack(t_stack *stack);
int					peek_stack(const t_stack *stack);

void				print_stack(const t_stack *stack);

#endif