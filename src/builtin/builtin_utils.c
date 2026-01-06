/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 11:56:03 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 11:56:08 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Checks if a command is a builtin
** @param cmd: Command name to check
** @return 1 if builtin, 0 otherwise
** @note Checks against echo, pwd, cd, exit, env, export, unset
*/
int	is_builtin(char *cmd)
{
	if (!cmd)
		return (0);
	if (ft_strncmp(cmd, "echo", 5) == 0)
		return (1);
	if (ft_strncmp(cmd, "pwd", 4) == 0)
		return (1);
	if (ft_strncmp(cmd, "cd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd, "exit", 5) == 0)
		return (1);
	if (ft_strncmp(cmd, "env", 4) == 0)
		return (1);
	if (ft_strncmp(cmd, "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd, "unset", 6) == 0)
		return (1);
	return (0);
}

/*
** @brief Checks if builtin should execute in parent process
** @param cmd_name: Command name to check
** @return 1 if should run in parent, 0 otherwise
** @note cd, export, unset, exit must run in parent to affect shell state
*/
int	builtin_is_parent(char *cmd_name)
{
	if (!cmd_name)
		return (0);
	if (ft_strncmp(cmd_name, "cd", 3) == 0)
		return (1);
	if (ft_strncmp(cmd_name, "export", 7) == 0)
		return (1);
	if (ft_strncmp(cmd_name, "unset", 6) == 0)
		return (1);
	if (ft_strncmp(cmd_name, "exit", 5) == 0)
		return (1);
	return (0);
}

/*
** @brief Executes builtin commands in child process
** @param cmd: Command structure with arguments
** @param sh: Shell structure with environment
** @return Exit status of the builtin command
** @note Handles echo, pwd, env which don't affect shell state
*/
int	exec_builtin_child(t_cmd *cmd, t_shell *sh)
{
	if (!cmd || !cmd->argv || !cmd->argv[0])
		return (1);
	if (ft_strncmp(cmd->argv[0], "echo", 5) == 0)
		return (builtin_echo(cmd->argv));
	if (ft_strncmp(cmd->argv[0], "pwd", 4) == 0)
		return (builtin_pwd(cmd->argv));
	if (ft_strncmp(cmd->argv[0], "env", 4) == 0)
		return (builtin_env(cmd->argv, sh));
	return (127);
}

/*
** @brief Executes builtin commands in parent process
** @param cmd: Command structure with arguments
** @param sh: Shell structure with environment to modify
** @return Exit status of the builtin command
** @note Handles cd, export, unset, exit which modify shell state
*/
int	exec_builtin_parent(t_cmd *cmd, t_shell *sh)
{
	if (!cmd || !cmd->argv || !cmd->argv[0])
		return (1);
	if (ft_strncmp(cmd->argv[0], "cd", 3) == 0)
		return (builtin_cd(cmd->argv, sh));
	if (ft_strncmp(cmd->argv[0], "export", 7) == 0)
		return (builtin_export(cmd->argv, sh));
	if (ft_strncmp(cmd->argv[0], "unset", 6) == 0)
		return (builtin_unset(cmd->argv, sh));
	if (ft_strncmp(cmd->argv[0], "exit", 5) == 0)
		return (builtin_exit(cmd->argv, sh));
	return (127);
}
