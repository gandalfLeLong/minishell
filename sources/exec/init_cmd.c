/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/28 10:25:38 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 14:14:58 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h" 

static int	get_path_cmd(t_exec *exec_data, t_cmd *cmd, int j)
{
	int		i;
	char	*line;

	i = 0;
	line = NULL;
	if (!exec_data->all_paths || !cmd->str)
		return (0);
	while (exec_data->all_paths[i])
	{
		line = ft_strjoin(exec_data->all_paths[i], cmd->str);
		if (!line)
			return (-1);
		if (!access(line, X_OK))
		{
			exec_data->cmd_line = line;
			exec_data->all_lines[j] = line;
			break ;
		}
		free(line);
		i++;
	}
	return (0);
}

static int	get_cmd_line(t_exec *exec_data, t_cmd *cmd, int i)
{
	if (!access(cmd->str, X_OK))
	{
		exec_data->cmd_line = ft_strdup(cmd->str);
		if (!exec_data->cmd_line)
			return (-1);
		exec_data->all_lines[i] = exec_data->cmd_line;
		return (0);
	}
	if (get_path_cmd(exec_data, cmd, i))
		return (-1);
	return (0);
}

static int	is_a_builtin(t_exec *exec_data, int i)
{
	exec_data->all_lines[i] = ft_strdup(exec_data->cmd_args[0]);
	if (!ft_strncmp(exec_data->cmd_args[0], "exit", 5))
		return (1);
	if (!ft_strncmp(exec_data->cmd_args[0], "env", 4))
		return (1);
	if (!ft_strncmp(exec_data->cmd_args[0], "export", 7))
		return (1);
	if (!ft_strncmp(exec_data->cmd_args[0], "unset", 6))
		return (1);
	if (!ft_strncmp(exec_data->cmd_args[0], "pwd", 4))
		return (1);
	if (!ft_strncmp(exec_data->cmd_args[0], "echo", 5))
		return (1);
	if (!ft_strncmp(exec_data->cmd_args[0], "cd", 3))
		return (1);
	return (0);
}

int	init_cmd(t_exec *exec_data, int i)
{
	int		j;
	t_cmd	*tmp;

	j = 0;
	tmp = exec_data->cmd_lst;
	while (j < i)
	{
		j++;
		tmp = tmp->next;
	}
	exec_data->cmd_line = NULL;
	exec_data->cmd_args = tmp->arg;
	exec_data->index = i;
	exec_data->builtin = 0;
	if (is_a_builtin(exec_data, i))
		exec_data->builtin = 1;
	else if (get_cmd_line(exec_data, tmp, i))
		return (-1);
	return (0);
}
