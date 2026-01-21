/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_env.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:34:14 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 14:33:22 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	free_res(char **res)
{
	int	i;

	i = 0;
	while (res[i])
		free(res[i++]);
	if (res)
		free(res);
}

char	**split(char *str)
{
	int		i;
	int		j;
	char	**res;

	i = 0;
	j = 0;
	res = NULL;
	res = malloc(sizeof(char *) * 2);
	if (!res)
		return (NULL);
	while (str[i] && str[i] != '=')
		i++;
	res[0] = ft_substr(str, 0, i);
	i++;
	if (!res[0])
		return (free_res(res), NULL);
	while (str[i + j])
		j++;
	if (ft_strncmp(res[0], "OLDPWD", 6))
		res[1] = ft_substr(str, i, j);
	else
		res[1] = NULL;
	if (ft_strncmp(res[0], "OLDPWD", 6) &&!res[1])
		return (free_res(res), NULL);
	return (res);
}

t_env	*new_env_node(char *str)
{
	t_env	*new;
	char	**val_env;

	if (!str)
		return (NULL);
	new = malloc(sizeof(t_env));
	if (!new)
		return (NULL);
	val_env = split(str);
	if (!val_env)
		return (free(new), NULL);
	new->name = val_env[0];
	if (!ft_strncmp(str, "OLDPWD", ft_strlen(str)))
		new->value = NULL;
	else
		new->value = val_env[1];
	new->i = 0;
	if (!ft_strncmp(str, "OLDPWD", 6))
		new->i = 1;
	if (!ft_strncmp(str, "?", 1))
		new->i = 4;
	new->next = NULL;
	new->prev = NULL;
	free(val_env);
	return (new);
}

static void	add_return(t_env *new, t_env *current)
{
	new = new_env_node(RETURN);
	current->next->next = new;
	new->prev = current->next;
}

void	init_env(t_env **env, char **envp, int i)
{
	t_env	*new;
	t_env	*current;

	if (!envp[0])
		return ;
	while (envp && envp[++i])
	{
		new = new_env_node(envp[i]);
		if (!new)
			continue ;
		if (*env == NULL)
			*env = new;
		else
		{
			current = *env;
			while (current->next != NULL)
				current = current->next;
			current->next = new;
			new->prev = current;
		}
	}
	if (!check_return(*env))
		add_return(new, current);
}
