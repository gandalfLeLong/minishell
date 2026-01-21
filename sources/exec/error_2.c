/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   error_2.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 10:46:43 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/27 13:41:43 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	free_lines(t_exec *exec_data)
{
	int	i;

	i = 0;
	if (!exec_data->all_paths)
	{
		free(exec_data->all_lines);
		return ;
	}
	while (exec_data->all_lines[i])
	{
		if (exec_data->all_lines[i])
			free(exec_data->all_lines[i]);
		i++;
	}
	free(exec_data->all_lines);
}

static void	free_pipes(t_exec *exec_data)
{
	int	i;

	i = 0;
	if (!exec_data->pipes)
		return ;
	while (i < exec_data->nb_cmd - 1)
	{
		free(exec_data->pipes[i]);
		i++;
	}
	if (exec_data->pipes)
		free(exec_data->pipes);
	exec_data->pipes = NULL;
}

void	free_tab(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
		return ;
	while (tab[i])
		free(tab[i++]);
	free(tab);
	tab = NULL;
}

void	free_exec_data(t_exec *exec_data)
{
	if (exec_data->pipes)
		free_pipes(exec_data);
	if (exec_data->all_lines)
		free_lines(exec_data);
	if (exec_data->env)
		free_tab(exec_data->env);
	if (exec_data->all_paths)
		free_tab(exec_data->all_paths);
	if (exec_data->pids_list)
		free(exec_data->pids_list);
}

void	free_redir(t_redir	*redir, int i)
{
	t_redir	*tmp;
	int		j;

	j = 0;
	while (j < i)
	{
		tmp = redir;
		free(redir->file_path);
		j++;
		redir = redir->next;
		free(tmp);
	}
}
