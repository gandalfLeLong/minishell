/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_exec.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/28 09:59:51 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 13:28:04 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	put_slash(char **tab)
{
	int		i;
	char	*tmp;

	i = 0;
	while (tab[i])
	{
		tmp = tab[i];
		tab[i] = ft_strjoin(tab[i], "/");
		free(tmp);
		if (!tab[i])
			return (-1);
		i++;
	}
	return (0);
}

static int	get_paths(t_data *data, t_exec *exec_data)
{
	t_env	*tmp;

	tmp = data->env;
	if (!tmp)
		return (0);
	while (tmp)
	{
		if (!ft_strncmp(tmp->name, "PATH", 4))
		{
			exec_data->all_paths = ft_split(tmp->value, ':');
			if (!exec_data->all_paths)
				return (-1);
			if (put_slash(exec_data->all_paths))
				return (-1);
			break ;
		}
		tmp = tmp->next;
	}
	return (0);
}

static void	init_exec_data_2(t_data *data, t_exec *exec_data)
{
	exec_data->index = -1;
	exec_data->nb_cmd = data->nb_cmd ;
	exec_data->infile = -1;
	exec_data->outfile = -1;
	exec_data->pipes = NULL;
	exec_data->cmd_line = NULL;
	exec_data->cmd_args = NULL;
	exec_data->all_paths = NULL;
	exec_data->data = data;
}

int	init_exec_data(t_data *data, t_exec *exec_data)
{
	init_exec_data_2(data, exec_data);
	exec_data->here_docs = malloc(sizeof(int) * all_docs_size(data->cmd) + 1);
	if (!exec_data->here_docs)
		return (-1);
	exec_data->all_docs = malloc(sizeof(char *) * all_docs_size(data->cmd) + 1);
	if (!exec_data->all_docs)
		return (-1);
	exec_data->all_docs[all_docs_size(data->cmd)] = NULL;
	if (get_paths(data, exec_data))
		return (-1);
	if (convert_env(data, exec_data))
		return (-1);
	exec_data->pids_list = malloc(sizeof(pid_t) * exec_data->nb_cmd);
	if (!exec_data->pids_list)
		return (-1);
	exec_data->all_lines = malloc(sizeof(char *) * (exec_data->nb_cmd + 1));
	if (!exec_data->all_lines)
		return (-1);
	exec_data->all_lines[exec_data->nb_cmd] = NULL;
	exec_data->cmd_lst = data->cmd;
	exec_data->data = data;
	return (0);
}
