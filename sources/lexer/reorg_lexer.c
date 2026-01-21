/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reorg_lexer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:35:05 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:35:06 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	next_side(t_lexer **head, t_lexer *node)
{
	t_lexer	*tmp;

	tmp = node;
	*head = node->next;
	if (node->next)
		node->next->prev = NULL;
	free(tmp);
}

static void	prev_side(t_lexer *node)
{
	t_lexer	*tmp;

	tmp = node;
	if (node->prev)
		node->prev->next = node->next;
	if (node->next)
		node->next->prev = node->prev;
	free(tmp);
}

static void	two_side(t_lexer *node)
{
	t_lexer	*tmp;

	tmp = node;
	if (node->prev)
		node->prev->next = node->next;
	if (node->next)
		node->next->prev = node->prev;
	free(tmp);
}

void	reorg_lexer(t_data *data)
{
	t_lexer	*current;
	t_lexer	*next_node;

	current = data->lexer;
	while (current)
	{
		next_node = current->next;
		if (current->str == NULL)
		{
			if (current->prev == NULL && current->next != NULL)
				next_side(&data->lexer, current);
			else if (current->prev != NULL && current->next == NULL)
				prev_side(current);
			else if (current->prev != NULL && current->next != NULL)
				two_side(current);
			else
			{
				free(current);
				data->lexer = NULL;
				break ;
			}
		}
		current = next_node;
	}
}
