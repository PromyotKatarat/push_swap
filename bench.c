#include "push_swap.h"

static void	put_str_err(const char *s)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(STDERR_FILENO, s, len);
}

static void	put_ll_err(long long n)
{
	char	buf[24];
	int		i;

	if (n == 0)
	{
		write(STDERR_FILENO, "0", 1);
		return ;
	}
	i = 0;
	while (n > 0)
	{
		buf[i++] = (char)('0' + (n % 10));
		n /= 10;
	}
	while (i > 0)
		write(STDERR_FILENO, &buf[--i], 1);
}

static void	put_pct_err(long long mistakes, long long pairs)
{
	long long	bp;
	char		frac[4];

	bp = 0;
	if (pairs > 0)
		bp = (mistakes * 10000LL + pairs / 2) / pairs;
	put_ll_err(bp / 100);
	frac[0] = '.';
	frac[1] = (char)('0' + ((bp % 100) / 10));
	frac[2] = (char)('0' + (bp % 10));
	frac[3] = '%';
	write(STDERR_FILENO, frac, 4);
}

static void	put_counts_err(t_bench *b)
{
	put_str_err("[bench] sa: ");
	put_ll_err(b->counts[OP_SA]);
	put_str_err("  sb: ");
	put_ll_err(b->counts[OP_SB]);
	put_str_err("  ss: ");
	put_ll_err(b->counts[OP_SS]);
	put_str_err("  pa: ");
	put_ll_err(b->counts[OP_PA]);
	put_str_err("  pb: ");
	put_ll_err(b->counts[OP_PB]);
	put_str_err("\n[bench] ra: ");
	put_ll_err(b->counts[OP_RA]);
	put_str_err("  rb: ");
	put_ll_err(b->counts[OP_RB]);
	put_str_err("  rr: ");
	put_ll_err(b->counts[OP_RR]);
	put_str_err("  rra: ");
	put_ll_err(b->counts[OP_RRA]);
	put_str_err("  rrb: ");
	put_ll_err(b->counts[OP_RRB]);
	put_str_err("  rrr: ");
	put_ll_err(b->counts[OP_RRR]);
	write(STDERR_FILENO, "\n", 1);
}

void	print_bench(t_ps *ps)
{
	put_str_err("[bench] disorder:  ");
	put_pct_err(ps->bench.mistakes, ps->bench.total_pairs);
	put_str_err("\n[bench] strategy:  ");
	put_str_err(ps->bench.label);
	put_str_err("\n[bench] total_ops: ");
	put_ll_err(ps->bench.total_ops);
	write(STDERR_FILENO, "\n", 1);
	put_counts_err(&ps->bench);
}
