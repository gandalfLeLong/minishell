/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/11 11:44:15 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 13:13:46 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	exec_builtin(t_exec *exec_data)
{
	int		cp_stdin;
	int		cp_stdout;
	t_cmd	*cmd;

	cmd = get_cmd_node(exec_data);
	cp_stdin = dup(STDIN_FILENO);
	cp_stdout = dup(STDOUT_FILENO);
	if (init_redir(exec_data, cmd))
		return (dump_truck(exec_data->data, ERR_BUILTIN, -1), -1);
	apply_redir(exec_data);
	exec_data->last_ret_builtin = builtins_hub(exec_data);
	dup2(cp_stdin, STDIN_FILENO);
	dup2(cp_stdout, STDOUT_FILENO);
	close(cp_stdout);
	close(cp_stdin);
	exec_data->pids_list[exec_data->index] = PID_BUILTIN;
	return (0);
}

static int	single_exec(t_exec *exec_data)
{
	pid_t	id;

	if (exec_data->builtin)
		return (exec_builtin(exec_data));
	id = fork();
	if (id == -1)
		return (-1);
	if (id == 0)
		child_exec(exec_data);
	else
	{
		init_signals(3);
		exec_data->pids_list[0] = id;
	}
	return (0);
}

static int	fork_them_all(t_exec *exec_data)
{
	pid_t	id;

	if (exec_data->nb_cmd == 1)
		return (single_exec(exec_data));
	id = fork();
	if (id == -1)
		return (-1);
	if (id == 0)
		child_exec(exec_data);
	else
	{
		init_signals(3);
		exec_data->pids_list[exec_data->index] = id;
		close_pipes_parent(exec_data);
	}
	return (0);
}

int	exec(t_data *data)
{
	int		i;
	int		ret;
	t_exec	exec_data;

	i = 0;
	ret = 0;
	data->exec_data = &exec_data;
	if (init_exec_data(data, &exec_data))
		dump_truck(data, ERR_INIT_EXEC, -1);
	if (alloc_pipes(&exec_data))
		dump_truck(data, ERR_INIT_PIPES, -1);
	if (open_all_here_docs(&exec_data))
		dump_truck(data, ERR_HERE_DOC, -1);
	while (i < exec_data.nb_cmd)
	{
		if (init_cmd(&exec_data, i))
			dump_truck(data, ERR_INIT_CMD, -1);
		if (fork_them_all(&exec_data))
			dump_truck(data, ERR_FORK, -1);
		i++;
	}
	ret = wait_them_all(&exec_data);
	free_exec_data(&exec_data);
	return (ret);
}
