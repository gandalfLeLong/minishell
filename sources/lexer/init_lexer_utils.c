/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_lexer_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:37:50 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:37:53 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	skip_space(char *str, int ind)
{
	int	i;

	i = 0;
	while (str[ind + i] == 32 || (str[ind + i] >= 9 && str[ind + i] <= 13))
		i++;
	return (i);
}

int	verif_quote(char *str)
{
	int	i;
	int	sgl;
	int	db;

	sgl = 0;
	db = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == 34)
			db++;
		if (str[i] == 39)
			sgl++;
		if (str[i] == 39 && db % 2 != 0)
			sgl--;
		if (str[i] == 34 && sgl % 2 != 0)
			db--;
		i++;
	}
	if (sgl % 2 != 0 || db % 2 != 0)
		return (printf("Error: invalid quote\n"), 1);
	return (0);
}

int	verif_lexer(t_lexer *lexer)
{
	if (!lexer)
		return (1);
	return (0);
}
