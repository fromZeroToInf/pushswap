/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   stack_print.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 11:59:11 by stikhomi          #+#    #+#             */
/*   Updated: 2026/12/31 12:01:11 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_stack(t_stack *s, char name)
{
	int	i;

	ft_printf("%c (size = %d, head = %d): ", name, s->size, s->head);
	i = 0;
	while (i < s->size)
	{
		ft_printf("%d ", s->arr[stack_get_pos(s, i)]);
		i++;
	}
	ft_printf("\n");
}

void	print_ps(t_ps *ps)
{
	print_stack(ps->a, 'a');
	print_stack(ps->b, 'b');
}
