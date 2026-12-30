/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf_helper.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 09:19:29 by shur              #+#    #+#             */
/*   Updated: 2026/12/16 18:21:33 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf_bonus.h"
#include "libft/libft.h"

void	print_fsthex(unsigned int x, int large)
{
	if (!large)
		ft_putchar_fd("0123456789abcdef"[x % 16], 1);
	else
		ft_putchar_fd("0123456789ABCDEF"[x % 16], 1);
}
