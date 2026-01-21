/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/03 12:24:31 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:02:46 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_parser(t_data *data)
{
	t_cmd	*tmp;
	t_cmd	*cmd;

	cmd = data->cmd;
	while (cmd)
	{
		tmp = cmd;
		if (cmd->str)
			free(cmd->str);
		free_tab(cmd->arg);
		free_redir(cmd->redir, tmp->nb_redir);
		cmd = cmd->next;
		free(tmp);
	}
}

void	free_env_2(t_env *env)
{
	t_env	*tmp;

	if (!env)
		return ;
	while (env)
	{
		tmp = env;
		if (env->name)
			free(env->name);
		if (env->value)
			free(env->value);
		env = env->next;
		free(tmp);
	}
}

void	dump_truck(t_data *data, char *err_code, int value)
{
	if (err_code)
		printf("%s", err_code);
	free_parser(data);
	free_env_2(data->env);
	free_exec_data(data->exec_data);
	exit(value);
}
