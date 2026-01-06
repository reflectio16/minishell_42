/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   apply_redirections.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 16:46:46 by meelma            #+#    #+#             */
/*   Updated: 2025/12/04 16:59:48 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Opens input file for redirection
** @param r: Redirection structure with filename
** @return File descriptor or -1 on error
** @note Duplicates file descriptor to stdin
*/
static int	open_infile(t_redir *r)
{
	int	fd;

	fd = open(r->filename, O_RDONLY);
	if (fd == -1)
		perror(r->filename);
	else
	{
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	return (fd);
}

/*
** @brief Opens output file for redirection
** @param r: Redirection structure with filename
** @param flags: Open flags for output file
** @return File descriptor or -1 on error
** @note Duplicates file descriptor to stdout
*/
static int	open_outfile(t_redir *r, int flags, t_cmd *cmd)
{
	int	fd;

	(void) cmd;
	fd = open(r->filename, flags, 0644);
	if (fd == -1)
		perror(r->filename);
	else
	{
		if (cmd->argv)
			dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	return (fd);
}

static int	apply_input_redir(t_redir *r)
{
	int	fd;

	if (r->type == T_REDIR_IN)
	{
		fd = open_infile(r);
		if (fd < 0)
			return (-1);
		dup2(fd, STDIN_FILENO);
		close(fd);
	}
	else if (r->type == T_HEREDOC)
	{
		dup2(r->heredoc_fd, STDIN_FILENO);
		close(r->heredoc_fd);
	}
	return (0);
}

static int	apply_output_redir(t_redir *r, t_cmd *cmd)
{
	int	fd;

	if (r->type == T_REDIR_OUT)
	{
		fd = open_outfile(r, O_WRONLY | O_CREAT | O_TRUNC, cmd);
		if (fd < 0)
			return (-1);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	else if (r->type == T_APPEND)
	{
		fd = open_outfile(r, O_WRONLY | O_CREAT | O_APPEND, cmd);
		if (fd < 0)
			return (-1);
		dup2(fd, STDOUT_FILENO);
		close(fd);
	}
	return (0);
}

int	apply_redirections(t_cmd *cmd, t_shell *sh)
{
	t_redir	*r;

	(void)sh;
	r = cmd->redirs;
	while (r)
	{
		if (r->type == T_REDIR_IN || r->type == T_HEREDOC)
		{
			if (apply_input_redir(r) < 0)
				return (-1);
		}
		else
		{
			if (apply_output_redir(r, cmd) < 0)
				return (-1);
		}
		r = r->next;
	}
	return (0);
}
