/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   echo.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:39:42 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 14:30:57 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static int	is_n(char *str)
{
	int	i;

	i = 1;
	if (str[0] != '-')
		return (0);
	else
	{
		while (str[i])
		{
			if (str[i] != 'n')
				return (0);
			i++;
		}
	}
	return (1);
}

static void	no_new_line(char **tab)
{
	int	i;
	int	j;

	j = 0;
	i = 1;
	while (tab[++i])
	{
		if (j == 0 && is_n(tab[i]))
			continue ;
		else
		{
			if (!tab[i + 1])
				put_str(tab[i], 0);
			else
				put_str(tab[i], 1);
			j = 1;
		}
	}
}

static void	new_line(char **tab)
{
	int	i;

	i = 1;
	while (tab[i][0] == '\0')
	{
		printf(" ");
		if (tab[i + 1])
			i++;
		else
			break ;
	}
	while (tab[i])
		printf("%s ", tab[i++]);
	printf("\n");
}

int	ft_check_first(char *str)
{
	int	i;

	i = 1;
	if (str[0] == '-')
	{
		while (str[i])
		{
			if (str[i] == 'n')
				i++;
			else
				break ;
		}
		if (str[i] == '\0')
			return (0);
	}
	return (1);
}

int	ft_echo(char **tab)
{
	if (tab[1] == NULL)
	{
		printf("\n");
		return (0);
	}
	if (!ft_check_first(tab[1]))
		no_new_line(tab);
	else
		new_line(tab);
	return (0);
}
