/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redirs.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/30 17:47:06 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/01 13:26:14 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	one_cmd_redir(t_exec *exec_data)
{
	if (exec_data->infile != -1)
	{
		dup2(exec_data->infile, STDIN_FILENO);
		close(exec_data->infile);
	}
	if (exec_data->outfile != -1)
	{
		dup2(exec_data->outfile, STDOUT_FILENO);
		close(exec_data->outfile);
	}
}

static void	first_cmd_redir(t_exec *exec_data)
{
	if (exec_data->infile != -1)
	{
		dup2(exec_data->infile, STDIN_FILENO);
		close(exec_data->infile);
	}
	if (exec_data->outfile != -1)
	{
		dup2(exec_data->outfile, STDOUT_FILENO);
		close(exec_data->outfile);
	}
	else
	{
		dup2(exec_data->pipes[0][1], STDOUT_FILENO);
	}
	close_pipes_child(exec_data);
}

static void	last_cmd_redir(t_exec *exec_data)
{
	if (exec_data->infile != -1)
	{
		dup2(exec_data->infile, STDIN_FILENO);
		close(exec_data->infile);
	}
	else
	{
		dup2(exec_data->pipes[exec_data->index - 1][0], STDIN_FILENO);
	}
	if (exec_data->outfile != -1)
	{
		dup2(exec_data->outfile, STDOUT_FILENO);
		close(exec_data->outfile);
	}
	close_pipes_child(exec_data);
}

static void	cmd_redir(t_exec *exec_data)
{
	if (exec_data->infile != -1)
	{
		dup2(exec_data->infile, STDIN_FILENO);
		close(exec_data->infile);
	}
	else
	{
		dup2(exec_data->pipes[exec_data->index - 1][0], STDIN_FILENO);
	}
	if (exec_data->outfile != -1)
	{
		dup2(exec_data->outfile, STDOUT_FILENO);
		close(exec_data->outfile);
	}
	else
	{
		dup2(exec_data->pipes[exec_data->index][1], STDOUT_FILENO);
	}
	close_pipes_child(exec_data);
}

void	apply_redir(t_exec *exec_data)
{
	if (exec_data->nb_cmd == 1)
		return (one_cmd_redir(exec_data));
	if (exec_data->index == 0)
		return (first_cmd_redir(exec_data));
	else if (exec_data->index == exec_data->nb_cmd - 1)
		return (last_cmd_redir(exec_data));
	else
		return (cmd_redir(exec_data));
}
