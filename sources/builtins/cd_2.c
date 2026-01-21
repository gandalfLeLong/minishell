/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_2.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:40 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 11:10:20 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_path(char *str, char *src)
{
	char	*res;

	if (!src)
		return (ft_strjoin("/", str));
	res = ft_strjoin(src, "/");
	res = ft_strjoin(res, str);
	return (res);
}

int	go_enter(char *str, char **tab, t_env *env)
{
	int		i;
	char	*path;
	char	*act;

	i = 0;
	path = NULL;
	while (tab[i])
	{
		path = get_path(tab[i], path);
		if (access(path, F_OK))
			return (printf("cd: No such file or directory\n"), free(path), 1);
		if (access(path, X_OK))
			return (printf("cd: Permission denied\n"), free(path), 1);
		i++;
	}
	act = getcwd(NULL, 0);
	if (chdir(str) == -1)
	{
		perror(str);
		return (free(act), free(path), 1);
	}
	actual_pwd(env, act);
	free(path);
	free(act);
	return (0);
}

int	go_absolute(char *str, t_env *env)
{
	char	**tab;
	int		res;

	res = 0;
	tab = ft_split(str, '/');
	res = go_enter(str, tab, env);
	free_tab(tab);
	return (res);
}

int	check_absolute(char *str)
{
	if (str[0] && str[0] == '/')
		return (0);
	return (1);
}
