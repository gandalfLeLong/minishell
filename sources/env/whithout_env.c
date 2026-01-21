/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   whithout_env.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:34:32 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:34:35 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	check_return(t_env *env)
{
	t_env	*current;

	current = env;
	while (current)
	{
		if (current->name[0] == '?')
			return (1);
		current = current->next;
	}
	return (0);
}

void	whithout_env(t_env **env)
{
	t_env	*new;
	t_env	*current;

	new = new_env_node(ft_strjoin("PWD=", getcwd(NULL, 0)));
	*env = new;
	current = *env;
	new = new_env_node(SHELLVL);
	current->next = new;
	new = new_env_node(UNDER);
	current->next->next = new;
	new = new_env_node(OLD);
	current->next->next->next = new;
	new = new_env_node(RETURN);
	current->next->next->next->next = new;
}
