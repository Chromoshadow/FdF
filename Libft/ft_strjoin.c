/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strjoin.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 15:37:00 by mlaurent          #+#    #+#             */
/*   Updated: 2025/01/10 15:38:27 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strjoin(char const *s1, char const *s2)
{
	char	*concat;
	int		size;
	int		i;

	size = 0;
	concat = malloc(sizeof(char) * (ft_strlen(s1) + ft_strlen(s2)) + 1);
	if (concat == NULL)
		return (0);
	i = 0;
	while (s1[i] != '\0')
	{
		concat[size] = s1[i];
		size++;
		i++;
	}
	i = 0;
	while (s2[i] != '\0')
	{
		concat[size] = s2[i];
		size++;
		i++;
	}
	concat[size] = '\0';
	return (concat);
}
