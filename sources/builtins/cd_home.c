/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cd_home.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:41:03 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:41:04 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	return_home(t_env *env)
{
	char	*pwd;
	char	*home;

	pwd = get_env(env, "PWD");
	home = get_env(env, "HOME");
	if (chdir(home))
		return (perror(home), 1);
	actual_pwd(env, pwd);
	free(home);
	free(pwd);
	return (0);
}
