/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtins.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:41:06 by meelma            #+#    #+#             */
/*   Updated: 2025/12/08 00:00:00 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUILTINS_H
# define BUILTINS_H

# include "types.h"

/* ------------------------- BUILTIN FUNCTIONS ------------------------------ */
/* builtin_utils.c */
int			is_builtin(char *cmd);
int			builtin_is_parent(char *cmd_name);
int			exec_builtin_child(t_cmd *cmd, t_shell *sh);
int			exec_builtin_parent(t_cmd *cmd, t_shell *sh);

/* ft_echo.c */
void		echo_print_args(char **argv, int i);
int			builtin_echo(char **argv);

/* ft_pwd.c */
int			builtin_pwd(char **argv);

/* ft_cd.c */
int			builtin_cd(char **argv, t_shell *sh);

/* ft_env.c */
int			builtin_env(char **argv, t_shell *sh);

/* ft_export.c */
int			builtin_export(char **argv, t_shell *sh);

/* ft_unset.c */
int			builtin_unset(char **argv, t_shell *sh);

/* ft_exit.c */
int			builtin_exit(char **argv, t_shell *sh);

#endif