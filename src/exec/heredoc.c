/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heredoc.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 14:39:17 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:01:24 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Reads a single line from heredoc input
** @param tty_fd: File descriptor for /dev/tty
** @return Allocated string with the line or NULL on EOF/error
** @note Uses fixed buffer size defined by HEREDOC_BUF
*/
static char	*read_heredoc_line(int tty_fd)
{
	char	c;
	char	*buf;
	int		i;
	int		r;

	buf = alloc_heredoc_buf();
	if (!buf)
		return (NULL);
	i = 0;
	while (i < HEREDOC_BUF - 1)
	{
		r = read(tty_fd, &c, 1);
		if (r <= 0)
			break ;
		buf[i++] = c;
		if (c == '\n')
			break ;
	}
	if (i == 0)
		return (free(buf), NULL);
	buf[i] = '\0';
	return (buf);
}

/*
** @brief Main loop for heredoc child process
** @param fd: File descriptor to write heredoc content
** @param limiter: Heredoc delimiter string
** @param tty_fd: File descriptor for /dev/tty input
** @return void
** @note Reads lines until delimiter is encountered
*/
static void	heredoc_child_loop(int fd, char *limiter, int tty_fd)
{
	char	*line;
	size_t	len;

	len = ft_strlen(limiter);
	while (1)
	{
		write(tty_fd, "heredoc> ", 9);
		line = read_heredoc_line(tty_fd);
		if (!line)
		{
			write(STDERR_FILENO,
				"warning: here-document delimited by end-of-file\n", 48);
			break ;
		}
		if (ft_strncmp(line, limiter, len) == 0 && line[len] == '\n')
		{
			free(line);
			break ;
		}
		write_heredoc_line(fd, line);
	}
}

/*
** @brief Child process for heredoc execution
** @param fd: Pipe file descriptors for heredoc communication
** @param limiter: Heredoc delimiter string
** @param sh: Shell structure to clean up before exit
** @param cmd_head: Command list head to clean up before exit
** @return void - exits process when complete
** @note Sets up signal handling and manages heredoc loop
*/
static void	heredoc_child(int fd[2], char *limiter,
			t_shell *sh, t_cmd *cmd_head)
{
	int	tty_fd;

	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_IGN);
	close(fd[0]);
	tty_fd = open("/dev/tty", O_RDWR);
	if (tty_fd < 0)
	{
		close(fd[1]);
		free_cmds(sh, cmd_head);
		free_shell(sh);
		exit(1);
	}
	heredoc_child_loop(fd[1], limiter, tty_fd);
	close(tty_fd);
	close(fd[1]);
	free_cmds(sh, cmd_head);
	free_shell(sh);
	exit(0);
}

static int	handle_heredoc_parent(pid_t pid, int read_fd)
{
	int	status;

	signal(SIGINT, SIG_IGN);
	signal(SIGQUIT, SIG_IGN);
	waitpid(pid, &status, 0);
	signal(SIGINT, handle_sigint);
	signal(SIGQUIT, SIG_IGN);
	if (WIFSIGNALED(status) && WTERMSIG(status) == SIGINT)
	{
		write(STDOUT_FILENO, "\n", 1);
		g_signal = SIGINT;
		close(read_fd);
		return (-2);
	}
	return (read_fd);
}

int	start_heredoc(t_shell *sh, char *limiter, t_cmd *cmd_head)
{
	int		fd[2];
	pid_t	pid;

	if (pipe(fd) == -1)
		return (-1);
	pid = fork();
	if (pid < 0)
		return (close(fd[0]), close(fd[1]), -1);
	if (pid == 0)
		heredoc_child(fd, limiter, sh, cmd_head);
	close(fd[1]);
	return (handle_heredoc_parent(pid, fd[0]));
}
