/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_env.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 13:39:25 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:00:19 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Displays environment variables (builtin command)
** @param argv: Array of command arguments (unused)
** @param sh: Shell structure containing environment
** @return 0 on success
** @note Prints all environment variables to stdout
*/
int	builtin_env(char **argv, t_shell *sh)
{
	int	i;

	(void)argv;
	i = 0;
	while (sh->envp[i])
	{
		printf("%s\n", sh->envp[i]);
		i++;
	}
	return (0);
}
