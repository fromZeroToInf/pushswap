/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive_sort.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 15:51:49 by stikhomi          #+#    #+#             */
/*   Updated: 2027/01/01 14:13:31 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"
#include <stdio.h>

void	adaptive_sort(t_ps *ps)
{
	//printf("disorder = %f\n", disorder);
	if (ps->disorder < 0.2)
	{
		//ft_printf("Simple sort\n");
		insertion_sort(ps);
	}
	else if (ps->disorder < 0.5)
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
