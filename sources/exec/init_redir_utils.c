/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_redir_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 12:39:34 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 13:28:20 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	here_doc_in_redir(t_redir *redir)
{
	if (!redir)
		return (0);
	while (redir)
	{
		if (redir->token == LESS_LESS)
			return (1);
		redir = redir->next;
	}
	return (0);
}

int	size_redir_list(t_redir *redir)
{
	int	i;

	i = 0;
	if (!redir)
		return (0);
	while (redir)
	{
		if (redir->token != LESS_LESS)
			i++;
		redir = redir->next;
	}
	return (i);
}

void	close_unused_docs(t_exec *exec_data, int fd)
{
	int	i;

	i = 0;
	while (i < all_docs_size(exec_data->cmd_lst))
	{
		if (exec_data->here_docs[i] != fd)
			close(exec_data->here_docs[i]);
		i++;
	}
}

int	all_docs_size(t_cmd *cmd_lst)
{
	int	res;

	res = 0;
	if (!cmd_lst)
		return (0);
	while (cmd_lst)
	{
		if (here_doc_in_redir(cmd_lst->redir))
			res++;
		cmd_lst = cmd_lst->next;
	}
	return (res);
}
