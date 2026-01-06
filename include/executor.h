/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   executor.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:41:06 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:16:39 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef EXECUTOR_H
# define EXECUTOR_H

# include "types.h"

/* ------------------------- EXECUTION FUNCTIONS ---------------------------- */
/* execute_pipeline.c */
void		execute_pipeline(t_cmd *cmds, t_shell *sh);
void		wait_pipeline(t_shell *sh, int *prev_fd);

/* execute_cmd.c */
void		execute_command(t_cmd *cmd, t_shell *sh, int *prev_fd,
				t_cmd *cmd_head);

/* execute_utils.c */
int			validate_cmd(t_cmd *cmd, t_shell *sh);
void		init_child_ctx(t_child_ctx *child, t_cmd *head, int *prev_fd,
				int fd[2]);
int			handle_empty_cmd(t_cmd *cmd, t_shell *sh);

/* process.c */
void		child_process(t_cmd *cmd, t_shell *sh, t_child_ctx *ctx);
void		parent_process(t_cmd *cmd, int *prev_fd, int fd[2]);

/* process_utils.c */
void		setup_child_signals(void);
int			try_direct_exec(t_child_ctx *ctx);
void		exec_from_path(t_child_ctx *ctx);

/* apply_redirections.c */
int			apply_redirections(t_cmd *cmd, t_shell *sh);

/* -------------------------- HEREDOC FUNCTIONS ----------------------------- */
/* heredoc.c */
int			start_heredoc(t_shell *sh, char *limiter, t_cmd *cmd_head);

/* heredoc_utils.c */
int			open_heredoc(t_shell *sh, t_redir *r, t_cmd *cmd_head);
int			prepare_all_heredocs(t_cmd *cmd, t_shell *sh);
char		*alloc_heredoc_buf(void);
int			write_heredoc_line(int fd, char *line);

/* path_utils.c */
char		*ft_strjoin_free(char *s1, const char *s2);

/* -------------------------- SIGNAL FUNCTIONS ------------------------------ */
/* signals.c */
void		set_shell_ptr(t_shell *sh);
void		handle_sigint(int signo);
void		setup_signals(void);

#endif