/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_lexer.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:35:19 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:35:20 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	special_char(char c)
{
	if (c == '&' || c == ';' || c == '\\' || c == '`')
		return (1);
	if (c == '!' || c == '(' || c == ')')
		return (1);
	return (0);
}

int	quote(char *str)
{
	int		i;
	char	c;

	i = 0;
	c = 0;
	while (str[i])
	{
		if (is_quote(str[i]))
		{
			if (c == 0)
				c = str[i];
			else if (c == str[i])
				c = 0;
		}
		if (c == 0 && special_char(str[i]))
			return (1);
		i++;
	}
	return (0);
}

int	check_token(t_lexer *lexer)
{
	t_lexer	*current;

	current = lexer;
	while (current)
	{
		if (current->token > 1)
			if (current->next && current->next->token > 1)
				return (1);
		if (current->token == 1)
			if (current->next && current->next->token == 1)
				return (1);
		if (current->token > 0)
			if (current->next && current->next->token > 0)
				if (current->next->next && current->next->next->token > 0)
					return (1);
		current = current->next;
	}
	return (0);
}

int	check_lexer(t_lexer **lexer)
{
	t_lexer	*current;

	current = *lexer;
	if (!current)
		return (1);
	while (current)
	{
		if (current->next == NULL && current->token != 0)
			return (printf("Invalid cmd\n"), 1);
		if (check_valid_cmd(current->str))
			return (printf("Invalid cmd\n"), 1);
		if (check_token(current))
			return (printf("Invalid cmd\n"), 1);
		current = current->next;
	}
	return (0);
}

int	check_valid_cmd(char *str)
{
	if (quote(str))
		return (1);
	return (0);
}
