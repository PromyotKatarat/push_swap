#include "push_swap.h"

static t_range	mk_range(int lo, int hi, int at_bot)
{
	t_range	r;

	r.lo = lo;
	r.hi = hi;
	r.at_bot = at_bot;
	return (r);
}

void	q3_a(t_ps *ps, t_range r)
{
	int	p1;
	int	p2;
	int	c[3];

	if (r.hi - r.lo <= 3)
	{
		q3_base_a(ps, r);
		return ;
	}
	p1 = r.lo + (r.hi - r.lo) / 3;
	p2 = r.lo + (2 * (r.hi - r.lo)) / 3;
	c[0] = 0;
	c[1] = 0;
	c[2] = 0;
	if (r.at_bot)
		part_a_bot(ps, r, c);
	else
		part_a_top(ps, r, c);
	q3_a(ps, mk_range(p2, r.hi, 0));
	q3_b(ps, mk_range(p1, p2, 0));
	q3_b(ps, mk_range(r.lo, p1, ps->b.size > c[0]));
}

void	q3_b(t_ps *ps, t_range r)
{
	int	p1;
	int	p2;
	int	c[3];

	if (r.hi - r.lo <= 3)
	{
		q3_base_b(ps, r);
		return ;
	}
	p1 = r.lo + (r.hi - r.lo) / 3;
	p2 = r.lo + (2 * (r.hi - r.lo)) / 3;
	c[0] = 0;
	c[1] = 0;
	c[2] = 0;
	if (r.at_bot)
		part_b_bot(ps, r, c);
	else
		part_b_top(ps, r, c);
	q3_a(ps, mk_range(p2, r.hi, 0));
	q3_a(ps, mk_range(p1, p2, ps->a.size > c[1]));
	q3_b(ps, mk_range(r.lo, p1, 0));
}

/*
** Complex O(n log n) strategy: 4-location recursive 3-way quicksort.
** Splits each range by exact rank tertiles (p1, p2) into lo, mid, and hi
** across top/bottom of stacks a and b, achieving log_3(n) recursion depth.
*/
void	sort_complex(t_ps *ps)
{
	if (ps->a.size <= 5)
	{
		sort_small(ps);
		return ;
	}
	q3_a(ps, mk_range(0, ps->a.size, 0));
}
