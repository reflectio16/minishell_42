/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   quote_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:05:28 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:05:32 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Extracts variable name from string
** @param str: Input string
** @param pos: Pointer to current position (will be updated)
** @return Allocated string with variable name
*/
static char	*extract_var_name(const char *str, int *pos)
{
	int		start;
	int		end;

	start = *pos + 1;
	end = start;
	if (str[end] == '?')
		end++;
	else
	{
		while (ft_isalnum(str[end]) || str[end] == '_')
			end++;
	}
	*pos = end;
	return (ft_substr(str, start, end - start));
}

/*
** @brief Expands a variable in proper quote context
** @param str: Input string
** @param pos: Pointer to current position
** @param sh: Shell structure for env vars
** @param quote: Current quote state
** @return Expanded variable value
*/
static char	*expand_var_in_context(const char *str, int *pos, t_shell *sh,
		char quote)
{
	char	*var_name;
	char	*var_value;
	char	*result;

	if (quote == '\'')
		return (append_char_to_str(ft_strdup(""), str[(*pos)++]));
	var_name = extract_var_name(str, pos);
	if (!var_name)
		return (NULL);
	if (ft_strcmp(var_name, "?") == 0)
		var_value = itoa_exit_status(sh->last_status);
	else
		var_value = get_env_value(sh->envp, var_name);
	free(var_name);
	if (var_value)
		result = ft_strdup(var_value);
	else
		result = ft_strdup("");
	return (result);
}

static int	handle_char(const char *str, int i, t_ctx *ctx)
{
	char	*temp;

	if (ctx->quote == 0 && (str[i] == '"' || str[i] == '\''))
	{
		ctx->quote = str[i];
		return (i + 1);
	}
	if (ctx->quote != 0 && str[i] == ctx->quote)
	{
		ctx->quote = 0;
		return (i + 1);
	}
	if (str[i] == '$' && ctx->quote != '\''
		&& (ft_isalpha(str[i + 1]) || str[i + 1] == '_'
			|| str[i + 1] == '?'))
	{
		temp = expand_var_in_context(str, &i, ctx->sh, ctx->quote);
		ctx->result = append_str_to_str(ctx->result, temp);
		free(temp);
		return (i);
	}
	ctx->result = append_char_to_str(ctx->result, str[i]);
	return (i + 1);
}

/*
** @brief Processes quotes and variables in a string
** @param str: Input string
** @param sh: Shell structure
** @return Processed string
*/
char	*process_quotes_and_vars(const char *str, t_shell *sh)
{
	t_ctx	ctx;
	int		i;

	ctx.result = ft_strdup("");
	ctx.quote = 0;
	ctx.sh = sh;
	i = 0;
	while (str[i])
		i = handle_char(str, i, &ctx);
	return (ctx.result);
}
