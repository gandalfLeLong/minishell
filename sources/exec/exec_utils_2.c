/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_utils_2.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/29 14:34:48 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/29 14:44:46 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	do_exec_builtin(t_exec *exec_data, t_cmd *cmd_node)
{
	int	ret;

	ret = 0;
	if (init_redir(exec_data, cmd_node))
		dump_truck(exec_data->data, ERR_CHILD, -1);
	apply_redir(exec_data);
	ret = builtins_hub(exec_data);
	exit(ret);
}

void	do_exec_cmd_null(t_exec *exec_data, t_cmd *cmd_node)
{
	if (init_redir(exec_data, cmd_node))
		close_pipes_child(exec_data);
	if (cmd_node->str)
	{
		if (exec_data->all_paths)
			printf(ERR_CMD_UNFOUND, cmd_node->str);
		else
			printf(ERR_NO_FILE, cmd_node->str);
	}
	exit(127);
}
