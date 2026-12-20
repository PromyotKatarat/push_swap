/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pkatarat <pkatarat@student.42bangkok.com>  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 20:20:32 by pkatarat          #+#    #+#             */
/*   Updated: 2026/12/20 20:20:33 by pkatarat         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	run_adaptive(t_ps *ps, double disorder)
{
	if (disorder < 0.2)
	{
		ps->bench.label = "Adaptive / O(n^2)";
		if (!is_sorted(&ps->a))
			sort_simple(ps);
	}
	else if (disorder < 0.5)
	{
		ps->bench.label = "Adaptive / O(n\xe2\x88\x9an)";
		if (!is_sorted(&ps->a))
			sort_medium(ps);
	}
	else
	{
		ps->bench.label = "Adaptive / O(n log n)";
		if (!is_sorted(&ps->a))
			sort_large(ps);
	}
}

static void	dispatch_sort(t_ps *ps, t_strategy strat, double disorder)
{
	if (strat == STRAT_SIMPLE)
	{
		ps->bench.label = "Simple / O(n^2)";
		if (!is_sorted(&ps->a))
			sort_simple(ps);
	}
	else if (strat == STRAT_MEDIUM)
	{
		ps->bench.label = "Medium / O(n\xe2\x88\x9an)";
		if (!is_sorted(&ps->a))
			sort_medium(ps);
	}
	else if (strat == STRAT_COMPLEX)
	{
		ps->bench.label = "Complex / O(n log n)";
		if (!is_sorted(&ps->a))
			sort_complex(ps);
	}
	else
		run_adaptive(ps, disorder);
}

int	main(int argc, char **argv)
{
	t_ps	ps;
	t_cfg	cfg;
	double	disorder;

	if (argc < 2)
		return (0);
	if (!parse_flags(argc, argv, &cfg))
	{
		write(STDERR_FILENO, "Error\n", 6);
		return (1);
	}
	if (cfg.arg_start + 1 >= argc)
		return (0);
	if (!load_input(&ps, argc - cfg.arg_start, argv + cfg.arg_start))
		return (put_error(&ps));
	init_bench(&ps.bench);
	ps.bench.enabled = cfg.bench;
	disorder = compute_disorder(&ps);
	dispatch_sort(&ps, cfg.strategy, disorder);
	if (ps.bench.enabled)
		print_bench(&ps);
	free_ps(&ps);
	return (0);
}
