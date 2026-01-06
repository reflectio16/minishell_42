/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_exit.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 13:41:04 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:00:28 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Checks if string contains only numeric characters
** @param s: String to validate
** @return 1 if numeric, 0 if contains non-numeric characters
** @note Allows optional leading + or - sign
*/
static int	is_numeric(const char *s)
{
	int	i;

	i = 0;
	if (s[i] == '+' || s[i] == '-')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (!ft_isdigit(s[i]))
			return (0);
		i++;
	}
	return (1);
}

/*
** @brief Exits the shell (builtin command)
** @param argv: Array of command arguments
** @param sh: Shell structure with exit status
** @return Exits program with appropriate status code
** @note Validates numeric argument and handles error cases
*/
int	builtin_exit(char **argv, t_shell *sh)
{
	if (isatty(STDIN_FILENO))
		ft_putstr_fd("exit\n", STDERR_FILENO);
	if (!argv[1])
	{
		sh->should_exit = 1;
		sh->exit_code = sh->last_status % 256;
		return (0);
	}
	if (!is_numeric(argv[1]))
	{
		ft_putstr_fd("minishell: exit: ", STDERR_FILENO);
		ft_putstr_fd(argv[1], STDERR_FILENO);
		ft_putstr_fd(": numeric argument required\n", STDERR_FILENO);
		sh->should_exit = 1;
		sh->exit_code = 2;
		return (2);
	}
	if (argv[2])
	{
		ft_putstr_fd("minishell: exit: too many arguments\n", STDERR_FILENO);
		return (1);
	}
	sh->should_exit = 1;
	sh->exit_code = ft_atoi(argv[1]) % 256;
	return (0);
}
