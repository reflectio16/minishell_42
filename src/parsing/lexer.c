/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lexer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:06:37 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:06:40 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Extracts and processes word token from input
** @param tokens: Double pointer to token list
** @param input: Input string to process
** @param i: Pointer to current index in input
** @return true on success, false on allocation failure
** @note Extracts word, strips quotes, and adds as T_WORD token
*/
bool	add_word_token(t_token **tokens, const char *input, int *i, t_shell *sh)
{
	char	*raw;
	char	*processed;

	raw = extract_word(input, i);
	if (!raw)
		return (false);
	processed = process_quotes_and_vars(raw, sh);
	free(raw);
	if (!processed)
		return (false);
	if (processed[0] == '\0')
	{
		free(processed);
		return (true);
	}
	if (!append_token(tokens, processed, T_WORD))
	{
		free(processed);
		return (false);
	}
	return (true);
}

/*
** @brief Handles special characters identified by is_special()
** @param tokens: Double pointer to token list to append to
** @param input: The input string being processed
** @param i: Pointer to current index in input string
** @return true on success, false on memory allocation failure
** @note Processes pipes, redirection, and heredoc operators
** @note Advances index appropriately for single/double character tokens
*/
bool	add_special_token(t_token **tokens, const char *input, int *i)
{
	char	*val;

	val = NULL;
	if (input[*i] == '|')
	{
		val = ft_strdup("|");
		if (!val || !append_token(tokens, val, T_PIPE))
			return (false);
		(*i)++;
	}
	else if (input[*i] == '<')
		return (handle_less_than(tokens, input, i));
	else if (input[*i] == '>')
		return (handle_grater_than(tokens, input, i));
	return (true);
}

/*
** @brief Main lexer function - core state machine processing input
** @param tokens: Double pointer to token list to populate
** @param input: The input string to tokenize
** @return true on success, false on memory allocation failure
** @note Processes input character by character, skipping spaces
** @note Delegates to specialized functions for words and special tokens
** @note Cleans up tokens on failure to maintain memory safety
*/
bool	lexer(t_token **tokens, char *input, t_shell *sh)
{
	int	i;

	*tokens = NULL;
	i = 0;
	while (input[i])
	{
		if (is_space(input[i]))
			i++;
		else if (is_special_char(input[i]))
		{
			if (!add_special_token(tokens, input, &i))
				return (free_tokens(*tokens), false);
		}
		else
		{
			if (!add_word_token(tokens, input, &i, sh))
				return (free_tokens(*tokens), false);
		}
	}
	return (true);
}
