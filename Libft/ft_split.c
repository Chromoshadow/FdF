/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 17:20:51 by mlaurent          #+#    #+#             */
/*   Updated: 2025/02/15 14:55:05 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	count_words(const char *s, char c)
{
	size_t	i;
	size_t	count;
	int		trigger;

	i = 0;
	count = 0;
	trigger = 0;
	while (s[i] != '\0')
	{
		if (s[i] != c && trigger == 0)
		{
			trigger = 1;
			count++;
		}
		else if (s[i] == c)
			trigger = 0;
		i++;
	}
	return (count);
}

static void	free_splited(char **splited, size_t j)
{
	while (j > 0)
	{
		free(splited[j - 1]);
		j--;
	}
}

static char	*ft_copy_word(const char *start, size_t len)
{
	size_t	i;
	char	*word;

	word = (char *)malloc(sizeof(char) * (len + 1));
	if (word == NULL)
		return (NULL);
	i = 0;
	while (i < len)
	{
		word[i] = start[i];
		i++;
	}
	word[len] = '\0';
	return (word);
}

static bool	ft_make_splited(char **splited, char const *s, char c)
{
	size_t		j;
	const char	*start;

	j = 0;
	while (*s != '\0')
	{
		if (*s != c)
		{
			start = s;
			while (*s != '\0' && *s != c)
				s++;
			splited[j] = ft_copy_word(start, s - start);
			if (splited[j] == NULL)
			{
				free_splited(splited, j);
				return (false);
			}
			j++;
		}
		else
			s++;
	}
	splited[j] = NULL;
	return (true);
}

char	**ft_split(char const *s, char c)
{
	char	**splited;
	size_t	word_count;

	if (s == NULL)
		return (NULL);
	word_count = count_words(s, c);
	splited = (char **)malloc(sizeof(char *) * (word_count + 1));
	if (splited == NULL)
		return (NULL);
	if (ft_make_splited(splited, s, c) == false)
	{
		free(splited);
		return (NULL);
	}
	return (splited);
}
