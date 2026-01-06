/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 17:00:23 by meelma            #+#    #+#             */
/*   Updated: 2025/11/28 17:01:55 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Allocates buffer for heredoc input
** @return New allocated buffer or NULL on failure
** @note Buffer size defined by HEREDOC_BUF macro
*/
char	*alloc_heredoc_buf(void)
{
	char	*buf;

	buf = malloc(HEREDOC_BUF);
	if (!buf)
		return (NULL);
	buf[0] = '\0';
	return (buf);
}

/*
** @brief Writes a line to heredoc file descriptor
** @param fd: File descriptor to write to
** @param line: Line string to write
** @return 1 on success, 0 if line is NULL
** @note Frees the line after writing
*/
int	write_heredoc_line(int fd, char *line)
{
	if (!line)
		return (0);
	if (write(fd, line, ft_strlen(line)) == -1)
		error("write");
	free(line);
	return (1);
}

/*
** @brief Opens and applies heredoc redirection
** @param sh: Shell structure for heredoc handling
** @param r: Redirection structure with delimiter
** @param cmd_head: Command list head for cleanup in child
** @return 0 on success, -1 on error
** @note Manages heredoc process and stores fd in redir struct
*/
int	open_heredoc(t_shell *sh, t_redir *r, t_cmd *cmd_head)
{
	int	fd;

	fd = start_heredoc(sh, r->filename, cmd_head);
	if (fd == -1)
	{
		perror("heredoc");
		return (-1);
	}
	if (fd == -2)
		return (-1);
	r->heredoc_fd = fd;
	return (0);
}

int	prepare_all_heredocs(t_cmd *cmd, t_shell *sh)
{
	t_cmd	*head;
	t_redir	*r;

	head = cmd;
	while (cmd)
	{
		r = cmd->redirs;
		while (r)
		{
			if (r->type == T_HEREDOC)
			{
				if (open_heredoc(sh, r, head) < 0)
					return (-1);
			}
			r = r->next;
		}
		cmd = cmd->next;
	}
	return (0);
}
