/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_parser_utils.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:36:10 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:36:10 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	count_pipe(t_lexer *lexer)
{
	t_lexer	*current;
	int		i;

	i = 2;
	current = lexer;
	while (current)
	{
		if (current->token == 1)
			i++;
		current = current->next;
	}
	return (i);
}

int	check_nb_redir(t_lexer *lexer)
{
	int		i;
	t_lexer	*current;

	i = 0;
	current = lexer;
	while (current && current->token != 1)
	{
		if (current->token > 1)
			i++;
		current = current->next;
	}
	return (i);
}

t_lexer	*cross_lexer_node(t_lexer *lexer)
{
	if (lexer->next == NULL)
		return (lexer);
	while (lexer->next != NULL && lexer->token != 1)
		lexer = lexer->next;
	if (lexer->token == 1)
		lexer = lexer->next;
	return (lexer);
}

int	get_nb_arg(t_lexer *lexer, t_cmd *cmd)
{
	int		i;
	t_lexer	*current;

	current = lexer;
	i = 0;
	while (current && current->token != 1)
	{
		if (current->token == 0)
		{
			if (current->prev && current->prev->token == 0)
			{
				i++;
				if (current->i == cmd->id_lexer_cmd)
					i--;
			}
		}
		current = current->next;
	}
	return (i);
}

char	**get_arg_second(t_lexer *current, t_cmd *cmd, char **res, int i)
{
	int	j;

	res[0] = ft_strdup(cmd->str);
	while (current && current->token != 1)
	{
		j = i ;
		if (current->token == 0 && current->prev && current->prev->token == 0)
		{
			i++;
			if (current->i == cmd->id_lexer_cmd)
				i--;
		}
		if (j != i)
		{
			res[j] = ft_strdup(current->str);
			if (!current->next || current->next->token == 1)
				j++;
		}
		current = current->next;
	}
	res[j] = NULL;
	return (res);
}
