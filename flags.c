#include "push_swap.h"

static bool	set_strategy(t_cfg *cfg, bool *seen, t_strategy strat)
{
	if (*seen)
		return (false);
	*seen = true;
	cfg->strategy = strat;
	return (true);
}

static int	match_flag(const char *arg, t_cfg *cfg, bool *seen)
{
	if (str_eq(arg, "--simple"))
		return (set_strategy(cfg, seen, STRAT_SIMPLE));
	if (str_eq(arg, "--medium"))
		return (set_strategy(cfg, seen, STRAT_MEDIUM));
	if (str_eq(arg, "--complex"))
		return (set_strategy(cfg, seen, STRAT_COMPLEX));
	if (str_eq(arg, "--adaptive"))
		return (set_strategy(cfg, seen, STRAT_ADAPTIVE));
	if (str_eq(arg, "--bench"))
	{
		cfg->bench = true;
		return (1);
	}
	return (-1);
}

bool	parse_flags(int argc, char **argv, t_cfg *cfg)
{
	bool	seen;
	int		i;
	int		ret;

	cfg->strategy = STRAT_ADAPTIVE;
	cfg->bench = false;
	cfg->arg_start = 0;
	seen = false;
	i = 1;
	while (i < argc)
	{
		ret = match_flag(argv[i], cfg, &seen);
		if (ret == -1)
			break ;
		if (ret == 0)
			return (false);
		cfg->arg_start++;
		i++;
	}
	return (true);
}

void	init_bench(t_bench *b)
{
	int	i;

	b->enabled = false;
	b->mistakes = 0;
	b->total_pairs = 0;
	b->total_ops = 0;
	b->label = "";
	i = 0;
	while (i < 11)
		b->counts[i++] = 0;
}

double	compute_disorder(t_ps *ps)
{
	int			i;
	int			j;
	long long	mistakes;
	long long	pairs;

	mistakes = 0;
	pairs = 0;
	i = -1;
	while (++i < ps->a.size)
	{
		j = i;
		while (++j < ps->a.size)
		{
			pairs++;
			if (ps->a.v[i] > ps->a.v[j])
				mistakes++;
		}
	}
	ps->bench.mistakes = mistakes;
	ps->bench.total_pairs = pairs;
	if (pairs == 0)
		return (0.0);
	return ((double)mistakes / (double)pairs);
}
