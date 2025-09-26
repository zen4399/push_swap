/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: izen <izen@student.42tokyo.jp>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/01 16:17:02 by izen              #+#    #+#             */
/*   Updated: 2025/05/01 16:43:52 by izen             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	word_count(const char *s, char c)
{
	size_t	count;
	int		in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static void	free_all(char **split, size_t i)
{
	while (i > 0)
		free(split[--i]);
	free(split);
}

static char	*extract_word(const char *s, char c, size_t *start)
{
	size_t	end;
	char	*word;

	while (s[*start] && s[*start] == c)
		(*start)++;
	end = *start;
	while (s[end] && s[end] != c)
		end++;
	word = ft_substr(s, *start, end - *start);
	*start = end;
	return (word);
}

char	**ft_split(char const *s, char c)
{
	char	**split;
	size_t	i;
	size_t	start;
	size_t	words;
	char	*word;

	if (!s)
		return (NULL);
	words = word_count(s, c);
	split = ft_calloc(words + 1, sizeof(char *));
	if (!split)
		return (NULL);
	i = 0;
	start = 0;
	while (i < words)
	{
		word = extract_word(s, c, &start);
		if (!word)
		{
			free_all(split, i);
			return (NULL);
		}
		split[i++] = word;
	}
	return (split);
}
