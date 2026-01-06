/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:27:11 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:01:15 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Saves stdin and stdout file descriptors
** @param backup: Array to store backup fds [stdin, stdout]
** @return 0 on success, -1 on failure
*/
static int	save_std_fds(int backup[2])
{
	backup[0] = dup(STDIN_FILENO);
	backup[1] = dup(STDOUT_FILENO);
	if (backup[0] == -1 || backup[1] == -1)
	{
		if (backup[0] != -1)
			close(backup[0]);
		if (backup[1] != -1)
			close(backup[1]);
		return (-1);
	}
	return (0);
}

/*
** @brief Restores stdin and stdout file descriptors
** @param backup: Array containing backup fds [stdin, stdout]
*/
static void	restore_std_fds(int backup[2])
{
	dup2(backup[0], STDIN_FILENO);
	dup2(backup[1], STDOUT_FILENO);
	close(backup[0]);
	close(backup[1]);
}

/*
** @brief Runs builtin command in parent process when appropriate
** @param cmd: Command to check and potentially execute
** @param sh: Shell structure for execution context
** @return 1 if builtin executed in parent, 0 otherwise
** @note Only runs single builtins that modify shell state
*/
static int	run_parent_builtin(t_cmd *cmd, t_shell *sh)
{
	int	std_backup[2];

	if (!cmd || cmd->next)
		return (0);
	if (!cmd->argv || !cmd->argv[0])
		return (0);
	if (!is_builtin(cmd->argv[0]) || !builtin_is_parent(cmd->argv[0]))
		return (0);
	if (save_std_fds(std_backup) == -1)
	{
		sh->last_status = 1;
		return (1);
	}
	if (apply_redirections(cmd, sh) == -1)
	{
		restore_std_fds(std_backup);
		sh->last_status = 1;
		return (1);
	}
	sh->last_status = exec_builtin_parent(cmd, sh);
	restore_std_fds(std_backup);
	return (1);
}

/*
** @brief Executes entire command pipeline
** @param cmds: Linked list of commands to execute
** @param sh: Shell structure with environment and state
** @return void
** @note Handles both builtins in parent and external commands in children
*/
void	execute_pipeline(t_cmd *cmds, t_shell *sh)
{
	int		prev_fd;
	t_cmd	*current;

	if (!cmds)
		return ;
	if (prepare_all_heredocs(cmds, sh) < 0)
	{
		sh->last_status = 1;
		return ;
	}
	if (run_parent_builtin(cmds, sh))
		return ;
	prev_fd = -1;
	current = cmds;
	while (current)
	{
		execute_command(current, sh, &prev_fd, cmds);
		current = current->next;
	}
	wait_pipeline(sh, &prev_fd);
}
