#include "push_swap.h"

static int	count_bits(int max_val)
{
	int	bits;

	bits = 0;
	while (max_val > 0)
	{
		bits++;
		max_val >>= 1;
	}
	return (bits);
}

static void	radix_pass(t_ps *ps, int n, int bit)
{
	int	i;

	i = 0;
	while (i++ < n)
	{
		if (((ps->a.v[0] >> bit) & 1) == 0)
			do_op(ps, OP_PB);
		else
			do_op(ps, OP_RA);
	}
	while (ps->b.size > 0)
		do_op(ps, OP_PA);
}

/*
** Complex O(n log n) strategy: LSD binary radix sort on normalized ranks.
** Processes one bit at a time from LSB to MSB: 0-bits move to b (pb),
** 1-bits rotate to the bottom of a (ra), then b is pushed back to a (pa).
*/
void	sort_complex(t_ps *ps)
{
	int	n;
	int	bits;
	int	bit;

	if (ps->a.size <= 5)
	{
		sort_small(ps);
		return ;
	}
	n = ps->a.size;
	bits = count_bits(n - 1);
	bit = 0;
	while (bit < bits && !is_sorted(&ps->a))
		radix_pass(ps, n, bit++);
}
