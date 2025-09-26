/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   compress.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/24 21:52:50 by izen              #+#    #+#             */
/*   Updated: 2025/09/24 21:52:51 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include "stack.h"
#include <stdio.h>

static void	sort_temp_array(int *arr, int *indices, int size)
{
	int	i;
	int	j;
	int	temp_val;
	int	temp_idx;

	i = 0;
	while (i < size - 1)
	{
		j = 0;
		while (j < size - i - 1)
		{
			if (arr[j] > arr[j + 1])
			{
				temp_val = arr[j];
				arr[j] = arr[j + 1];
				arr[j + 1] = temp_val;
				temp_idx = indices[j];
				indices[j] = indices[j + 1];
				indices[j + 1] = temp_idx;
			}
			j++;
		}
		i++;
	}
}

static void	assign_ranks(int *indices, int *ranks, int size)
{
	int	i;

	i = 0;
	while (i < size)
	{
		ranks[indices[i]] = i;
		i++;
	}
}

static void	update_stack_values(t_stack *stack, int *ranks)
{
	t_node	*current;
	int		i;

	current = stack->head;
	i = 0;
	while (i < stack->size)
	{
		current->value = ranks[i];
		current = current->next;
		i++;
	}
}

static int	*allocate_arrays(int **values, int **indices, int **ranks, int size)
{
	*values = malloc(sizeof(int) * size);
	*indices = malloc(sizeof(int) * size);
	*ranks = malloc(sizeof(int) * size);
	if (!*values || !*indices || !*ranks)
		exit(EXIT_FAILURE);
	return (*values);
}

void	compress_stack(t_stack *stack)
{
	int		*values;
	int		*indices;
	int		*ranks;
	t_node	*current;
	int		i;

	if (!stack || !stack->head)
		return ;
	allocate_arrays(&values, &indices, &ranks, stack->size);
	current = stack->head;
	i = 0;
	while (i < stack->size)
	{
		values[i] = current->value;
		indices[i] = i;
		current = current->next;
		i++;
	}
	sort_temp_array(values, indices, stack->size);
	assign_ranks(indices, ranks, stack->size);
	update_stack_values(stack, ranks);
	free(values);
	free(indices);
	free(ranks);
}
