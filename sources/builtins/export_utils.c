/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:15 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:40:16 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	check_equal(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '=')
			return (1);
		i++;
	}
	return (0);
}

char	*get_name(char *str)
{
	int		i;
	char	*res;

	i = 0;
	while (str[i] && str[i] != '=' && str[i] != '+')
		i++;
	res = ft_substr(str, 0, i);
	return (res);
}

int	check_valid_export(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '=' && str[i] != '+')
		i++;
	if ((str[i] == '=' || str[i] == '+') && is_symb(str[i - 1]))
	{
		printf("minishell: export: `%s': not a valid identifier\n", str);
		return (1);
	}
	if (ft_isdigit(str[0]))
	{
		printf("minishell: export: `%s': not a valid identifier\n", str);
		return (1);
	}
	return (0);
}

int	already_exist(char *str, t_env *env)
{
	t_env	*current;
	char	*name;
	int		name_len;
	int		env_len;

	current = env;
	name = get_name(str);
	name_len = ft_strlen(name);
	while (current)
	{
		env_len = ft_strlen(current->name);
		if (env_len >= name_len)
		{
			if (!ft_strncmp(name, current->name, env_len))
				return (free(name), 1);
		}
		if (name_len > env_len)
		{
			if (!ft_strncmp(name, current->name, name_len))
				return (free(name), 1);
		}
		current = current->next;
	}
	return (free(name), 0);
}

char	*get_value(char *str)
{
	int		i;
	int		j;
	char	*res;

	i = 0;
	j = ft_strlen(str);
	while (str[i - 1] != '=')
		i++;
	res = ft_substr(str, i, j - i);
	return (res);
}
