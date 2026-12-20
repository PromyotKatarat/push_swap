#include "push_swap.h"

static void	fill_lis_dp(t_stack *a, int *dp, int *prev)
{
	int	i;
	int	j;

	i = -1;
	while (++i < a->size)
	{
		dp[i] = 1;
		prev[i] = -1;
		j = -1;
		while (++j < i)
		{
			if (a->v[j] < a->v[i] && dp[j] + 1 > dp[i])
			{
				dp[i] = dp[j] + 1;
				prev[i] = j;
			}
		}
	}
}

static void	mark_lis_path(int *dp, int *prev, char *keep, int n)
{
	int	i;
	int	end;

	end = 0;
	i = -1;
	while (++i < n)
	{
		keep[i] = 0;
		if (dp[i] > dp[end])
			end = i;
	}
	while (end != -1)
	{
		keep[end] = 1;
		end = prev[end];
	}
}

char	*make_lis_mask(t_stack *a)
{
	int		*dp;
	char	*keep;

	dp = malloc(sizeof(int) * a->size * 2);
	if (!dp)
		return (NULL);
	keep = malloc(sizeof(char) * a->size);
	if (!keep)
	{
		free(dp);
		return (NULL);
	}
	fill_lis_dp(a, dp, dp + a->size);
	mark_lis_path(dp, dp + a->size, keep, a->size);
	free(dp);
	return (keep);
}
