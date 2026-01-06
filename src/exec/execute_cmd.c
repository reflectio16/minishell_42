/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_cmd.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:02:46 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:01:07 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../include/minishell.h"

/*
** @brief Opens pipe if command is part of pipeline
** @param cmd: Current command being executed
** @param fd: Pipe file descriptors to initialize
** @return 1 on success, 0 on pipe creation failure
*/
static int	open_pipe_if_needed(t_cmd *cmd, int fd[2])
{
	if (cmd->next)
	{
		if (pipe(fd) == -1)
		{
			perror("pipe");
			return (0);
		}
	}
	return (1);
}

/*
** @brief Forks child process for command execution
** @param fd: Pipe file descriptors for pipeline
** @param cmd: Command being forked
** @return Process ID of child or -1 on failure
** @note Cleans up pipes on fork failure
*/
static pid_t	fork_child(int fd[2], t_cmd *cmd)
{
	pid_t	pid;

	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		if (cmd->next)
		{
			close(fd[0]);
			close(fd[1]);
		}
	}
	return (pid);
}

/*
** @brief Handles parent process responsibilities after forking
** @param ctx: Execution context with process and shell data
** @return void
** @note Manages pipe cleanup and collects child exit status
*/
static void	handle_parent(t_exec_ctx *ctx)
{
	ctx->sh->last_child_pid = ctx->pid;
	if (*ctx->prev_fd != -1)
		close(*ctx->prev_fd);
	if (ctx->cmd->next)
		close(ctx->fd[1]);
	else
		*ctx->prev_fd = -1;
	if (ctx->cmd->next)
		*ctx->prev_fd = ctx->fd[0];
	else
		*ctx->prev_fd = -1;
}

/*
** @brief Executes single command in pipeline
** @param cmd: Command to execute
** @param sh: Shell structure with environment
** @param prev_fd: Previous pipe file descriptor for input
** @return void
** @note Handles pipe setup, forking, and process management
*/

void	execute_command(t_cmd *cmd, t_shell *sh, int *prev_fd, t_cmd *head)
{
	t_exec_ctx	ctx;
	t_child_ctx	child;

	if (handle_empty_cmd(cmd, sh) || !validate_cmd(cmd, sh))
		return ;
	ctx.cmd = cmd;
	ctx.sh = sh;
	ctx.prev_fd = prev_fd;
	if (!open_pipe_if_needed(cmd, ctx.fd))
		return ;
	ctx.pid = fork_child(ctx.fd, cmd);
	if (ctx.pid == -1)
		return ;
	if (ctx.pid == 0)
	{
		init_child_ctx(&child, head, prev_fd, ctx.fd);
		child_process(cmd, sh, &child);
	}
	else
		handle_parent(&ctx);
}
