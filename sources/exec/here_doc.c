/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   here_doc.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/08 16:29:44 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/30 13:24:38 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	open_here_doc(const char *delim, char *doc_path)
{
	int		fd;
	char	*line;

	fd = open(doc_path, O_CREAT | O_TRUNC | O_RDWR, 0644);
	if (fd == -1)
		return (-1);
	while (1)
	{
		line = readline("heredoc> ");
		if (!line)
			return (close(fd), -1);
		if (!ft_strncmp(line, delim, ft_strlen(line) + 1))
		{
			free(line);
			break ;
		}
		write(fd, line, ft_strlen(line));
		write(fd, "\n", 1);
		free(line);
	}
	close(fd);
	fd = open(doc_path, O_RDONLY);
	return (fd);
}

void	open_here_doc_cmd(t_cmd *cmd, char *doc_path)
{
	int			flag;
	t_redir		*lst;

	if (!cmd->redir)
	{
		cmd->here_doc = -1;
		return ;
	}
	lst = cmd->redir;
	flag = 0;
	while (lst)
	{
		if (lst->token == LESS_LESS)
		{
			if (flag)
				close(cmd->here_doc);
			cmd->here_doc = open_here_doc(lst->file_path, doc_path);
			flag = 1;
		}
		lst = lst->next;
	}
	if (!flag)
		cmd->here_doc = -1;
	if (flag && cmd->here_doc == -1)
		cmd->here_doc = -2;
}

int	open_all_here_docs(t_exec *exec_data)
{
	int		i;
	char	*doc_path;
	t_cmd	*cmd;

	cmd = exec_data->cmd_lst;
	i = 0;
	if (!cmd || !exec_data->here_docs)
		return (0);
	while (cmd)
	{
		doc_path = ft_strjoin(PATH_HERE_DOC, ft_itoa(i));
		open_here_doc_cmd(cmd, doc_path);
		if (cmd->here_doc >= 0 || cmd->here_doc == -2)
		{
			exec_data->all_docs[i] = ft_strdup(doc_path);
			if (cmd->here_doc != -2)
				exec_data->here_docs[i] = cmd->here_doc;
			else
				exec_data->here_docs[i] = -2;
			i++;
		}
		cmd = cmd->next;
		free(doc_path);
	}
	return (0);
}

void	close_here_docs(t_exec *exec_data)
{
	int		i;

	i = 0;
	if (!exec_data->all_docs)
		return ;
	while (exec_data->all_docs[i])
	{
		if (exec_data->all_docs[i])
		{
			unlink(exec_data->all_docs[i]);
			free(exec_data->all_docs[i]);
			close(exec_data->here_docs[i]);
		}
		i++;
	}
	free(exec_data->all_docs);
	if (exec_data->here_docs)
		free(exec_data->here_docs);
}
