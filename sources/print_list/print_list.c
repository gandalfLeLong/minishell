/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   print_list.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:36:36 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:36:38 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

void	print_tab(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
	{
		printf("Error print_tab(NULL)\n");
		return ;
	}
	while (tab[i])
	{
		printf("%s\n", tab[i]);
		i++;
	}
}

void	print_list_redir(t_redir *redir)
{
	t_redir	*ptr;

	ptr = redir;
	while (ptr)
	{
		printf("Index = %d\n", ptr->i);
		printf("Token = %d\n", ptr->token);
		printf("File path = %s\n", ptr->file_path);
		ptr = ptr->next;
	}
}

void	print_list_cmd(t_data *data)
{
	int		i;
	t_cmd	*cmd_ptr;

	i = 0;
	cmd_ptr = data->cmd;
	while (cmd_ptr)
	{
		printf("---------------------\n");
		printf("INDEX CMD : %d\n", i);
		printf("INDEX BOUCLE : %d\n", i);
		printf("TAB DE CMD :\n%s\n", cmd_ptr->str);
		printf("OBJECT DE LA COMMANDE\n");
		if (cmd_ptr->arg)
			print_tab(cmd_ptr->arg);
		else
			printf("(NULL)\n");
		printf("NB REDIR : %d\n", cmd_ptr->nb_redir);
		printf("REDIR LIST :\n");
		print_list_redir(cmd_ptr->redir);
		cmd_ptr = cmd_ptr->next;
		i++;
	}
}

void	print_list_env(t_data *data)
{
	t_env	*ptr;

	ptr = data->env;
	printf("ENV :\n");
	while (ptr)
	{
		printf("NODE NAME : %s\n", ptr->name);
		printf("NODE VALUE : %s\n", ptr->value);
		printf("NODE TYPE : %d\n", ptr->i);
		ptr = ptr->next;
	}
}

void	print_list_lexer(t_data *data)
{
	t_lexer	*ptr;

	ptr = data->lexer;
	printf("LEXER :\n");
	while (ptr)
	{
		printf("INDEX = %d\n", ptr->i);
		printf("STR = %s\n", ptr->str);
		printf("Token = %d\n", ptr->token);
		ptr = ptr->next;
		printf("---------------------\n");
	}
}
