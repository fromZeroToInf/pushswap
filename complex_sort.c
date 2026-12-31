/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 14:51:16 by stikhomi          #+#    #+#             */
/*   Updated: 2026/12/31 15:44:19 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	get_num_digits(int n)
{
	int	power_of_two;
	int	n_digit;

	power_of_two = 1;
	n_digit = 0;
	while (power_of_two < n)
	{
		power_of_two *= 2;
		n_digit++;
	}
	return (n_digit - 1);
}

static void	do_radix_sort(t_ps *ps)
{
	int		n_digit;
	int		i;
	int		a_size;

	n_digit = 0;
	a_size = ps->a->size;
	while (n_digit <= get_num_digits(a_size))
	{
		i = 0;
		//ft_printf("n_digit = %d\n", n_digit);
		while (i < a_size)
		{
			//ft_printf("i = %d\n", i);
			if ((ps->a->arr[ps->a->head] >> n_digit) % 2 == 0)
				pb(ps);
			else
				ra(ps);
			i++;
		}
		while (ps->b->size > 0)
			pa(ps);
		n_digit++;
	}
	return ;
}

void	radix_sort(t_ps *ps)
{
	t_stack	*a;

	a = ps->a;
	if (ps->a->size <= 1)
		return ;
	if (ps->a->size == 2)
	{
		if (a->arr[stack_get_pos(a, 0)] > a->arr[stack_get_pos(a, 1)])
			sa(ps);
		return ;
	}
	do_radix_sort(ps);
}
