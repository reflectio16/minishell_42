/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils_02.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/28 17:05:39 by meelma            #+#    #+#             */
/*   Updated: 2025/11/28 17:05:51 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

static bool	create_redirect_token(t_token **tokens, char *value,
		t_token_type type)
{
	if (!value)
		return (false);
	if (!append_token(tokens, value, type))
		return (false);
	return (true);
}

/*
** @brief Handles less than token for input redirection and heredoc
** @param tokens: Double pointer to token list to append to
** @param input: The input string being processed
** @param i: Pointer to current index in input string
** @return true on success, false on memory allocation failure
** @note Processes '<' as T_REDIR_IN or '<<' as T_HEREDOC
*/
bool	handle_less_than(t_token **tokens, const char *input, int *i)
{
	char			*val;
	int				advance;
	char			*less_msg;
	t_token_type	type;

	less_msg = "minishell: syntax error near unexpected token `<'\n";
	if (input[*i + 1] == '<')
	{
		if (input[*i + 2] == '<')
			return (ft_putstr_fd(less_msg, STDERR_FILENO), false);
		val = ft_strdup("<<");
		advance = 2;
		type = T_HEREDOC;
	}
	else
	{
		val = ft_strdup("<");
		advance = 1;
		type = T_REDIR_IN;
	}
	if (!create_redirect_token(tokens, val, type))
		return (false);
	*i += advance;
	return (true);
}

/*
** @brief Handles greater than token for output redirection and append
** @param tokens: Double pointer to token list to append to
** @param input: The input string being processed
** @param i: Pointer to current index in input string
** @return true on success, false on memory allocation failure
** @note Processes '>' as T_REDIR_OUT or '>>' as T_APPEND
*/
bool	handle_grater_than(t_token **tokens, const char *input, int *i)
{
	char			*grater_msg;
	int				advance;
	char			*val;
	t_token_type	type;

	grater_msg = "minishell: syntax error near unexpected token `>'\n";
	if (input[*i + 1] == '>')
	{
		if (input[*i + 2] == '>')
			return (ft_putstr_fd(grater_msg, STDERR_FILENO), false);
		val = ft_strdup(">>");
		advance = 2;
		type = T_APPEND;
	}
	else
	{
		val = ft_strdup(">");
		advance = 1;
		type = T_REDIR_OUT;
	}
	if (!create_redirect_token(tokens, val, type))
		return (false);
	*i += advance;
	return (true);
}
