/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:06:27 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:06:31 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Creates a new token node
** @param value: Token string value
** @param type: Token type from enum
** @return New token node or NULL on allocation failure
*/
t_token	*new_token(char *value, t_token_type type)
{
	t_token	*tok;

	tok = malloc(sizeof(t_token));
	if (!tok)
	{
		free(value);
		return (NULL);
	}
	tok->value = value;
	tok->type = type;
	tok->next = NULL;
	return (tok);
}

/*
** @brief Adds new token node to the end of token list
** @param lst: Double pointer to token list head
** @param new: New token node to add
** @return void
*/
void	add_token(t_token **lst, t_token *new)
{
	t_token	*tmp;

	if (!lst || !new)
		return ;
	if (*lst == NULL)
	{
		*lst = new;
		return ;
	}
	tmp = *lst;
	while (tmp->next)
		tmp = tmp->next;
	tmp->next = new;
}

/*
** @brief Extracts a word token from input, respecting quotes
** @param input: The input string being processed
** @param i: Pointer to current index in input string
** @return New allocated substring containing the word
** @note Handles both single and double quoted sections
** @note Stops at special characters, spaces, or unquoted quotes
*/
char	*extract_word(const char *input, int *i)
{
	int		start;
	int		in_quote;
	char	quote_char;

	start = *i;
	in_quote = 0;
	quote_char = 0;
	while (input[*i])
	{
		if (!in_quote && is_special_char(input[*i]))
			break ;
		if (!in_quote && is_space(input[*i]))
			break ;
		if (!in_quote && (input[*i] == '"' || input[*i] == '\''))
		{
			in_quote = 1;
			quote_char = input[*i];
		}
		else if (in_quote && input[*i] == quote_char)
			in_quote = 0;
		(*i)++;
	}
	return (ft_substr(input, start, *i - start));
}

/*
** @brief Creates and appends token to token list
** @param tokens: Double pointer to token list
** @param value: Token string value
** @param type: Token type
** @return true on success, false on allocation failure
*/
bool	append_token(t_token **tokens, char *value, t_token_type type)
{
	t_token	*tok;

	tok = new_token(value, type);
	if (!tok)
		return (false);
	add_token(tokens, tok);
	return (true);
}
