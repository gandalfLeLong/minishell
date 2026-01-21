/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_with_dol_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:37:29 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:37:30 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	get_res_len(char *str, t_env *env)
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
			result += get_expand_len(tmp, env);
		}
		else
		{
			result++;
			i++;
		}
	}
	return (result);
}

int	get_expand_len(char *str, t_env *env)
{
	t_env	*current;
	int		name_len;
	int		str_len;

	current = env;
	str_len = ft_strlen(str);
	while (current)
	{
		name_len = ft_strlen(current->name);
		if (str_len >= name_len)
		{
			if (!ft_strncmp(str, current->name, str_len) && current->i == 0)
				return (free(str), ft_strlen(current->value));
		}
		else
		{
			if (!ft_strncmp(str, current->name, name_len) && current->i == 0)
				return (free(str), ft_strlen(current->value));
		}
		current = current->next;
	}
	free(str);
	return (0);
}

char	*get_expand_value(char *str, int i, int j, t_env *env)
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
		{
			if (!ft_strncmp(res, current->name, str_len) && current->i == 0)
				return (free(res), ft_strdup(current->value));
		}
		else
		{
			if (!ft_strncmp(res, current->name, name_len) && current->i == 0)
				return (free(res), ft_strdup(current->value));
		}
		current = current->next;
	}
	free(res);
	return (NULL);
}

int	is_symb(char c)
{
	if (c == '+' || c == '-' || c == '*'
		|| c == '/' || c == '=')
		return (1);
	else if (c == '#' || c == '@' || c == '%'
		|| c == '^' || c == ':')
		return (1);
	else if (c == '[' || c == ']' || c == '{'
		|| c == '}' || c == '?')
		return (1);
	else if (c == '.' || c == ',' || c == '/'
		|| c == '~' || c == '?')
		return (1);
	return (0);
}
