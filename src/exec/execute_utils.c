/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/01 19:35:56 by meelma            #+#    #+#             */
/*   Updated: 2025/12/04 16:55:32 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	check_path_access(char *path)
{
	DIR	*dir;

	dir = opendir(path);
	if (dir)
	{
		closedir(dir);
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putstr_fd(": Is a directory\n", STDERR_FILENO);
		return (126);
	}
	if (access(path, F_OK) == 0 && access(path, X_OK) == -1)
	{
		ft_putstr_fd("minishell: ", STDERR_FILENO);
		ft_putstr_fd(path, STDERR_FILENO);
		ft_putstr_fd(": Permission denied\n", STDERR_FILENO);
		return (126);
	}
	return (0);
}

int	validate_cmd(t_cmd *cmd, t_shell *sh)
{
	int	check_result;

	if (!cmd->argv || !cmd->argv[0])
	{
		sh->last_status = 0;
		return (0);
	}
	if (!cmd->argv[0])
	{
		sh->last_status = 0;
		return (0);
	}
	if (ft_strchr(cmd->argv[0], '/'))
	{
		check_result = check_path_access(cmd->argv[0]);
		if (check_result != 0)
		{
			sh->last_status = check_result;
			return (0);
		}
	}
	return (1);
}

void	init_child_ctx(t_child_ctx *child, t_cmd *head,
			int *prev_fd, int fd[2])
{
	child->head = head;
	child->prev_fd = prev_fd;
	child->fd[0] = fd[0];
	child->fd[1] = fd[1];
}

int	handle_empty_cmd(t_cmd *cmd, t_shell *sh)
{
	int	stdin_backup;
	int	stdout_backup;

	if (!cmd->argv || !cmd->argv[0])
	{
		stdin_backup = dup(STDIN_FILENO);
		stdout_backup = dup(STDOUT_FILENO);
		apply_redirections(cmd, sh);
		dup2(stdin_backup, STDIN_FILENO);
		dup2(stdout_backup, STDOUT_FILENO);
		close(stdin_backup);
		close(stdout_backup);
		sh->last_status = 0;
		return (1);
	}
	return (0);
}
