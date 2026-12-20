#include "push_swap.h"

static int	find_insert_pos(t_stack *a, int val)
{
	int	best;
	int	i;

	best = -1;
	i = -1;
	while (++i < a->size)
		if (a->v[i] > val && (best == -1 || a->v[i] < a->v[best]))
			best = i;
	if (best == -1)
		return (min_index(a));
	return (best);
}

static void	find_nearest_b(t_ps *ps, int *best_ia, int *best_ib)
{
	int	best_cost;
	int	ia;
	int	ib;
	int	cost;

	best_cost = INT_MAX;
	ib = -1;
	while (++ib < ps->b.size)
	{
		ia = find_insert_pos(&ps->a, ps->b.v[ib]);
		cost = ia;
		if (ps->a.size - ia < cost)
			cost = ps->a.size - ia;
		if (ib <= ps->b.size / 2)
			cost += ib;
		else
			cost += ps->b.size - ib;
		if (cost < best_cost)
		{
			best_cost = cost;
			*best_ia = ia;
			*best_ib = ib;
		}
	}
}

static void	push_non_lis(t_ps *ps, char *keep)
{
	int	i;
	int	n;

	n = ps->a.size;
	i = -1;
	while (++i < n)
	{
		if (keep[i])
			do_op(ps, OP_RA);
		else
			do_op(ps, OP_PB);
	}
}

/*
** Simple O(n^2) strategy: LIS-preserving insertion sort adaptation.
** Keeps the longest increasing subsequence in a, pushes out-of-order
** elements to b, then inserts each element back at its sorted position
** using the minimum rotation count (ra/rra + rb/rrb).
*/
void	sort_simple(t_ps *ps)
{
	char	*keep;
	int		ia;
	int		ib;

	if (ps->a.size <= 5)
	{
		sort_small(ps);
		return ;
	}
	keep = make_lis_mask(&ps->a);
	if (!keep)
	{
		sort_large(ps);
		return ;
	}
	push_non_lis(ps, keep);
	free(keep);
	while (ps->b.size > 0)
	{
		find_nearest_b(ps, &ia, &ib);
		rotate_a_to(ps, ia);
		rotate_b_to(ps, ib);
		do_op(ps, OP_PA);
	}
	rotate_a_to(ps, min_index(&ps->a));
}
