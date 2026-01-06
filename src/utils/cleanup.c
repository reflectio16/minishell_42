/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:07:40 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:02:48 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Cleans up allocated memory for the token list
** @param tokens: Head of token linked list to free
** @return void
*/
void	free_tokens(t_token *tokens)
{
	t_token	*tmp;

	while (tokens)
	{
		tmp = tokens->next;
		free (tokens->value);
		free (tokens);
		tokens = tmp;
	}
}

/*
** @brief Frees redirection linked list
** @param redir: Head of redirection list to free
** @return void
*/
static void	free_redirs(t_redir *redir)
{
	t_redir	*tmp;

	while (redir)
	{
		tmp = redir->next;
		if (redir->type == T_HEREDOC && redir->heredoc_fd >= 0)
			close(redir->heredoc_fd);
		free(redir->filename);
		free(redir);
		redir = tmp;
	}
}

/*
** @brief Frees argument vector array
** @param argv: Array of strings to free
** @return void
*/
static void	free_argv(char **argv)
{
	int	i;

	if (!argv)
		return ;
	i = 0;
	while (argv[i])
	{
		free(argv[i]);
		i++;
	}
	free(argv);
}

/*
** @brief Frees command linked list and all associated data
** @param cmd: Head of command list to free
** @return void
** @note Frees argv arrays, redirection, and command nodes
*/
void	free_cmds(t_shell *sh, t_cmd *cmd)
{
	t_cmd	*tmp;

	(void) sh;
	while (cmd)
	{
		tmp = cmd->next;
		free_argv(cmd->argv);
		free_redirs(cmd->redirs);
		free(cmd);
		cmd = tmp;
	}
}

void	child_cleanup(t_shell *sh, t_cmd *cmd_head)
{
	free_cmds(sh, cmd_head);
	if (sh && sh->envp)
		free_argv(sh->envp);
}
