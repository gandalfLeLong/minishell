/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_parser.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:35:32 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:35:33 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

char	*get_cmd(t_lexer *lexer, t_cmd	*cmd)
{
	t_lexer	*current;
	char	*str;

	current = lexer;
	str = NULL;
	while (current && current->token != 1 && str == NULL)
	{
		if (current->token == 0)
		{
			if (current->prev && current->prev->token < 2)
				str = ft_strdup(current->str);
			else if (!current->prev)
				str = ft_strdup(current->str);
			if (str)
				cmd->id_lexer_cmd = current->i;
		}
		current = current->next;
	}
	return (str);
}

char	**get_arg(t_lexer *lexer, int nb_arg, t_cmd *cmd)
{
	t_lexer	*current;
	char	**res;
	int		i;

	i = 1;
	current = lexer;
	res = malloc(sizeof(char *) * (nb_arg + 2));
	if (!res)
		return (printf("Error: malloc arg\n"), NULL);
	return (get_arg_second(current, cmd, res, i));
}

void	config_cmd(t_cmd **cmd, t_lexer *lexer)
{
	t_cmd	*current;
	int		nb_arg;

	current = *cmd;
	while (current)
	{
		current->str = get_cmd(lexer, current);
		nb_arg = get_nb_arg(lexer, current);
		current->arg = get_arg(lexer, nb_arg, current);
		current->nb_redir = check_nb_redir(lexer);
		if (current->nb_redir > 0)
			current->redir = get_redir(lexer, current->nb_redir);
		lexer = cross_lexer_node(lexer);
		current = current->next;
	}
}

void	*init_cmd_node(t_cmd **cmd)
{
	t_cmd	*new;
	t_cmd	*current;

	new = malloc(sizeof(t_cmd));
	if (!new)
		return (printf("Error: malloc cmd\n"), NULL);
	new->nb_redir = 0;
	new->str = NULL;
	new->id_lexer_cmd = -1;
	new->arg = NULL;
	new->redir = NULL;
	new->nb_redir = 0;
	new->next = NULL;
	new->prev = NULL;
	if (*cmd == NULL)
		*cmd = new;
	else
	{
		current = *cmd;
		while (current->next)
			current = current->next;
		current->next = new;
		new->prev = current;
	}
	return (NULL);
}

void	init_parser(t_data *data, t_cmd **cmd, t_lexer *lexer)
{
	int		i;

	i = count_pipe(lexer);
	data->nb_cmd = i - 1;
	*cmd = NULL;
	while (--i)
		init_cmd_node(cmd);
	config_cmd(cmd, lexer);
	free_lexer(&data->lexer);
}
