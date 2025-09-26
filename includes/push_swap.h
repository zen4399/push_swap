/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/28 01:07:20 by izen              #+#    #+#             */
/*   Updated: 2025/06/28 01:07:21 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include "stack.h"
# include <unistd.h>
# include <stdlib.h>

void sa(t_stack *a);
void sb(t_stack *b);
void ss(t_stack *a, t_stack *b);
void pa(t_stack *a, t_stack *b);
void pb(t_stack *a, t_stack *b);
void ra(t_stack *a);
void rb(t_stack *b);
void rr(t_stack *a, t_stack *b);
void rra(t_stack *a);
void rrb(t_stack *b);
void rrr(t_stack *a, t_stack *b);

void fill_stack_a(t_stack *a, char **argv, int argc);
void push_swap(t_stack **a, t_stack **b);

void sort_three(t_stack *stack);
void sort_five(t_stack *a, t_stack *b);
void radix_sort(t_stack *a, t_stack *b);
void compress_stack(t_stack *stack);
int is_sorted(t_stack *stack);
int find_min_index(t_stack *stack);
int get_max_bits(t_stack *stack);

void free_split(char **items);
void print_error_exit(void);
int is_valid_number(const char *str);
long ft_atol(const char *str);
int check_duplicates(t_stack *stack);
void validate_and_add_number(t_stack *stack, const char *str);

char **ft_split(char const *s, char c);
int ft_atoi(const char *str);

#endif