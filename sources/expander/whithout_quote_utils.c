/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   whithout_quote_utils.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cmathot <cmathot@student.s19.be>           +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/07/15 14:39:10 by cmathot           #+#    #+#             */
/*   Updated: 2024/07/15 14:39:11 by cmathot          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/minishell.h"

int	concat_chain_2(char *dst, char *src)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (dst[i] != '\0')
		i++;
	if (src)
	{
		while (src[j])
			dst[i++] = src[j++];
	}
	else
		return (i);
	j = 0;
	while (dst[j] != '\0')
		j++;
	free(src);
	return (j);
}
