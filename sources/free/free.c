/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:34:43 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:34:45 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	free_env(t_data *data)
{
	t_env	*lst;
	t_env	*next;

	lst = data->env;
	while (lst)
	{
		if (lst->name)
		{
			free(lst->name);
			lst->name = NULL;
		}
		if (lst->value)
		{
			free(lst->value);
			lst->value = NULL;
		}
	}
	lst = data->env;
	while (lst)
	{
		next = lst->next;
		free(lst);
		lst = next;
	}
}

void	free_lexer(t_lexer **lexer)
{
	t_lexer	*current;
	t_lexer	*next;

	if (!lexer || !*lexer)
		return ;
	current = *lexer;
	while (current)
	{
		next = current->next;
		if (current->str)
			free(current->str);
		free(current);
		current = next;
	}
	*lexer = NULL;
}
