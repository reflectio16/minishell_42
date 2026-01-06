/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expansion_utils.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 19:19:45 by meelma            #+#    #+#             */
/*   Updated: 2025/11/26 19:21:36 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Reverses a string in place
** @param buf: The string buffer to reverse
** @param len: The length of the string to reverse
** @return Pointer to the reversed string (same buffer)
*/
char	*reverse_str(char *buf, int len)
{
	int		i;
	char	tmp;

	i = 0;
	while (i < len / 2)
	{
		tmp = buf[i];
		buf[i] = buf[len - i - 1];
		buf[len - i - 1] = tmp;
		i++;
	}
	return (buf);
}

/*
** @brief Converts exit status integer to string
** @param status: The exit status value to convert
** @return New allocated string containing the number
*/
char	*itoa_exit_status(int status)
{
	int		n;
	int		len;
	char	buf[12];

	if (status == 0)
		return (ft_strdup("0"));
	n = status;
	len = 0;
	while (n)
	{
		buf[len++] = '0' + (n % 10);
		n /= 10;
	}
	buf[len] = '\0';
	reverse_str(buf, len);
	return (ft_strdup(buf));
}

char	*ft_strjoin_char(char *str, char c)
{
	char	*new_str;
	int		len;

	if (!str)
		len = 0;
	else
		len = ft_strlen(str);
	new_str = malloc(len + 2);
	if (!new_str)
		return (NULL);
	if (str)
		ft_memcpy(new_str, str, len);
	new_str[len] = c;
	new_str[len + 1] = '\0';
	return (new_str);
}
