/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_parser_redir.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:35:46 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:35:47 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

t_token	get_redir_token(t_lexer *lexer, int i)
{
	t_lexer	*current;

	current = lexer;
	while (current && current->token != 1)
	{
		if (current->token > 1 && i == 0)
			return (current->token);
		else if (current->token > 1 && i != 0)
			i--;
		current = current->next;
	}
	return (0);
}

char	*get_redir_file(t_lexer *lexer, int i)
{
	t_lexer	*current;
	char	*res;

	current = lexer;
	while (current && current->token != 1)
	{
		if (current->token > 1 && i == 0)
		{
			res = ft_strdup(current->next->str);
			return (res);
		}
		else if (current->token > 1 && i != 0)
			i--;
		current = current->next;
	}
	return (NULL);
}

void	config_redir(t_lexer *lexer, t_redir **redir)
{
	t_redir	*current;
	t_lexer	*c_lexer;
	int		i;

	i = -1;
	c_lexer = lexer;
	current = *redir;
	while (current != NULL)
	{
		current->i = ++i;
		current->token = get_redir_token(c_lexer, i);
		current->file_path = get_redir_file(c_lexer, i);
		current = current->next;
	}
}

void	*init_redir_node(t_redir **redir)
{
	t_redir	*new;
	t_redir	*current;

	new = malloc(sizeof(t_redir));
	if (!new)
		return (printf("Error: malloc redir"), NULL);
	new->token = 0;
	new->file_path = NULL;
	new->next = NULL;
	new->prev = NULL;
	if (*redir == NULL)
		*redir = new;
	else
	{
		current = *redir;
		while (current->next)
			current = current->next;
		current->next = new;
		new->prev = current;
	}
	return (NULL);
}

t_redir	*get_redir(t_lexer *lexer, int nb_redir)
{
	t_redir	*res;

	res = NULL;
	while (nb_redir > 0)
	{
		init_redir_node(&res);
		nb_redir--;
	}
	config_redir(lexer, &res);
	return (res);
}
