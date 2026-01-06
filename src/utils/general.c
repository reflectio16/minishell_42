/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   general.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:03:43 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:03:16 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Checks if character is a special shell operator
** @param c: Character to check
** @return 1 if special character (|, <, >), 0 otherwise
*/
int	is_special_char(char c)
{
	return (c == '|' || c == '<' || c == '>');
}

/*
** @brief Checks if character is whitespace
** @param c: Character to check
** @return 1 if space or tab, 0 otherwise
*/
int	is_space(char c)
{
	return (c == ' ' || c == '\t');
}

/*
** @brief Frees shell structure and environment
** @param sh: Shell structure to free
** @return void
** @note Frees environment array and all its strings
*/
void	free_shell(t_shell *sh)
{
	int	i;

	if (!sh || !sh->envp)
		return ;
	i = 0;
	while (sh->envp[i])
	{
		free(sh->envp[i]);
		i++;
	}
	free(sh->envp);
}

/*
** @brief Validates environment variable key syntax
** @param key: Key string to validate
** @return 1 if valid, 0 if invalid
** @note valid keys: start with letter/underscore, contain only
** alphanumeric/underscore
*/
int	is_valid_key(const char *key)
{
	int	i;

	if (!key || !key[0])
		return (0);
	if (!ft_isalpha(key[0]) && key[0] != '_')
		return (0);
	i = 1;
	while (key[i])
	{
		if (!ft_isalnum(key[i]) && key[i] != '_')
			return (0);
		i++;
	}
	return (1);
}
