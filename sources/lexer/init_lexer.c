/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_lexer.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:34:53 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 11:56:11 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static void	*new_lex_node(char *str, t_token token, t_lexer **lexer)
{
	t_lexer	*new;
	t_lexer	*current;

	new = malloc(sizeof(t_lexer));
	if (!new)
		return (NULL);
	new->i = 0;
	new->str = str;
	new->token = token;
	new->next = NULL;
	new->prev = NULL;
	if (*lexer == NULL)
		*lexer = new;
	else
	{
		current = *lexer;
		while (current->next)
			current = current->next;
		current->next = new;
		new->prev = current;
	}
	return (new);
}

static int	init_lex_token_node(char *str, int i, t_lexer **lexer)
{
	if (str[i] == '|')
		return (new_lex_node(ft_substr(str, i, 1), 1, lexer), 1);
	if (str[i] == '>' && str[i + 1] == '>')
		return (new_lex_node(ft_substr(str, i, 2), 3, lexer), 2);
	if (str[i] == '>' && str[i + 1] != '>')
		return (new_lex_node(ft_substr(str, i, 1), 2, lexer), 1);
	if (str[i] == '<' && str[i + 1] == '<')
		return (new_lex_node(ft_substr(str, i, 2), 4, lexer), 2);
	if (str[i] == '<' && str[i + 1] != '<')
		return (new_lex_node(ft_substr(str, i, 1), 5, lexer), 1);
	return (0);
}

static int	init_lex_cmd_node(char *str, int i, t_lexer **lexer)
{
	int		j;
	char	c;

	j = 0;
	while (str[i + j] && str[i + j] != '|' && str[i + j] != '<'
		&& str[i + j] != '>' && skip_space(str, i + j) == 0)
	{
		if (str[i + j] == 34 || str[i + j] == 39)
		{
			c = str[i + j];
			j++;
			while (str[i + j] && str[i + j] != c)
				j++;
		}
		j++;
	}
	if (j > 0)
		new_lex_node(ft_substr(str, i, j), 0, lexer);
	return (j);
}

static void	init_lexer_node(t_lexer **lexer, char *str)
{
	int		i;
	int		j;
	t_lexer	*tmp;

	i = 0;
	*lexer = NULL;
	if (verif_quote(str))
		return ;
	while (str[i])
	{
		j = i;
		i += skip_space(str, i);
		i += init_lex_token_node(str, i, lexer);
		i += init_lex_cmd_node(str, i, lexer);
		if (j == i)
			i++;
	}
	tmp = *lexer;
	i = 0;
	while (tmp->next)
	{
		tmp->i = i++;
		tmp = tmp->next;
	}
	tmp->i = i;
}

int	init_lexer(t_lexer **lexer, char *str, t_data *data)
{
	init_lexer_node(lexer, str);
	if (check_lexer(lexer))
		return (1);
	init_expand(lexer, data);
	reorg_lexer(data);
	if (verif_lexer(*lexer))
		return (1);
	return (0);
}
