/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   export.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:39:59 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 14:38:51 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	modif_env(char *str, t_env *env)
{
	int		i;
	char	*name;

	i = 0;
	if (verif(str))
	{
		printf("export: `%s': not a valid identifier\n", str);
		return ;
	}
	while (str[i] && str[i] != '=')
		i++;
	if (str[i] == '\0')
		return ;
	if ((str[i] == '=' && str[i - 1] == '+') || (str[i] == '='
			&& str[i + 1] == '\0'))
	{
		name = get_name(str);
		add_env_value(str, name, env);
		return ;
	}
	else
	{
		name = get_name(str);
		new_env_value(str, name, env);
	}
}

char	**get_val_env(char *str)
{
	char	**res;
	int		i;

	i = 0;
	res = malloc(sizeof(char *) * 2);
	if (!res)
		return (printf("Error: get_env_value\n"), NULL);
	res[0] = get_name(str);
	while (str[i] && str[i] != '=')
		i++;
	if (str[i] == '=')
		res[1] = get_value(str);
	else
		res[1] = NULL;
	return (res);
}

t_env	*new_node_env(char *str)
{
	t_env	*new;
	char	**val_env;

	new = malloc(sizeof(t_env));
	if (!new)
		return (printf("Error: export new_node\n"), NULL);
	val_env = get_val_env(str);
	new->name = val_env[0];
	new->value = val_env[1];
	new->current_env = 0;
	new->old = 0;
	new->i = 0;
	if (!check_equal(str))
		new->i = 1;
	new->next = NULL;
	free(val_env);
	free(str);
	return (new);
}

void	add_new_env_node(char *str, t_env *env)
{
	t_env	*new;

	while (env->next)
		env = env->next;
	new = new_node_env(str);
	env->next = new;
	new->prev = env;
}

int	ft_export(char **tab, t_exec *exec)
{
	int	i;

	i = 0;
	if (tab[1] == NULL)
	{
		print_export(exec->data->env);
		return (0);
	}
	if (tab[1][0] == '?')
	{
		printf("Invalid export\n");
		return (1);
	}
	while (tab[++i])
	{
		if (check_valid_export(tab[i]))
			continue ;
		if (already_exist(tab[i], exec->data->env))
			modif_env(tab[i], exec->data->env);
		else
			add_new_env_node(tab[i], exec->data->env);
	}
	return (0);
}
