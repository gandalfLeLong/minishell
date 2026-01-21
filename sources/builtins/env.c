/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:39:48 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 11:03:56 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_env(char **tab, t_exec *exec)
{
	t_env	*current;

	if (tab[1] != NULL)
	{
		printf("Invalid command\n");
		return (1);
	}
	current = exec->data->env;
	while (current)
	{
		if (current->i == 0)
			printf("%s=%s\n", current->name, current->value);
		current = current->next;
	}
	return (0);
}
