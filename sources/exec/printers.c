/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   printers.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/29 09:04:18 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 10:08:26 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	print_exec_data(t_exec *exec_data)
{
	printf("Nombre de cmd : %d\n", exec_data->nb_cmd);
	printf("Infile : %d\n", exec_data->infile);
	printf("Outfile : %d\n", exec_data->outfile);
	printf("Index : %d\n", exec_data->index);
	printf("Cmd line : %s\n", exec_data->cmd_line);
	printf("Cmd args : \n");
	print_tab(exec_data->cmd_args);
}
