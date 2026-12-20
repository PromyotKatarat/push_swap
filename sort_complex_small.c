#include "push_swap.h"

static void	sort_3_top_a(t_ps *ps)
{
	int	*v;

	if (ps->a.size == 3)
	{
		sort_three(ps);
		return ;
	}
	v = ps->a.v;
	if (v[0] > v[1] && v[0] > v[2])
		do_op(ps, OP_SA);
	v = ps->a.v;
	if (v[1] > v[0] && v[1] > v[2])
	{
		do_op(ps, OP_RA);
		do_op(ps, OP_SA);
		do_op(ps, OP_RRA);
	}
	if (ps->a.v[0] > ps->a.v[1])
		do_op(ps, OP_SA);
}

static void	push_3_full_b(t_ps *ps)
{
	int	*v;

	v = ps->b.v;
	if (v[0] < v[1] && v[0] < v[2])
		do_op(ps, OP_RB);
	else if (v[1] < v[0] && v[1] < v[2])
		do_op(ps, OP_RRB);
	if (ps->b.v[0] < ps->b.v[1])
		do_op(ps, OP_SB);
	do_op(ps, OP_PA);
	do_op(ps, OP_PA);
	do_op(ps, OP_PA);
}

static void	push_max_b(t_ps *ps)
{
	int	max_pos;

	max_pos = 0;
	if (ps->b.v[1] > ps->b.v[max_pos])
		max_pos = 1;
	if (ps->b.v[2] > ps->b.v[max_pos])
		max_pos = 2;
	if (max_pos == 1)
		do_op(ps, OP_SB);
	if (max_pos == 2)
	{
		do_op(ps, OP_RB);
		do_op(ps, OP_SB);
		do_op(ps, OP_PA);
		do_op(ps, OP_RRB);
	}
	else
		do_op(ps, OP_PA);
}

void	q3_base_a(t_ps *ps, t_range r)
{
	int	n;

	n = r.hi - r.lo;
	if (n <= 0)
		return ;
	if (r.at_bot)
	{
		while (n-- > 0)
			do_op(ps, OP_RRA);
		n = r.hi - r.lo;
	}
	if (n == 2 && ps->a.v[0] > ps->a.v[1])
		do_op(ps, OP_SA);
	else if (n == 3)
		sort_3_top_a(ps);
}

void	q3_base_b(t_ps *ps, t_range r)
{
	int	n;

	n = r.hi - r.lo;
	if (n <= 0)
		return ;
	if (r.at_bot)
	{
		while (n-- > 0)
			do_op(ps, OP_RRB);
		n = r.hi - r.lo;
	}
	if (n == 3 && ps->b.size == 3)
	{
		push_3_full_b(ps);
		return ;
	}
	if (n == 3)
		push_max_b(ps);
	if (n >= 2 && ps->b.v[0] < ps->b.v[1])
		do_op(ps, OP_SB);
	if (n >= 2)
		do_op(ps, OP_PA);
	do_op(ps, OP_PA);
}
