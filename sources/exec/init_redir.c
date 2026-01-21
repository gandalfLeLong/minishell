/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   redir.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/28 10:28:58 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 12:56:01 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	close_unused_fd(t_exec *exec, int *all_files, int n_redir)
{
	int	i;

	i = 0;
	while (i < n_redir)
	{
		if (all_files[i] != exec->infile && all_files[i] != exec->outfile)
			close(all_files[i]);
		i++;
	}
	free(all_files);
}

static int	open_outfile(t_redir *redir, t_exec *exec, int *all_files, int i)
{
	int	fd;

	fd = -1;
	if (redir->token == GREAT)
		fd = open(redir->file_path, O_WRONLY | O_CREAT | O_TRUNC, 0644);
	if (redir->token == GREAT_GREAT)
		fd = open(redir->file_path, O_WRONLY | O_CREAT | O_APPEND, 0644);
	if (fd == -1)
	{
		if (errno == EACCES)
			printf("minishell: %s: Permission denied\n", redir->file_path);
		else if (errno == ENOENT)
			printf(ERR_NO_FILE, redir->file_path);
		return (-1);
	}
	else
		all_files[i] = fd;
	exec->outfile = fd;
	return (0);
}

static int	open_infile(t_redir *redir, t_exec *exec, int *all_files, int i)
{
	exec->infile = open(redir->file_path, O_RDONLY);
	if (exec->infile == -1)
	{
		if (errno == EACCES)
			printf("minishell: %s: Permission denied\n", redir->file_path);
		else if (errno == ENOENT)
			printf(ERR_NO_FILE, redir->file_path);
		return (-1);
	}
	else
		all_files[i] = exec->infile;
	return (0);
}

static void	make_redir(t_exec *exec, t_cmd *cmd, int *all_files, int i)
{
	t_redir	*redirs;

	redirs = cmd->redir;
	if ((redirs->token == LESS || redirs->token == LESS_LESS))
	{
		if (redirs->token == LESS_LESS)
		{
			if (cmd->here_doc == -2)
				exit(0);
			exec->infile = cmd->here_doc;
		}
		else if (open_infile(redirs, exec, all_files, i))
		{
			close_unused_fd(exec, all_files, i);
			exit(1);
		}
	}
	if (redirs->token == GREAT || redirs->token == GREAT_GREAT)
	{
		if (open_outfile(redirs, exec, all_files, i))
		{
			close_unused_fd(exec, all_files, i);
			exit(1);
		}
	}
}

int	init_redir(t_exec *exec, t_cmd *cmd)
{
	int		i;
	int		*all_files;
	t_redir	*tmp;

	i = 0;
	close_unused_docs(exec, cmd->here_doc);
	all_files = malloc(sizeof(int) * size_redir_list(cmd->redir));
	if (!all_files)
		return (-1);
	tmp = cmd->redir;
	while (i < cmd->nb_redir)
	{
		make_redir(exec, cmd, all_files, i);
		cmd->redir = cmd->redir->next;
		i++;
	}
	cmd->redir = tmp;
	close_unused_fd(exec, all_files, size_redir_list(cmd->redir));
	if (exec->infile != cmd->here_doc && cmd->here_doc != -1)
		close(cmd->here_doc);
	return (0);
}
