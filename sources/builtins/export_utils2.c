/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export_utils2.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:08 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 14:36:37 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	new_env_value(char *str, char *name, t_env *env)
{
	t_env	*start;
	char	*value;
	int		env_len;
	int		name_len;

	name_len = ft_strlen(name);
	start = env;
	while (env)
	{
		env_len = ft_strlen(env->name);
		if (env_len >= name_len)
			if (!ft_strncmp(name, env->name, env_len))
				break ;
		if (env_len < name_len)
			if (!ft_strncmp(name, env->name, name_len))
				break ;
		env = env->next;
	}
	value = get_value(str);
	free(env->value);
	env->value = value;
	env->i = 0;
	env = start;
}

char	*res_add(char *tmp, char *str)
{
	int		res_len;
	char	*res;
	int		i;
	int		j;

	i = -1;
	res_len = ft_strlen(tmp) + ft_strlen(str);
	res = malloc(sizeof(char) * (res_len + 1));
	if (!res)
		return (printf("Error: malloc add_export"), NULL);
	while (tmp[++i] != '\0')
		res[i] = tmp[i];
	j = i;
	i = 0;
	while (str[i])
		res[j++] = str[i++];
	res[j] = '\0';
	free(tmp);
	free(str);
	return (res);
}

void	add_value(t_env *env, char *str)
{
	char	*tmp;

	if (!env->value)
	{
		env->value = ft_strdup(str);
		free(str);
		return ;
	}
	if (ft_strlen(str) == 0)
	{
		free(env->value);
		env->value = ft_strdup(str);
		free(str);
		return ;
	}
	tmp = ft_strdup(env->value);
	free(env->value);
	env->value = res_add(tmp, str);
}

void	add_env_value(char *str, char *name, t_env *env)
{
	char	*value;
	int		env_len;
	int		name_len;

	name_len = ft_strlen(name);
	while (env)
	{
		env_len = ft_strlen(env->name);
		if (env_len >= name_len)
			if (!ft_strncmp(name, env->name, env_len))
				break ;
		if (env_len < name_len)
			if (!ft_strncmp(name, env->name, name_len))
				break ;
		env = env->next;
	}
	value = get_value(str);
	add_value(env, value);
	env->i = 0;
}

int	verif(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (is_symb(str[i]) && str[i] == '=')
			return (0);
		else if (is_symb(str[i]) && str[i] != '+' && str[i + 1] != '=')
			return (1);
		i++;
	}
	return (0);
}
