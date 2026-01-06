/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils_02.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 11:08:10 by meelma            #+#    #+#             */
/*   Updated: 2025/12/02 11:08:22 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Appends a character to a string
** @param str: Original string (will be freed)
** @param c: Character to append
** @return New string with character appended
*/
char	*append_char_to_str(char *str, char c)
{
	char	*result;
	char	temp[2];

	temp[0] = c;
	temp[1] = '\0';
	result = ft_strjoin(str, temp);
	free(str);
	return (result);
}

/*
** @brief Appends a string to another string
** @param str: Original string (will be freed)
** @param to_append: String to append
** @return New concatenated string
*/
char	*append_str_to_str(char *str, char *to_append)
{
	char	*result;

	result = ft_strjoin(str, to_append);
	free(str);
	return (result);
}
