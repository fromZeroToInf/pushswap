/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_get_index.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@student.42berlin.de>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:36:46 by shur              #+#    #+#             */
/*   Updated: 2027/01/02 14:15:26 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	stack_get_pos(t_stack *s, int idx)
{
	return ((s->head + s->capacity + idx) % s->capacity);
}

int	stack_get_last(t_stack *s)
{
	return ((s->head + s->size - 1) % s->capacity);
}

int	stack_get_free_pos(t_stack *s)
{
	return ((s->head + s->size) % s->capacity);
}
