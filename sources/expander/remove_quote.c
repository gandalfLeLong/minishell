/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   remove_quote.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ndessard <ndessard@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:38:03 by cmathot           #+#    #+#             */
/*   Updated: 2024/08/15 11:53:12 by ndessard         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

static char	*last_result(char *str)
{
	int		i;
	int		j;
	char	*res;

	i = -1;
	j = 0;
	while (str[++i])
		if (str[i] != -2)
			j++;
	res = malloc(sizeof(char) * (j + 1));
	if (!res)
		return (printf("Error: malloc remove quote\n"), NULL);
	i = 0;
	j = 0;
	while (str[i])
	{
		if (str[i] != -2)
		{
			res[j] = str[i];
			j++;
		}
		i++;
	}
	res[j] = '\0';
	return (free(str), res);
}

char	*void_result(char *str)
{
	char	*res;

	res = malloc(sizeof(char));
	res[0] = '\0';
	free(str);
	return (res);
}

char	*remove_quote(char *str)
{
	int		i;
	char	c;

	i = 0;
	c = 0;
	while (str[i])
	{
		if (str[i] == 34 || str[i] == 39)
		{
			if (c == 0)
			{
				c = str[i];
				str[i] = -2;
			}
			else if (c == str[i])
			{
				str[i] = -2;
				c = 0;
			}
		}
		i++;
	}
	if (ft_strlen(str) == 2)
		return (void_result(str));
	return (last_result(str));
}
