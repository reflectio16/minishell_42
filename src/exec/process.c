/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 16:58:42 by meelma            #+#    #+#             */
/*   Updated: 2025/12/04 16:58:53 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static int	exec_builtin_in_child(t_child_ctx *ctx)
{
	int	status;

	if (!is_builtin(ctx->cmd->argv[0]))
		return (0);
	status = exec_builtin_child(ctx->cmd, ctx->sh);
	child_cleanup(ctx->sh, ctx->head);
	exit(status);
}

/*
** @brief Sets up pipes for child process execution
** @param cmd: Current command being executed
** @param prev_fd: Previous pipe file descriptor for input
** @param fd: Current pipe file descriptors
** @return void
** @note Handles input from previous command and output to next command
*/
static void	setup_pipes_child(t_cmd *cmd, int *prev_fd, int fd[2])
{
	if (*prev_fd != -1)
	{
		dup2(*prev_fd, STDIN_FILENO);
		close(*prev_fd);
	}
	if (cmd->next)
	{
		close(fd[0]);
		dup2(fd[1], STDOUT_FILENO);
		close(fd[1]);
	}
}

/*
** @brief Executes command in child process
** @param cmd: Command to execute
** @param sh: Shell structure with environment
** @param prev_fd: Previous pipe file descriptor
** @param fd: Current pipe file descriptors
** @return void - exits with command status
** @note Sets up signals, pipes, redirection and executes command
*/
void	child_process(t_cmd *cmd, t_shell *sh, t_child_ctx *ctx)
{
	ctx->cmd = cmd;
	ctx->sh = sh;
	setup_child_signals();
	setup_pipes_child(ctx->cmd, ctx->prev_fd, ctx->fd);
	if (apply_redirections(ctx->cmd, ctx->sh) == -1)
	{
		child_cleanup(ctx->sh, ctx->head);
		exit(1);
	}
	if (!ctx->cmd->argv || !ctx->cmd->argv[0])
	{
		child_cleanup(ctx->sh, ctx->head);
		exit(0);
	}
	exec_builtin_in_child(ctx);
	try_direct_exec(ctx);
	exec_from_path(ctx);
}

/*
** @brief Handles pipe cleanup in parent process
** @param cmd: Current command being processed
** @param prev_fd: Previous pipe file descriptor to update
** @param fd: Current pipe file descriptors to manage
** @return void
** @note Closes appropriate pipe ends and updates prev_fd for next command
*/
void	parent_process(t_cmd *cmd, int *prev_fd, int fd[2])
{
	if (*prev_fd != -1)
		close(*prev_fd);
	if (cmd->next)
	{
		close(fd[1]);
		*prev_fd = fd[0];
	}
	else
		*prev_fd = -1;
}
