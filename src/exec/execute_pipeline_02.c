/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   execute_pipeline_02.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/05 10:28:48 by meelma            #+#    #+#             */
/*   Updated: 2025/12/05 10:28:55 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Waits for all processes in pipeline to complete
** @param sh: Shell structure to update exit status
** @return void
** @note Handles both normal exits and signal terminations
*/
int	wait_for_children(t_shell *sh)
{
	int	status;
	int	sig;
	int	wpid;
	int	last_status;

	last_status = sh->last_status;
	while (1)
	{
		wpid = wait(&status);
		if (wpid <= 0)
			break ;
		if (wpid == sh->last_child_pid)
		{
			if (WIFEXITED(status))
				last_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
			{
				sig = WTERMSIG(status);
				last_status = 128 + sig;
				if (sig == SIGINT)
					write(1, "\n", 1);
			}
		}
	}
	return (last_status);
}

void	wait_pipeline(t_shell *sh, int *prev_fd)
{
	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	if (*prev_fd != -1)
	{
		close(*prev_fd);
		*prev_fd = -1;
	}
	sh->last_status = wait_for_children(sh);
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
}
