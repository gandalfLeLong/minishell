/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_export_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:41:24 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:41:29 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_tab_value(t_env *env)
{
	char	*res;
	int		i;
	int		j;

	res = malloc(sizeof(char) * (ft_strlen(env->name)
				+ ft_strlen(env->value) + 2));
	if (!res)
		return (printf("Error: get_tab_value\n"), NULL);
	i = -1;
	j = 0;
	while (env->name[++i])
		res[i] = env->name[i];
	res[i++] = -3;
	if (env->value)
	{
		while (env->value[j])
			res[i++] = env->value[j++];
	}
	res[i] = '\0';
	return (res);
}

char	**get_env_tab(t_env *env)
{
	char	**tab;
	t_env	*start;
	int		i;

	i = 0;
	start = env;
	while (env)
	{
		if (env->i < 2)
			i++;
		env = env->next;
	}
	tab = malloc(sizeof(char *) * (i + 1));
	if (!tab)
		return (printf("Error: malloc get_env_tab\n"), NULL);
	i = 0;
	env = start;
	while (env)
	{
		if (env->i < 2)
			tab[i++] = get_tab_value(env);
		env = env->next;
	}
	tab[i] = NULL;
	return (tab);
}

char	*get_env_value(char *str)
{
	int		i;
	int		j;
	char	*res;

	i = 0;
	j = 0;
	while (str[i])
		i++;
	while (str[j] != -3)
		j++;
	if (i == j + 1)
		return (NULL);
	res = malloc(sizeof(char) * (i - j));
	if (!res)
		return (printf("Error: malloc get_env_value\n"), NULL);
	i = 0;
	while (str[++j])
		res[i++] = str[j];
	res[i] = '\0';
	return (res);
}

char	*get_env_name(char *str)
{
	int		i;
	char	*res;

	i = 0;
	while (str[i] && str[i] != -3)
		i++;
	res = malloc(sizeof(char) * (i + 1));
	if (!res)
		return (printf("Error: malloc get_env_name"), NULL);
	i = -1;
	while (str[++i] && str[i] != -3)
		res[i] = str[i];
	res[i] = '\0';
	return (res);
}

int	ft_strcmp(char *s1, char *s2)
{
	int	i;

	i = 0;
	if (!s1 || !s2)
		return (printf("Error: invalid arg strcmp\n"), -1);
	while ((s1[i] == s2[i]) && s1[i] && s2[i])
		i++;
	return (s1[i] - s2[i]);
}
