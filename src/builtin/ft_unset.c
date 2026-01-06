/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_unset.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 13:57:50 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:00:51 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Unsets environment variables (builtin command)
** @param argv: Array of command arguments
** @param sh: Shell structure containing environment
** @return 0 on success, 1 if invalid identifiers encountered
** @note Validates keys before unsetting from environment
*/
int	builtin_unset(char **argv, t_shell *sh)
{
	int	i;
	int	status;

	if (!argv[1])
		return (0);
	i = 1;
	status = 0;
	while (argv[i])
	{
		if (!is_valid_key(argv[i]))
		{
			ft_putstr_fd("minishell: unset: `", STDERR_FILENO);
			ft_putstr_fd(argv[i], STDERR_FILENO);
			ft_putstr_fd("`: not a valid identifier\n", STDERR_FILENO);
			status = 1;
		}
		else
			unset_env_var(&sh->envp, argv[i]);
		i++;
	}
	return (status);
}
