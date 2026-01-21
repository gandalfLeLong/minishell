/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_utils.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:52 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 14:14:05 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	actual_pwd(t_env *env, char *tmp)
{
	t_env	*current;

	current = env;
	while (current)
	{
		if (!ft_strcmp(current->name, "PWD"))
		{
			if (current->value)
				free(current->value);
			current->value = getcwd(NULL, 0);
			current->i = 0;
		}
		if (!ft_strcmp(current->name, "OLDPWD"))
		{
			if (current->value)
				free(current->value);
			current->value = ft_strdup(tmp);
			current->i = 0;
		}
		current = current->next;
	}
}

int	need_home(char *str)
{
	if (ft_strlen(str) == 1)
		if (str[0] == '~')
			return (1);
	if (ft_strlen(str) == 2)
		if (str[0] == '-' && str[1] == '-')
			return (1);
	return (0);
}

int	check_valid_cd(char *str)
{
	if (ft_strlen(str) == 1)
		if (str[0] == '~' || str[0] == '.')
			return (1);
	return (0);
}

int	check_valid_old(t_env *env)
{
	t_env	*current;
	char	*tmp;

	current = env;
	while (current)
	{
		if (!ft_strcmp(current->name, "OLDPWD"))
		{
			if (!current->value)
				return (printf("cd: OLDPWD not set\n"), 1);
			tmp = ft_strdup(current->value);
		}
		current = current->next;
	}
	if (access(tmp, F_OK))
	{
		printf("cd: %s: No such file or directory\n", tmp);
		return (free(tmp), 1);
	}
	return (free(tmp), 0);
}

int	check_dir(char **arg, t_env *env)
{
	char	*pwd;

	pwd = get_env(env, "PWD");
	if (!ft_strncmp(arg[1], pwd, ft_strlen(arg[1])))
		return (free(pwd), return_home(env));
	free(pwd);
	return (1);
}
