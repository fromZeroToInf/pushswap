/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 15:51:49 by stikhomi          #+#    #+#             */
/*   Updated: 2026/12/31 16:13:05 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	adaptive_sort(t_ps *ps)
{
	t_stack	*a;
	double	disorder;

	a = ps->a;
	disorder = compute_disorder(a);
	//printf("disorder = %f\n", disorder);
	if (disorder < 0.2)
	{
		//ft_printf("Simple sort\n");
		insertion_sort(ps);
	}
	else if (disorder < 0.5)
	{
		//ft_printf("Medium sort\n");
		chunk_sort(ps);
	}
	else
	{
		//ft_printf("Complex sort\n");
		radix_sort(ps);
	}
}
