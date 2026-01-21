/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_3.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:45 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 17:14:28 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	check_move(char *pwd, char **tab)
{
	int	i;

	i = 0;
	while (tab[i])
	{
		pwd = ft_strjoin(pwd, "/");
		pwd = ft_strjoin(pwd, tab[i]);
		if (access(pwd, F_OK))
		{
			free(pwd);
			return (printf("cd: No such file or directory\n"), 1);
		}
		if (access(pwd, X_OK))
		{
			free(pwd);
			return (printf("cd: Permission denied\n"), 1);
		}
		i++;
	}
	free(pwd);
	return (0);
}

int	go_relative(char *str, t_env *env)
{
	char	**tab;
	char	*pwd;
	char	*act;
	int		res;

	res = 0;
	tab = ft_split(str, '/');
	pwd = getcwd(NULL, 0);
	res = check_move(ft_strdup(pwd), tab);
	if (res == 1)
		return (free_tab(tab), free(pwd), res);
	free_tab(tab);
	pwd = ft_strjoin(pwd, "/");
	pwd = ft_strjoin(pwd, str);
	act = get_env(env, "PWD");
	if (chdir(pwd) == -1)
	{
		perror(str);
		return (free(pwd), free(act), 1);
	}
	actual_pwd(env, act);
	free(pwd);
	free(act);
	return (res);
}
