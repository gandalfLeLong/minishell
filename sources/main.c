/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 09:33:11 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 13:13:14 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/minishell.h"

void	add_return_value(t_env *env, int i)
{
	char	*value;
	t_env	*current;

	value = ft_itoa(i);
	if (!value)
	{
		printf("Error: itoa\n");
		return ;
	}
	current = env;
	while (current->name[0] != '?')
		current = current->next;
	free(current->value);
	current->value = value;
}

static void	init_data(t_data *data)
{
	data->cmd = NULL;
	data->nb_cmd = 0;
	data->env = NULL;
	data->lexer = NULL;
	data->exec_data = NULL;
}

static void	loop_readline(t_data *data)
{
	char			*tmp;
	unsigned char	ret;

	tmp = NULL;
	while (1)
	{
		init_signals(0);
		data->str = readline("minishell: ");
		if (!data->str)
			sig_handler(SIGTERM);
		if (!ft_strlen(data->str))
			continue ;
		add_history(data->str);
		tmp = ft_strtrim(data->str, " \t\v");
		free(data->str);
		if (!tmp)
			continue ;
		data->str = tmp;
		if (init_lexer(&data->lexer, data->str, data))
			continue ;
		init_parser(data, &data->cmd, data->lexer);
		ret = exec(data);
		free(data->str);
		add_return_value(data->env, ret);
	}
}

int	main(int ac, char **av, char **envp)
{
	t_data	data;
	int		i;

	i = -1;
	(void)av;
	if (ac != 1)
	{
		printf("Error: arguments\n");
		exit (127);
	}
	init_data(&data);
	init_env(&data.env, envp, i);
	if (!envp[0])
		whithout_env(&data.env);
	loop_readline(&data);
	return (0);
}
