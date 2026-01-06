/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:06:49 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:06:52 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Adds a word token to a command's argument list
** @param cmd: Command structure to add argument to
** @param token: Token containing the word value
** @return void
*/
void	handle_word_token(t_cmd *cmd, t_token *token)
{
	if (!cmd || !token)
		return ;
	add_arg(cmd, token->value);
}

/*
** @brief Processes redirection tokens and creates redirection nodes
** @param cmd: Command structure to add redirection to
** @param token: Double pointer to current token (advanced after processing)
** @return true if valid redirection, false if syntax error
*/
bool	handle_redir_token(t_cmd *cmd, t_token **token)
{
	t_token			*t;
	t_token_type	type_to_report;

	if (!token || !*token)
		return (false);
	t = *token;
	if (!t->next || t->next->type != T_WORD)
	{
		if (t->next)
			type_to_report = t->next->type;
		else
			type_to_report = NEWLINE;
		report_syntax_error(type_to_report);
		return (false);
	}
	add_redir(cmd, t->type, t->next->value);
	*token = t->next;
	return (true);
}

/*
** @brief Handles pipe tokens by creating new command in pipeline
** @param current: Double pointer to current command in pipeline
** @return true if valid pipe handled, false if syntax error
*/
bool	handle_pipe_token(t_cmd **current)
{
	t_cmd	*new;

	if (!current || !*current)
		return (false);
	new = new_cmd();
	if (!new)
		return (false);
	(*current)->next = new;
	*current = new;
	return (true);
}

/*
** @brief Initializes new command node when needed
** @param cmd_head: Double pointer to head of command list
** @param current: Double pointer to current command in pipeline
** @return void
** @note Called at start of every token processing loop in parse_tokens()
** @note Ensures there's always a current command to work with
*/
void	init_cmd(t_cmd **cmd_head, t_cmd **current)
{
	if (!*cmd_head)
	{
		*cmd_head = new_cmd();
		*current = *cmd_head;
	}
	else if (!*current)
	{
		*current = new_cmd();
	}
}
