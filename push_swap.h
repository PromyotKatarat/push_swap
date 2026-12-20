#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <limits.h>
# include <stdbool.h>
# include <stdlib.h>
# include <unistd.h>

typedef enum e_op
{
	OP_SA,
	OP_SB,
	OP_SS,
	OP_PA,
	OP_PB,
	OP_RA,
	OP_RB,
	OP_RR,
	OP_RRA,
	OP_RRB,
	OP_RRR
}	t_op;

typedef enum e_strategy
{
	STRAT_ADAPTIVE,
	STRAT_SIMPLE,
	STRAT_MEDIUM,
	STRAT_COMPLEX
}	t_strategy;

typedef struct s_cfg
{
	t_strategy	strategy;
	bool		bench;
	int			arg_start;
}	t_cfg;

typedef struct s_bench
{
	bool		enabled;
	long long	mistakes;
	long long	total_pairs;
	int			total_ops;
	int			counts[11];
	const char	*label;
}	t_bench;

/* v[0] is the top of the stack */
typedef struct s_stack
{
	int	*v;
	int	size;
}	t_stack;

typedef struct s_ps
{
	t_stack	a;
	t_stack	b;
	t_bench	bench;
}	t_ps;

typedef struct s_range
{
	int	lo;
	int	hi;
	int	at_bot;
}	t_range;

/* Rotations to apply: > 0 means ra/rb, < 0 means rra/rrb. */
typedef struct s_move
{
	int	a;
	int	b;
	int	cost;
}	t_move;

/* parse.c / flags.c */
int		*parse_args(int argc, char **argv, int *count);
bool	parse_flags(int argc, char **argv, t_cfg *cfg);
void	init_bench(t_bench *b);
double	compute_disorder(t_ps *ps);

/* stack.c */
bool	load_input(t_ps *ps, int argc, char **argv);
void	free_ps(t_ps *ps);
bool	is_sorted(t_stack *s);
int		min_index(t_stack *s);
int		put_error(t_ps *ps);

/* ops.c / ops_names.c */
void	apply_op(t_ps *ps, t_op op);
void	do_op(t_ps *ps, t_op op);
int		parse_op(const char *name);
int		str_eq(const char *a, const char *b);

/* bench.c */
void	print_bench(t_ps *ps);

/* sort_small.c */
void	sort_three(t_ps *ps);
void	sort_small(t_ps *ps);
void	rotate_a_to(t_ps *ps, int index);
void	rotate_b_to(t_ps *ps, int index);

/* lis.c / sort_simple.c / sort_medium.c / sort_complex.c */
char	*make_lis_mask(t_stack *a);
void	sort_simple(t_ps *ps);
void	sort_medium(t_ps *ps);
/* sort_complex.c / sort_complex_part.c / sort_complex_small.c */
void	sort_complex(t_ps *ps);
void	q3_a(t_ps *ps, t_range r);
void	q3_b(t_ps *ps, t_range r);
void	part_a_top(t_ps *ps, t_range r, int *c);
void	part_a_bot(t_ps *ps, t_range r, int *c);
void	part_b_top(t_ps *ps, t_range r, int *c);
void	part_b_bot(t_ps *ps, t_range r, int *c);
void	q3_base_a(t_ps *ps, t_range r);
void	q3_base_b(t_ps *ps, t_range r);

/* sort_large.c / cost.c */
void	sort_large(t_ps *ps);
t_move	best_move(t_ps *ps);

#endif
