/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pipes.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/28 09:59:14 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/27 13:04:14 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	close_pipes_parent(t_exec *exec_data)
{
	if (exec_data->nb_cmd == 1)
		return ;
	if (exec_data->index > 0)
		close(exec_data->pipes[exec_data->index - 1][0]);
	if (exec_data->index < exec_data->nb_cmd - 1)
		close(exec_data->pipes[exec_data->index][1]);
}

void	close_pipes_child(t_exec *exec_data)
{
	int	i;

	i = exec_data->index;
	if (exec_data->nb_cmd == 1)
		return ;
	while (i < exec_data->nb_cmd - 1)
	{
		close(exec_data->pipes[i][0]);
		close(exec_data->pipes[i][1]);
		i++;
	}
}

static int	init_pipes(t_exec *exec_data)
{
	int	i;

	i = 0;
	while (i < exec_data->nb_cmd - 1)
	{
		if (pipe(exec_data->pipes[i]) == -1)
			return (-1);
		i++;
	}
	return (0);
}

int	alloc_pipes(t_exec *exec_data)
{
	int	i;

	i = 0;
	if (exec_data->nb_cmd == 1)
		return (0);
	exec_data->pipes = malloc(sizeof(int *) * (exec_data->nb_cmd - 1));
	if (!exec_data->pipes)
		return (-1);
	while (i < exec_data->nb_cmd - 1)
	{
		exec_data->pipes[i] = malloc(sizeof(int) * 2);
		if (!exec_data->pipes[i])
			return (-1);
		i++;
	}
	if (init_pipes(exec_data))
		return (-1);
	return (0);
}
