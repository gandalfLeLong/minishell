/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   unset_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:41:47 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:41:48 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	next_side_2(t_env **head, t_env *node)
{
	t_env	*tmp;

	tmp = node;
	*head = node->next;
	if (node->next)
		node->next->prev = NULL;
	free(tmp);
}

void	prev_side_2(t_env *node)
{
	t_env	*tmp;

	tmp = node;
	if (node->prev)
		node->prev->next = node->next;
	if (node->next)
		node->next->prev = node->prev;
	free(tmp);
}

void	two_side_2(t_env *node)
{
	if (node->prev)
		node->prev->next = node->next;
	if (node->next)
		node->next->prev = node->prev;
}
