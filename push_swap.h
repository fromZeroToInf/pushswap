/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42berlin.de>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/24 18:23:23 by shur              #+#    #+#             */
/*   Updated: 2027/01/01 18:36:43 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H
# include <unistd.h>
# include <stdlib.h>
# include <limits.h>
# include "ft_printf/ft_printf.h"

typedef struct s_stack
{
	int	*arr;
	int	capacity;
	int	size;
	int	head;
}		t_stack;

typedef enum e_strategy
{
	ADAPTIVE,
	SIMPLE,
	MEDIUM,
	COMPLEX,
	NO_STRATEGY,
}	t_strategy;

typedef enum e_method
{
	SMALL,
	INSERTION,
	CHUNK,
	RADIX
}	t_method;

typedef enum e_op
{
	SA,
	SB,
	SS,
	PA,
	PB,
	RA,
	RB,
	RR,
	RRA,
	RRB,
	RRR,
	OP_COUNT,
}	t_op;

typedef struct s_ps
{
	t_stack		*a;
	t_stack		*b;
	t_strategy	strategy;	// how a method was chosen
	t_method	method;		// what method actually ran
	double		disorder;
	int			bench;
	int			op_count[OP_COUNT];
}	t_ps;

int		stack_get_pos(t_stack *s, int idx);
int		stack_get_last(t_stack *s);
int		stack_get_free_pos(t_stack *s);
t_stack	*stack_create(int capacity);
t_ps	*stack_create_both(int capacity);
int		stack_insert(int num, t_stack *s);
void	stack_free(t_stack *t);
void	stack_free_all(t_ps *ps);
int		stack_is_sorted(t_stack *s);
void	swap(t_stack *a);
void	push(t_stack *dest, t_stack *src);
void	rotate(t_stack *s);
void	reverse_rotate(t_stack *s);
void	pa(t_ps *ps);
void	pb(t_ps *ps);
void	rra(t_ps *ps);
void	rrb(t_ps *ps);
void	rrr(t_ps *ps);
void	ra(t_ps *ps);
void	rb(t_ps *ps);
void	rr(t_ps *ps);
void	sa(t_ps *ps);
void	sb(t_ps *ps);
void	ss(t_ps *ps);
int		parse_int(const char *str, int *out);
int		stack_contains(t_stack *s, int num);
int		add_number(const char *str, t_stack *s);
int		fill_stack(t_stack *s, int count, char **args);
void	insertion_sort(t_ps *ps);
void	radix_sort(t_ps *ps);
int		stack_to_ranks(t_stack *s);
void	print_stack(t_stack *s, char name);
void	print_ps(t_ps *ps);
double	compute_disorder(t_stack *a);
int		find_max_pos(t_stack *s);
void	chunk_sort(t_ps *ps);
void	sort_small(t_ps *ps);
int		parse_flags_ps(int argc, char **args, t_ps *ps);
void	run_strategy(t_ps *ps);
void	print_benchmark(t_ps *ps);

#endif
