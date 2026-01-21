/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exit.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/13 15:45:27 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 11:40:23 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	ft_nb_arg(char **tab)
{
	int	i;

	i = 0;
	if (!tab)
		return (0);
	while (tab[i])
		i++;
	return (i);
}

static int	ft_check_numeric(char **tab)
{
	int		i;
	char	*str;

	if (!tab)
		return (0);
	if (!tab[1])
		return (0);
	i = 0;
	str = tab[1];
	while (str[i])
	{
		if ((str[i] > '9' || str[i] < '0') && (str[i] != '-' && str[i] != '+'))
			return (1);
		i++;
	}
	return (0);
}

static int	get_exit_status(t_exec *exec_data)
{
	int		ret;
	t_env	*env;

	ret = 0;
	env = exec_data->data->env;
	while (env)
	{
		if (!ft_strncmp(env->name, "?", 1))
			ret = ft_atoi(env->value);
		env = env->next;
	}
	return (ret);
}

static void	handle_numeric(t_exec *exec_data, int flag)
{
	printf("exit\n");
	printf("minishell: exit: numeric argument required\n");
	if (!flag)
		dump_truck(exec_data->data, NULL, 255);
}

int	ft_exit(t_exec *exec_data)
{
	int				flag_multi_cmd;
	unsigned char	exit_status;

	exit_status = get_exit_status(exec_data);
	flag_multi_cmd = 0;
	if (exec_data->nb_cmd > 1)
		flag_multi_cmd = 1;
	if (ft_check_numeric(exec_data->cmd_args))
		handle_numeric(exec_data, flag_multi_cmd);
	else if (ft_nb_arg(exec_data->cmd_args) > 2)
	{
		printf("exit\n");
		return (printf("minishell: exit: too many arguments\n"), 1);
	}
	else
	{
		if (exec_data->cmd_args[1])
			exit_status = ft_atoi(exec_data->cmd_args[1]);
		if (!flag_multi_cmd)
			dump_truck(exec_data->data, "exit\n", exit_status);
		else
			return (exit_status);
	}
	return (0);
}
