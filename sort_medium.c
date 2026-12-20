#include "push_swap.h"

static int	ft_isqrt(int n)
{
	int	r;

	r = 1;
	while ((r + 1) * (r + 1) <= n)
		r++;
	return (r);
}

static int	max_index(t_stack *s)
{
	int	i;
	int	best;

	best = 0;
	i = 1;
	while (i < s->size)
	{
		if (s->v[i] > s->v[best])
			best = i;
		i++;
	}
	return (best);
}

static void	push_chunks(t_ps *ps, int chunk)
{
	int	i;

	i = 0;
	while (ps->a.size > 0)
	{
		if (ps->a.v[0] <= i)
		{
			do_op(ps, OP_PB);
			if (ps->b.size > 1)
				do_op(ps, OP_RB);
			i++;
		}
		else if (ps->a.v[0] <= i + chunk)
		{
			do_op(ps, OP_PB);
			i++;
		}
		else
			do_op(ps, OP_RA);
	}
}

/*
** Medium O(n * sqrt(n)) strategy: chunk-based butterfly sort.
** Pushes elements to b in a sliding window of width ~1.5 * sqrt(n),
** sending lower-band ranks to the bottom of b, then pulls maxima back.
*/
void	sort_medium(t_ps *ps)
{
	int	chunk;

	if (ps->a.size <= 5)
	{
		sort_small(ps);
		return ;
	}
	chunk = ft_isqrt(ps->a.size) * 3 / 2;
	if (chunk < 1)
		chunk = 1;
	push_chunks(ps, chunk);
	while (ps->b.size > 0)
	{
		rotate_b_to(ps, max_index(&ps->b));
		do_op(ps, OP_PA);
	}
}
