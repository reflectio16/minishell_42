/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 12:07:00 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:07:04 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Creates a new command node
** @return New command structure or NULL on allocation failure
*/
t_cmd	*new_cmd(void)
{
	t_cmd	*cmd;

	cmd = malloc(sizeof(t_cmd));
	if (!cmd)
		return (NULL);
	cmd->argv = NULL;
	cmd->redirs = NULL;
	cmd->next = NULL;
	return (cmd);
}

/*
** @brief Adds a new argument to a command structure
** @param cmd: Command structure to add argument to
** @param arg: Argument string to add
** @return void
** @note Dynamically expands the argv array
*/
void	add_arg(t_cmd *cmd, char *arg)
{
	int		i;
	int		count;
	char	**new_argv;

	if (!cmd || !arg)
		return ;
	count = 0;
	if (cmd->argv)
	{
		while (cmd->argv[count])
			count++;
	}
	new_argv = malloc(sizeof(char *) * (count + 2));
	if (!new_argv)
		return ;
	i = 0;
	while (i < count)
	{
		new_argv[i] = cmd->argv[i];
		i++;
	}
	new_argv[count] = ft_strdup(arg);
	new_argv[count + 1] = NULL;
	free(cmd->argv);
	cmd->argv = new_argv;
}

/*
** @brief Links a new redirection to the command
** @param cmd: Command structure to add redirection to
** @param type: Type of redirection (input, output, append, heredoc)
** @param file: Filename for the redirection
** @return void
** @note Handles <, >, >>, and << redirection types
*/
void	add_redir(t_cmd *cmd, t_token_type type, char *file)
{
	t_redir	*r;
	t_redir	*new;

	if (!cmd || !file)
		return ;
	new = malloc(sizeof(t_redir));
	if (!new)
		return ;
	new->type = type;
	new->filename = ft_strdup(file);
	new->heredoc_fd = -1;
	new->next = NULL;
	if (!cmd->redirs)
		cmd->redirs = new;
	else
	{
		r = cmd->redirs;
		while (r->next)
			r = r->next;
		r->next = new;
	}
}
