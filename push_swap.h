/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shur <shur@42berlin.de>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:23:23 by shur              #+#    #+#             */
/*   Updated: 2026/12/25 13:20:36 by shur             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
# include <unistd.h>
# include <stdlib.h>

typedef struct s_stack
{
	int	*arr;
	int	capacity;
	int	size;
	int	head;
}		t_stack;

ssize_t	stack_get_pos(t_stack *s, int idx);
size_t	stack_get_last(t_stack *s);
size_t	stack_get_free_pos(t_stack *s);
t_stack	*stack_create(size_t capacity);
int		stack_insert(int num, t_stack *s);
void	swap(t_stack *a);
void	push(t_stack *dest, t_stack *src);
void	rotate(t_stack *s);
void	reverse_rotate(t_stack *s);

#endif
