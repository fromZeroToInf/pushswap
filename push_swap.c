/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/27 21:50:25 by shur              #+#    #+#             */
/*   Updated: 2026/12/27 22:08:30 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	main(int argc, char **args)
{
	t_stack	*s;

	if (argc < 2)
		return (0);
	s = stack_create(argc - 1);
	if (!s)
		return (0);
	if (!fill_stack(s, argc - 1, args + 1))
		return (0);
}
