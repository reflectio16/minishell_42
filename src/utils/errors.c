/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:03:05 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:03:10 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Prints error message and exits with failure status
** @param msg: Error message to display via perror
** @return void - exits program with EXIT_FAILURE
*/
void	error(char *msg)
{
	perror(msg);
	exit(EXIT_FAILURE);
}

/*
** @brief Gets the string representation of a token for error messages
** @param token_type: The type of token to get string for
** @return String representation of the token
*/
char	*get_token_error_string(t_token_type token_type)
{
	if (token_type == T_PIPE)
		return ("|");
	else if (token_type == T_REDIR_IN)
		return ("<");
	else if (token_type == T_REDIR_OUT)
		return (">");
	else if (token_type == T_APPEND)
		return (">>");
	else if (token_type == T_HEREDOC)
		return ("<<");
	else
		return ("\\n");
}

/*
** @brief Reports syntax error with specific token
** @param token_type: Type of token that caused the error
** @return void
*/
void	report_syntax_error(t_token_type token_type)
{
	char	*error_token;

	error_token = get_token_error_string(token_type);
	ft_putstr_fd("minishell: syntax error near unexpected token `",
		STDERR_FILENO);
	ft_putstr_fd(error_token, STDERR_FILENO);
	ft_putstr_fd("'\n", STDERR_FILENO);
}
