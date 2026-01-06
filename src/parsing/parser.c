/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:07:09 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:07:13 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Validates if a command has valid redirections
** @param cmd: Command to validate
** @return true if redirections are valid, false otherwise
*/
static bool	has_valid_redirection(t_cmd *cmd)
{
	t_redir	*redir;
	char	*msg_newline;

	if (!cmd || !cmd->redirs)
		return (true);
	redir = cmd->redirs;
	msg_newline = "minishell: syntax error near unexpected token `newline'\n";
	while (redir)
	{
		if (!redir->filename || redir->filename[0] == '\0')
		{
			ft_putstr_fd(msg_newline, STDERR_FILENO);
			return (false);
		}
		redir = redir->next;
	}
	return (true);
}

/*
** @brief Validates if a command is meaningful (has command or redirections)
** @param cmd: Command to validate
** @return true if command has purpose, false if completely empty
*/

static bool	has_command_purpose(t_cmd *cmd)
{
	if (!cmd)
		return (false);
	if (cmd->argv)
		return (true);
	if (cmd->redirs)
		return (true);
	return (false);
}

/*
** @brief Validates entire command pipeline for syntax errors
** @param cmd_head: Head of command list
** @return true if valid, false if syntax error detected
*/
static bool	validate_pipeline(t_cmd *cmd_head)
{
	t_cmd	*current;
	char	*pipe_msg;
	char	*newline_msg;

	if (!cmd_head)
		return (true);
	pipe_msg = "minishell: syntax error near unexpected token `|'\n";
	newline_msg = "minishell: syntax error near unexpected token `newline'\n";
	current = cmd_head;
	while (current)
	{
		if (!has_valid_redirection(current))
			return (false);
		if (!has_command_purpose(current))
		{
			if (current->next)
				return (ft_putstr_fd(pipe_msg, STDERR_FILENO), false);
			else
				return (ft_putstr_fd(newline_msg, STDERR_FILENO), false);
		}
		current = current->next;
	}
	return (true);
}

/*
** @brief Main parsing engine that converts tokens into command structures
** @param tokens: Linked list of tokens from lexical analysis
** @return Linked list of commands with arguments and redirection, NULL on error
** @note Processes tokens into command pipeline with proper structure
** @note Handles words, redirection, and pipes to build command tree
*/
t_cmd	*parse_tokens(t_shell *sh, t_token *tokens)
{
	t_cmd	*cmd_head;
	t_cmd	*current;
	t_token	*t;

	cmd_head = NULL;
	current = NULL;
	t = tokens;
	while (t)
	{
		init_cmd(&cmd_head, &current);
		if (t->type == T_WORD)
			handle_word_token(current, t);
		else if (t->type == T_REDIR_IN || t->type == T_REDIR_OUT
			|| t->type == T_APPEND || t->type == T_HEREDOC)
		{
			if (!handle_redir_token(current, &t))
				return (free_cmds(sh, cmd_head), NULL);
		}
		else if (t->type == T_PIPE)
			handle_pipe_token(&current);
		t = t->next;
	}
	if (cmd_head && !validate_pipeline(cmd_head))
		return (free_cmds(sh, cmd_head), NULL);
	return (cmd_head);
}
