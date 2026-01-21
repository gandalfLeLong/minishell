/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_exec.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 09:36:41 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 14:13:46 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	env_len(t_env *lst)
{
	int	i;

	i = 0;
	if (!lst)
		return (0);
	while (lst)
	{
		if (lst->i == 1 || lst->i == 2)
		{
			lst = lst->next;
			continue ;
		}
		i++;
		lst = lst->next;
	}
	return (i);
}

static void	join_line_env(char *res, char *s1, char *s2)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	res[i++] = '=';
	while (s2[j])
	{
		res[i] = s2[j];
		j++;
		i++;
	}
	res[i] = '\0';
	return ;
}

static int	copy_env(t_env *lst, char **res)
{
	int	size;
	int	i;

	size = 0;
	i = 0;
	if (!lst)
		return (0);
	while (lst)
	{
		if (lst->i == 1 || lst->i == 2)
		{
			lst = lst->next;
			continue ;
		}
		size = ft_strlen(lst->name) + ft_strlen(lst->value) + 2;
		res[i] = malloc((sizeof(char) * size));
		if (!res[i])
			return (1);
		join_line_env(res[i], lst->name, lst->value);
		lst = lst->next;
		i++;
	}
	res[i] = NULL;
	return (0);
}

int	convert_env(t_data *data, t_exec *exec_data)
{
	int		lst_size;
	char	**res;

	lst_size = env_len(data->env);
	if (lst_size == 0)
	{
		exec_data->env = NULL;
		return (0);
	}
	res = malloc(sizeof (char *) * (lst_size + 1));
	if (!res)
	{
		printf("Err malloc: char **env\n");
		return (1);
	}
	copy_env(data->env, res);
	exec_data->env = res;
	return (0);
}
