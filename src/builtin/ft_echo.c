/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_echo.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:00:06 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:00:10 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Prints echo arguments with proper spacing
** @param argv: Array of command arguments
** @param i: Starting index of arguments to print
** @return void
** @note Adds spaces between arguments but not after the last one
*/
void	echo_print_args(char **argv, int i)
{
	while (argv[i])
	{
		printf("%s", argv[i]);
		if (argv[i + 1])
			printf(" ");
		i++;
	}
}

/*
** @brief Echo command implementation (builtin)
** @param argv: Array of command arguments
** @return 0 on success
** @note Supports -n flag to suppress trailing newline
*/
int	builtin_echo(char **argv)
{
	int	i;
	int	n_flag;

	i = 1;
	n_flag = 0;
	if (!argv[1])
	{
		printf("\n");
		return (0);
	}
	while (argv[i] && ft_strncmp(argv[i], "-n", 2) == 0)
	{
		if (ft_strncmp(argv[i], "-n", 2) == 0)
		{
			n_flag = 1;
			i++;
		}
		else
			break ;
	}
	echo_print_args(argv, i);
	if (!n_flag)
		printf("\n");
	return (0);
}
