/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   whithout_quote.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:39:02 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 14:30:38 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_expand_value_2(char *str, int i, int j, t_env *env)
{
	char	*res;
	t_env	*current;
	int		name_len;
	int		str_len;

	current = env;
	res = ft_substr(str, j, i);
	str_len = ft_strlen(res);
	while (current)
	{
		name_len = ft_strlen(current->name);
		if (str_len >= name_len)
			if (!ft_strncmp(res, current->name, str_len) && (current->i == 0
					|| current->i == 4))
				return (free(res), ft_strdup(current->value));
		if (str_len < name_len)
			if (!ft_strncmp(res, current->name, name_len) && (current->i == 0
					|| current->i == 4))
				return (free(res), ft_strdup(current->value));
		current = current->next;
	}
	return (free(res), NULL);
}

char	*get_res_2(char *res, char *str, t_env *env)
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
		if (str[i] != '$' || str[i + 1] == '\0')
			res[x++] = str[i++];
		else
		{
			j = ++i;
			while (str[i] && !is_quote(str[i]) && !is_space(str[i])
				&& str[i] != '$' && !is_symb(str[i]))
				i++;
			if (str[i - 1] && str[i - 1] == '$' && str[i] == '?')
				i++;
			tmp = get_expand_value_2(str, i - j, j, env);
			x = concat_chain_2(res, tmp);
		}
	}
	return (res);
}

int	get_expand_len_2(char *str, t_lexer *current, t_env *env)
{
	t_env	*current_env;
	int		name_len;

	current_env = env;
	while (current_env)
	{
		name_len = ft_strlen(current_env->name);
		if ((int)ft_strlen(str) >= name_len)
			if (!ft_strncmp(str, current_env->name, ft_strlen(str))
				&& (current_env->i == 0 || current_env->i == 4))
				return (free(str), ft_strlen(current_env->value));
		if ((int)ft_strlen(str) < name_len)
			if (!ft_strncmp(str, current_env->name, name_len)
				&& (current_env->i == 0 || current_env->i == 4))
				return (free(str), ft_strlen(current_env->value));
		current_env = current_env->next;
	}
	if (current->prev && (current->prev->token > 1))
		return (free(str), 0);
	return (free(str), 1);
}

static int	get_res_len_2(char *str, t_lexer *current, t_env *env)
{
	int		i;
	char	*tmp;
	int		j;
	int		result;

	i = 0;
	result = 0;
	while (str[i])
	{
		if (str[i] == '$')
		{
			j = ++i;
			while (str[i] && !is_quote(str[i]) && !is_space(str[i])
				&& str[i] != -3 && str[i] != '$' && !is_symb(str[i]))
				i++;
			tmp = ft_substr(str, j, i - j);
			result += get_expand_len_2(tmp, current, env);
		}
		else
		{
			result++;
			i++;
		}
	}
	return (result);
}

void	expand_dol(char *str, t_lexer *current, t_env *env)
{
	int		res_len;
	char	*res;

	res_len = get_res_len_2(str, current, env);
	if (res_len == 0)
		return ;
	if (res_len == 1 && ft_strncmp(str, "$", ft_strlen(str)))
	{
		free(current->str);
		current->str = NULL;
		return ;
	}
	res = ft_calloc(sizeof(char), (res_len + 1));
	if (!res)
	{
		printf("Error : malloc res\n");
		return ;
	}
	res = get_res_2(res, str, env);
	free(str);
	current->str = res;
}
