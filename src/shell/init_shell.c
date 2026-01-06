/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_shell.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:02:34 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:02:38 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/*
** @brief Counts the number of environment variables
** @param envp: Array of environment variable strings
** @return Number of environment variables
*/
static int	count_envp(char **envp)
{
	int	n;

	n = 0;
	while (envp[n])
		n++;
	return (n);
}

/*
** @brief Creates a duplicate of the environment variables array
** @param envp: Original environment variables array to duplicate
** @return New allocated copy of environment array or NULL on failure
** @note Each string in the array is individually duplicated
*/
static char	**dup_env(char **envp)
{
	int		i;
	int		count;
	char	**copy;

	count = count_envp(envp);
	copy = malloc(sizeof(char *) * (count + 1));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < count)
	{
		copy[i] = ft_strdup(envp[i]);
		if (!copy[i])
			return (NULL);
		i++;
	}
	copy[i] = NULL;
	return (copy);
}

/*
** @brief Initializes the shell structure with environment and state
** @param sh: Shell structure to initialize
** @param envp: Environment variables array from main
** @return 0 on success, -1 on memory allocation failure
** @note Duplicates environment and sets initial exit status to 0
*/
int	init_shell(t_shell *sh, char **envp)
{
	sh->envp = dup_env(envp);
	if (!sh->envp)
		return (-1);
	sh->last_status = 0;
	sh->last_child_pid = -1;
	sh->should_exit = 0;
	sh->exit_code = 0;
	return (0);
}
