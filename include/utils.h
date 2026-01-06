/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:41:06 by meelma            #+#    #+#             */
/*   Updated: 2025/12/08 00:00:00 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef UTILS_H
# define UTILS_H

# include "types.h"

/* ------------------------- ENVIRONMENT FUNCTIONS -------------------------- */
/* env_utils.c */
int			set_env_var(char ***envp, const char *key, const char *value);
int			unset_env_var(char ***envp, const char *key);

/* env_utils_02.c */
char		*get_env_value(char **envp, const char *name);
int			count_env_vars(char **envp);
char		*build_env_var(const char *key, const char *value);

/* ---------------------------- GENERAL UTILS ------------------------------- */
/* general.c */
int			is_special_char(char c);
int			is_space(char c);
void		free_shell(t_shell *sh);
int			is_valid_key(const char *key);

/* expansion_utils.c */
char		*reverse_str(char *buf, int len);
char		*itoa_exit_status(int status);
char		*ft_strjoin_char(char *str, char c);

/* ---------------------------- ERROR FUNCTIONS ----------------------------- */
/* errors.c */
void		error(char *msg);

/* --------------------------- SHELL FUNCTIONS ------------------------------ */
/* init_shell.c */
int			init_shell(t_shell *sh, char **envp);

/* -------------------------- CLEANUP FUNCTIONS ----------------------------- */
/* cleanup.c */
void		free_tokens(t_token *tokens);
void		free_cmds(t_shell *sh, t_cmd *cmd);
void		child_cleanup(t_shell *sh, t_cmd *cmd);

/* --------------------------- DEBUG FUNCTIONS ------------------------------ */
/* debug_print.c */
void		print_redirs(t_redir *r);
void		print_commands(t_cmd *cmd);
void		print_tokens(t_token *tokens);

#endif