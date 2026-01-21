/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pwd.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:40:23 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:40:24 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	ft_pwd(t_exec *exec)
{
	char	*tmp;
	t_env	*current;

	current = exec->data->env;
	while (current)
	{
		if (!ft_strcmp(current->name, "PWD"))
			tmp = ft_strdup(current->value);
		current = current->next;
	}
	printf("%s\n", tmp);
	free(tmp);
	return (0);
}
