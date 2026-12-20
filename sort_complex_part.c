#include "push_swap.h"

void	part_a_top(t_ps *ps, t_range r, int *c)
{
	int	p[2];
	int	left;
	int	val;

	p[0] = r.lo + (r.hi - r.lo) / 3;
	p[1] = r.lo + (2 * (r.hi - r.lo)) / 3;
	left = p[1] - r.lo;
	while (left > 0)
	{
		val = ps->a.v[0];
		if (val >= p[1] && ++c[2])
			do_op(ps, OP_RA);
		else
		{
			do_op(ps, OP_PB);
			if (val < p[0] && ps->b.size > 1)
				do_op(ps, OP_RB);
			c[val >= p[0]]++;
			left--;
		}
	}
	if (ps->a.size > r.hi - p[1])
		while (c[2]-- > 0)
			do_op(ps, OP_RRA);
}

void	part_a_bot(t_ps *ps, t_range r, int *c)
{
	int	p1;
	int	p2;
	int	n;
	int	val;

	p1 = r.lo + (r.hi - r.lo) / 3;
	p2 = r.lo + (2 * (r.hi - r.lo)) / 3;
	n = r.hi - r.lo;
	while (n-- > 0)
	{
		do_op(ps, OP_RRA);
		val = ps->a.v[0];
		if (val >= p2)
			c[2]++;
		else
		{
			do_op(ps, OP_PB);
			if (val < p1 && ps->b.size > 1)
				do_op(ps, OP_RB);
			c[val >= p1]++;
		}
	}
}

void	part_b_top(t_ps *ps, t_range r, int *c)
{
	int	p[2];
	int	left;
	int	val;

	p[0] = r.lo + (r.hi - r.lo) / 3;
	p[1] = r.lo + (2 * (r.hi - r.lo)) / 3;
	left = r.hi - p[0];
	while (left > 0)
	{
		val = ps->b.v[0];
		if (val < p[0] && ++c[0])
			do_op(ps, OP_RB);
		else
		{
			do_op(ps, OP_PA);
			if (val < p[1] && ps->a.size > 1)
				do_op(ps, OP_RA);
			c[1 + (val >= p[1])]++;
			left--;
		}
	}
	if (ps->b.size > p[0] - r.lo)
		while (c[0]-- > 0)
			do_op(ps, OP_RRB);
}

void	part_b_bot(t_ps *ps, t_range r, int *c)
{
	int	p1;
	int	p2;
	int	n;
	int	val;

	p1 = r.lo + (r.hi - r.lo) / 3;
	p2 = r.lo + (2 * (r.hi - r.lo)) / 3;
	n = r.hi - r.lo;
	while (n-- > 0)
	{
		do_op(ps, OP_RRB);
		val = ps->b.v[0];
		if (val < p1)
			c[0]++;
		else
		{
			do_op(ps, OP_PA);
			if (val < p2 && ps->a.size > 1)
				do_op(ps, OP_RA);
			c[1 + (val >= p2)]++;
		}
	}
}
