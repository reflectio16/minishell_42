/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/09 11:55:11 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 11:59:34 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Reads and validates user input with signal handling
** @param sh: Pointer to shell structure for signal handling context
** @return Input string or NULL on EOF/signal/interruption
** @note Sets up SIGINT handler and ignores SIGQUIT
** @note Adds input to history if not empty
** @note Handles Ctrl+D (EOF) and Ctrl+C (SIGINT) cases
*/
static	char	*read_and_validate_input(t_shell *sh)
{
	char	*input;

	set_shell_ptr(sh);
	g_signal = READLINE_ACTIVE;
	input = readline("minishell> ");
	g_signal = NO_SIGNAL;
	if (!input)
	{
		g_signal = NO_SIGNAL;
		return (NULL);
	}
	if (g_signal == SIGINT)
	{
		sh->last_status = 130;
		free(input);
		return (NULL);
	}
	g_signal = NO_SIGNAL;
	if (*input)
		add_history(input);
	return (input);
}

/*
** @brief Tokenizes input string and parses into command structures
** @param input: The user input string to process
** @return Linked list of commands or NULL on failure
** @note Performs lexical analysis then syntactic parsing
** @note Cleans up tokens after parsing regardless of success
*/
static t_cmd	*tokenize_and_parse(char *input, t_shell *sh)
{
	t_token	*tokens;
	t_cmd	*cmds;

	tokens = NULL;
	if (!lexer(&tokens, input, sh))
		return (NULL);
	cmds = parse_tokens(sh, tokens);
	free_tokens(tokens);
	return (cmds);
}

/*
** @brief Processes commands and executes the pipeline
** @param cmds: Linked list of commands to execute
** @param sh: Shell structure with environment and state
** @return void
** @note Expands variables in all command arguments
** @note Executes the command pipeline
** @note Cleans up command structures after execution
*/
static void	process_and_execute(t_cmd *cmds, t_shell *sh)
{
	execute_pipeline(cmds, sh);
	free_cmds(sh, cmds);
}

/*
** @brief Runs the main interactive loop of the shell
** @param sh: Pointer to the shell structure containing state and environment
** @return void
** Continuously prompts the user for input, processes commands, and executes them
** Handles interrupts and manages shell state without exiting unexpectedly
** Acts as the core loop driving the Read-Eval-Print behavior of the shell
*/

static void	shell_loop(t_shell *sh)
{
	char	*input;
	t_cmd	*cmds;

	while (1)
	{
		input = read_and_validate_input(sh);
		if (!input && g_signal == SIGINT)
		{
			g_signal = 0;
			sh->last_status = 130;
			continue ;
		}
		if (!input)
			break ;
		cmds = tokenize_and_parse(input, sh);
		free(input);
		if (cmds)
		{
			process_and_execute(cmds, sh);
			if (sh->should_exit)
				break ;
		}
	}
}

/*
** @brief Main entry point for minishell program
** @param argc: Argument count (unused)
** @param argv: Argument vector (unused)
** @param envp: Environment variables array
** @return Exit status of the last executed command
** @note Initializes shell, processes input in loop, cleans up on exit
** @note Handles REPL (Read-Eval-Print Loop) until EOF
*/
int	main(int argc, char **argv, char **envp)
{
	t_shell	sh;

	(void)argc;
	(void)argv;
	if (init_shell(&sh, envp) < 0)
		return (perror("init_shell"), 1);
	set_shell_ptr(&sh);
	setup_signals();
	shell_loop(&sh);
	rl_clear_history();
	free_shell(&sh);
	return (sh.exit_code);
}
