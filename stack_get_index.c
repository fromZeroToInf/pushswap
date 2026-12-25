/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_get_index.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:36:46 by shur              #+#    #+#             */
/*   Updated: 2026/12/25 12:28:21 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

ssize_t	stack_get_pos(t_stack *s, int idx)
{
	return ((s->head + s->capacity + idx) % s->capacity);
}

size_t	stack_get_last(t_stack *s)
{
	return ((s->head + s->size - 1) % s->capacity);
}

size_t	stack_get_free_pos(t_stack *s)
{
	return ((s->head + s->size) % s->capacity);
}
