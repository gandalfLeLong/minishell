/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:41:38 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 14:32:54 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	check_valid_unset(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (is_symb(str[i]))
		{
			printf("unset: `%s': not a valid identifier\n", str);
			return (1);
		}
		i++;
	}
	return (0);
}

static void	del_node(t_env *env, t_data *data)
{
	if (!ft_strcmp(env->name, "PWD") || !ft_strcmp(env->name, "OLDPWD")
		|| !ft_strcmp(env->name, "HOME"))
	{
		env->i = 2;
		return ;
	}
	if (env->prev == NULL && env->next != NULL)
		next_side_2(&data->env, env);
	else if (env->prev != NULL && env->next == NULL)
		prev_side_2(env);
	else if (env->prev != NULL && env->next != NULL)
		two_side_2(env);
	else
	{
		free(env);
		data->lexer = NULL;
	}
}

static void	del_env_node(char *str, t_data *data)
{
	int		str_len;
	int		name_len;
	t_env	*current;

	current = data->env;
	str_len = ft_strlen(str);
	while (current)
	{
		name_len = ft_strlen(current->name);
		if (str_len >= name_len)
			if (!ft_strncmp(str, current->name, str_len))
				break ;
		if (name_len > str_len)
			if (!ft_strncmp(str, current->name, name_len))
				break ;
		current = current->next;
	}
	if (current)
		del_node(current, data);
}

int	ft_unset(char **tab, t_exec *exec)
{
	int	i;

	i = 0;
	if (tab[1] == NULL)
		return (0);
	if (tab[1][0] == '?')
	{
		printf("Invalid unset\n");
		return (1);
	}
	while (tab[++i])
	{
		if (check_valid_unset(tab[i]))
			continue ;
		if (!already_exist(tab[i], exec->data->env))
			continue ;
		del_env_node(tab[i], exec->data);
	}
	return (0);
}
