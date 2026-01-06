/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/10 13:41:06 by meelma            #+#    #+#             */
/*   Updated: 2025/12/08 00:00:00 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef LEXER_H
# define LEXER_H

# include "types.h"

/* ----------------------------- LEXER FUNCTIONS ---------------------------- */
/* lexer.c */
bool		add_special_token(t_token **tokens, const char *input, int *i);
bool		add_word_token(t_token **tokens, const char *input, int *i,
				t_shell *sh);
bool		lexer(t_token **tokens, char *input, t_shell *sh);

/* lexer_utils.c */
char		*extract_word(const char *input, int *i);
t_token		*new_token(char *value, t_token_type type);
void		add_token(t_token **lst, t_token *new);
bool		append_token(t_token **tokens, char *value, t_token_type type);

/* lexer_utils_02.c */
bool		handle_less_than(t_token **tokens, const char *input, int *i);
bool		handle_grater_than(t_token **tokens, const char *input, int *i);

/* quote_utils.c */
char		*process_quotes_and_vars(const char *str, t_shell *sh);

/* quote_utils_02.c */
char		*append_char_to_str(char *str, char c);
char		*append_str_to_str(char *str, char *to_append);

/* --------------------------- PARSING FUNCTIONS ---------------------------- */
/* parser.c */
t_cmd		*parse_tokens(t_shell *sh, t_token *tokens);

/* parse_input.c */
void		handle_word_token(t_cmd *cmd, t_token *token);
bool		handle_redir_token(t_cmd *cmd, t_token **token);
bool		handle_pipe_token(t_cmd **current);
void		init_cmd(t_cmd **cmd_head, t_cmd **current);
void		report_syntax_error(t_token_type token_type);
char		*get_token_error_string(t_token_type token_type);

/* parser_utils.c */
t_cmd		*new_cmd(void);
void		add_arg(t_cmd *cmd, char *arg);
void		add_redir(t_cmd *cmd, t_token_type type, char *file);

# endif