/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:33 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 11:12:25 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_env(t_env *env, char *str)
{
	t_env	*current;
	char	*res;

	current = env;
	while (current)
	{
		if (!ft_strcmp(current->name, str) && (current->i == 0
				|| current->i == 2))
		{
			if (current->i == 2 && !ft_strcmp(current->name, "HOME"))
				return (NULL);
			res = ft_strdup(current->value);
			return (res);
		}
		current = current->next;
	}
	return (NULL);
}

int	go_home(char *str, t_env *env)
{
	char	*home;
	char	*tmp;

	home = get_env(env, "HOME");
	if (!home)
	{
		if (!str || ft_strlen(str) == 2)
			return (printf("cd: HOME not set\n"), 1);
	}
	if (access(home, X_OK))
	{
		printf("/Users/ndessard/Desktop/test/LilShell/");
		return (free(home), 1);
	}
	tmp = getcwd(NULL, 0);
	if (chdir(home) == -1)
	{
		perror(str);
		return (free(home), free(tmp), 1);
	}
	actual_pwd(env, tmp);
	free(tmp);
	free(home);
	return (0);
}

int	go_old(char **arg, t_env *env)
{
	char	*tmp;
	char	*act;

	if (check_valid_old(env))
		return (1);
	tmp = get_env(env, "OLDPWD");
	if (access(tmp, X_OK))
		return (printf("cd: %s: Permission denied\n", tmp), free(tmp), 1);
	act = getcwd(NULL, 0);
	if (chdir(tmp) == -1)
	{
		perror(arg[0]);
		return (free(act), free(tmp), 1);
	}
	actual_pwd(env, act);
	free(act);
	act = getcwd(NULL, 0);
	printf("%s\n", act);
	free(act);
	free(tmp);
	return (0);
}

int	go_dir(char *str, t_env *env)
{
	int	ret;

	ret = 0;
	if (!check_absolute(str))
		ret = go_absolute(str, env);
	else
		ret = go_relative(str, env);
	return (ret);
}

int	ft_cd(char **arg, t_env *env)
{
	int	ret;

	ret = 0;
	if (check_valid_cd(arg[1]))
		return (0);
	if (arg[1] == NULL || need_home(arg[1]))
		ret = go_home(arg[1], env);
	else if (ft_strlen(arg[1]) == 1 && arg[1][0] == '-')
		ret = go_old(arg, env);
	else
		ret = go_dir(arg[1], env);
	return (ret);
}
