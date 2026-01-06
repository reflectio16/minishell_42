/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:41:06 by meelma            #+#    #+#             */
/*   Updated: 2025/12/08 00:00:00 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <signal.h>
# include <stdbool.h>
# include <sys/types.h>

/* ---------------------------- MACRO DEFINITIONS --------------------------- */
# define HEREDOC_BUF 1024
# define DEFAULT_SOURCE
# define POSIX_C_SOURCE 200809L
# define READLINE_ACTIVE (-1)
# define NO_SIGNAL (0)

/* ---------------------------- GLOBAL VARIABLES ---------------------------- */
extern volatile sig_atomic_t	g_signal;

/* ----------------------------- ENUMERATIONS ------------------------------ */
typedef enum e_token_type
{
	T_WORD,
	T_PIPE,
	T_REDIR_IN,
	T_REDIR_OUT,
	T_APPEND,
	T_HEREDOC,
	T_NEWLINE
}	t_token_type;

/* --------------------------- STRUCTURE DEFINITIONS ------------------------ */
typedef struct s_token
{
	char			*value;
	t_token_type	type;
	struct s_token	*next;
}	t_token;

typedef struct s_redir
{
	int				type;
	char			*filename;
	int				heredoc_fd;
	struct s_redir	*next;
}	t_redir;

typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_cmd	*next;
}	t_cmd;

typedef struct s_shell
{
	char			**envp;
	int				last_status;
	int				last_child_pid;
	int				should_exit;
	int				exit_code;
}	t_shell;

typedef struct s_exec_ctx
{
	t_cmd			*cmd;
	t_shell			*sh;
	int				*prev_fd;
	int				fd[2];
	pid_t			pid;
}	t_exec_ctx;

typedef struct s_ctx
{
	char			quote;
	char			*result;
	t_shell			*sh;
}	t_ctx;

typedef struct s_child_ctx
{
	t_cmd			*cmd;
	t_cmd			*head;
	t_shell			*sh;
	int				*prev_fd;
	int				fd[2];
}	t_child_ctx;

#endif