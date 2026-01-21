/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_expand.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:36:53 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:36:56 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	check_dol(char *str)
{
	int	dol;
	int	i;

	i = -1;
	dol = 0;
	while (str[++i])
		if (str[i] == '$')
			dol++;
	if (dol > 0)
		return (1);
	return (0);
}

static void	whith_quote(char *str, t_lexer *current, t_env *env)
{
	if (check_dol(str))
	{
		if (!current->prev || (current->prev && current->prev->token != 4))
		{
			quote_with_dol(str, current, env);
			return ;
		}
	}
	current->str = remove_quote(str);
}

static void	whithout_quote(t_lexer *current, char *str, t_env *env)
{
	if (check_dol(str))
		expand_dol(str, current, env);
}

static void	check_quote(t_lexer *current, char *str, t_env *env)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (is_quote(str[i]))
		{
			whith_quote(str, current, env);
			return ;
		}
		i++;
	}
	whithout_quote(current, str, env);
}

void	init_expand(t_lexer **lexer, t_data *data)
{
	t_lexer	*current;

	current = *lexer;
	while (current)
	{
		if (current->token == 0)
			check_quote (current, current->str, data->env);
		current = current->next;
	}
}
