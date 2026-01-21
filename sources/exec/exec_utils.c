/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 11:45:44 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 13:16:46 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	get_ret(int status)
{
	int	ret;

	ret = 0;
	if (WIFEXITED(status))
		ret = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		ret = WTERMSIG(status);
		if (ret == 2)
			ret = 130;
		else if (ret == 3)
			ret = 131;
	}
	return (ret);
}

int	wait_them_all(t_exec *exec_data)
{
	int	i;
	int	ret;
	int	status;

	i = 0;
	ret = 0;
	while (i < exec_data->nb_cmd)
	{
		if (exec_data->pids_list[i] == PID_BUILTIN)
		{
			ret = exec_data->last_ret_builtin;
			i++;
			continue ;
		}
		waitpid(exec_data->pids_list[i], &status, 0);
		ret = get_ret(status);
		i++;
	}
	close_here_docs(exec_data);
	return (ret);
}

t_cmd	*get_cmd_node(t_exec *exec_data)
{
	int		i;
	t_cmd	*tmp;

	i = 0;
	tmp = exec_data->cmd_lst;
	while (i != exec_data->index)
	{
		i++;
		tmp = tmp->next;
	}
	return (tmp);
}

void	child_exec(t_exec *exec_data)
{
	t_cmd	*cmd_node;
	int		ret;

	ret = 0;
	init_signals(1);
	cmd_node = get_cmd_node(exec_data);
	if (exec_data->builtin)
		do_exec_builtin(exec_data, cmd_node);
	if (exec_data->cmd_line == NULL)
		do_exec_cmd_null(exec_data, cmd_node);
	if (init_redir(exec_data, cmd_node))
		dump_truck(exec_data->data, ERR_CHILD, -1);
	apply_redir(exec_data);
	if (execve(exec_data->cmd_line, exec_data->cmd_args, exec_data->env) == -1)
		exit(errno);
}

int	builtins_hub(t_exec *exec_data)
{
	char	*line;

	line = exec_data->cmd_args[0];
	if (!ft_strncmp(line, "exit", 5))
		return (ft_exit(exec_data));
	if (!ft_strncmp(line, "env", 4))
		return (ft_env(exec_data->cmd_args, exec_data));
	if (!ft_strncmp(line, "export", 7))
		return (ft_export(exec_data->cmd_args, exec_data));
	if (!ft_strncmp(line, "unset", 6))
		return (ft_unset(exec_data->cmd_args, exec_data));
	if (!ft_strncmp(line, "pwd", 4))
		return (ft_pwd(exec_data));
	if (!ft_strncmp(line, "echo", 5))
		return (ft_echo(exec_data->cmd_args));
	if (!ft_strncmp(line, "cd", 3))
		return (ft_cd(exec_data->cmd_args, exec_data->data->env));
	return (0);
}
