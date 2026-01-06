/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_export.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 13:43:53 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:00:36 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Splits argument into key and value parts
** @param arg: Argument string to split
** @param eq: Pointer to equal sign position
** @param key: Pointer to store key part
** @param value: Pointer to store value part
** @return void
** @note Handles both key=value and key-only formats
*/
static void	split_key_value(char *arg, char **eq, char **key, char **value)
{
	*eq = ft_strchr(arg, '=');
	if (!(*eq))
	{
		*key = arg;
		*value = "";
	}
	else
	{
		**eq = '\0';
		*key = arg;
		*value = *eq + 1;
	}
}

/*
** @brief Handles invalid identifier error for export
** @param key: Invalid key that caused the error
** @param eq: Equal sign position to restore if needed
** @return 1 indicating error status
** @note Prints error message and restores original string
*/
static int	export_invalid_identifier(char *key, char *eq)
{
	ft_putstr_fd("minishell: export: `", STDERR_FILENO);
	ft_putstr_fd(key, STDERR_FILENO);
	ft_putstr_fd("`: not a valid identifier\n", STDERR_FILENO);
	if (eq)
		*eq = '=';
	return (1);
}

/*
** @brief Prints all environment variables in export format
** @param sh: Shell structure with environment
** @return 0 on success
** @note Displays variables as 'declare -x KEY=VALUE'
*/
static int	print_export_list(t_shell *sh)
{
	int	i;

	i = 0;
	while (sh->envp[i])
	{
		printf("declare -x %s\n", sh->envp[i]);
		i++;
	}
	return (0);
}

/*
** @brief Processes single export argument
** @param sh: Shell structure to modify environment
** @param arg: Argument string to process
** @return 0 on success, 1 on invalid identifier
** @note Validates key and sets environment variable
*/
static int	export_single_arg(t_shell *sh, char *arg)
{
	char	*eq;
	char	*key;
	char	*value;

	split_key_value(arg, &eq, &key, &value);
	if (!is_valid_key(key))
		return (export_invalid_identifier(key, eq));
	set_env_var(&sh->envp, key, value);
	if (eq)
		*eq = '=';
	return (0);
}

/*
** @brief Sets or displays environment variables (builtin command)
** @param argv: Array of command arguments
** @param sh: Shell structure containing environment
** @return 0 on success, 1 if any invalid identifiers encountered
** @note Without arguments, displays all variables in export format
*/
int	builtin_export(char **argv, t_shell *sh)
{
	int	i;
	int	status;

	if (!argv[1])
		return (print_export_list(sh));
	i = 1;
	status = 0;
	while (argv[i])
	{
		if (export_single_arg(sh, argv[i]) != 0)
			status = 1;
		i++;
	}
	return (status);
}
