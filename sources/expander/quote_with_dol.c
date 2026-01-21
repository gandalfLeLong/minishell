/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_with_dol.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:37:17 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 12:33:25 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	reverse_bad_dol(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == -3)
			str[i] = '$';
		i++;
	}
}

static int	concat_chain(char *dst, char *src)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (dst[i] != '\0')
		i++;
	if (!src)
		return (i);
	while (src[j])
		dst[i++] = src[j++];
	j = 0;
	while (dst[j] != '\0')
		j++;
	if (src)
		free(src);
	return (j);
}

static void	get_res(char *res, char *str, t_env *env)
{
	int		i;
	int		j;
	int		x;
	char	*tmp;

	i = 0;
	j = 0;
	x = 0;
	while (str[i])
	{
		if (str[i] != '$')
			res[x++] = str[i++];
		else
		{
			j = ++i;
			while (str[i] && !is_quote(str[i]) && !is_space(str[i])
				&& str[i] != -3 && str[i] != '$' && !is_symb(str[i]))
				i++;
			if (str[i - 1] && str[i - 1] == '$' && str[i] == '?')
				i++;
			tmp = get_expand_value(str, i - j, j, env);
			x = concat_chain(res, tmp);
		}
	}
}

static void	get_expand(char *str, t_env *env, t_lexer *current)
{
	int		res_len;
	char	*res;

	res_len = get_res_len(str, env);
	res = ft_calloc(sizeof(char), (res_len + 1));
	if (!res)
	{
		printf("Error : malloc get_expand\n");
		return ;
	}
	get_res(res, str, env);
	reverse_bad_dol(res);
	current->str = remove_quote(res);
}

void	quote_with_dol(char *str, t_lexer *current, t_env *env)
{
	int		i;
	char	c;

	i = 0;
	c = 0;
	while (str[i])
	{
		if (str[i] == '$' && (c == 39
				|| is_space(str[i + 1] || str[i + 1] == '\0' || !str[i + 1])))
			str[i] = -3;
		if (c == 34 && str[i] == '$' && ((str[i + 1] == 34)
				|| is_space(str[i + 1] || str[i + 1] == '\0')))
			str[i] = -3;
		if (c == 34 && str[i] == '$' && str[i + 1] == 39)
			str[i] = -3;
		if (is_quote(str[i]))
		{
			if (c == 0)
				c = str[i];
			else if (c == str[i])
				c = 0;
		}
		i++;
	}
	get_expand(str, env, current);
}
