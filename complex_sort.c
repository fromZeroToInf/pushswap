/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex_sort.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: stikhomi <stikhomi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 14:51:16 by stikhomi          #+#    #+#             */
/*   Updated: 2026/12/30 17:26:15 by stikhomi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

// TODO implement O(n logn) sort like merge sort... or radix sort really! with MSB

/*
Radix sort (MSB variety) a recursive algorithm works as follows.

Given an array, we sort it into two halves by first binary digit.
As a result of one sorting step, the array contains first all items starting with 0,
then all items starting with 1.
Then sorting repeats by next digit.
*/

#include "push_swap.h"
#include <stdio.h>
#include <math.h>

static int get_msb(int n)
{
    // fixme: n cannot be neagative? make sure we normalize
    int power_of_two;
    int digit;

    power_of_two = 1;
    digit = 0;
    while (power_of_two < n)
    {
        power_of_two *= 2;
        digit++;
    }
    return (digit);
}


static int get_max_in_a(t_ps *ps)
{
    int max;
    int i;
    int	*a_arr;

	a_arr = ps->a->arr;

    max = -1;
    i = 0;
    while (i < ps->a->size)
    {
        if (a_arr[i] > max)
            max = a_arr[i];
        i++;
    }
    return (max);
}

// sort into two halves by MSB
/*
void    *radix_sort_by_digit(t_ps *ps)
{
    int msb;
    int max_n;

    msb = get_msb(max_n);    

	while (b->size > 0)
		pa(ps);
}
        */


// FIXME figure out printing
void    print_ps(t_ps *ps)
{
    int i;
	int		*ptr;

    i = 0;
    ptr = &(ps->a->head);
    printf("a: ");
    while (i < ps->a->size)
    {
        printf("%d ", *ptr);
        ptr++;
        i++;
    }
    printf("\n");
    i = 0;
    ptr = &(ps->b->head);
    printf("b: ");
    while (i < ps->b->size)
    {
        printf("%d ", *ptr);
        ptr++;
        i++;
    }
    printf("\n");
}

void	radix_sort(t_ps *ps)
{
	t_stack	*a;
	t_stack	*b;
	//int		rot_cnt;
    int max;
    int msb;
    int div_by;

	int	*a_arr;

    printf("radix sort\n");
    a_arr = ps->a->arr;
	a = ps->a;
	b = ps->b;
    
    // TODO make recursive step with digit as parameter
	//radix_sort_by_digit(ps, d);
    //stack_to_ranks(a); ????
    max = get_max_in_a(ps);
    printf("max = %d\n", max);
    msb = get_msb(max);
    printf("msb = %d\n", msb);
    if (a->size > 1)
    {
        while (a->size > 0)
        {
            printf("---\n");
            printf("a->size = %d\n", a->size);
            div_by = 1 << (msb - 1);
            printf("div_by = %d\n", div_by);
            printf("a->arr[i] = %d\n", a_arr[ps->a->head]);
            if (a_arr[ps->a->head] / div_by == 0)
            {
                printf("msb is 0\n");
                pb(ps);
            }
            else
            {
                printf("msb is 1\n");
                pb(ps);
                rb(ps);
            }
        }
        printf("copying back...\n");
        while (b->size > 0)
        {
            pa(ps);
            ra(ps);
        }
    }
    //print_ps(ps);
}