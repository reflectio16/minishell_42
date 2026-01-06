/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signals.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:27:09 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:03:24 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

volatile sig_atomic_t	g_signal = 0;

/*
** @brief Gets the address of the static shell pointer
** @return Pointer to the static shell pointer
** @note Used for signal handler to access shell structure
*/
static t_shell	**get_shell_ptr_addr(void)
{
	static t_shell	*sh;

	return (&sh);
}

/*
** @brief Sets the static shell pointer for signal handler access
** @param sh: Shell structure pointer to store
** @return void
*/
void	set_shell_ptr(t_shell *sh)
{
	t_shell	**ptr;

	ptr = get_shell_ptr_addr();
	*ptr = sh;
}

/*
** @brief Handles SIGINT signal (Ctrl+C)
** @param signo: Signal number received
** @return void
** @note Uses readline functions to properly handle the signal
*/
void	handle_sigint(int signo)
{
	t_shell	*sh;

	(void)signo;
	sh = *get_shell_ptr_addr();
	write(1, "\n", 1);
	rl_on_new_line();
	rl_replace_line("", 0);
	rl_redisplay();
	if (sh)
		sh->last_status = 130;
}

/*
** @brief Sets up signal handlers for minishell
** @return void
*/
void	setup_signals(void)
{
	struct sigaction	sa_int;
	struct sigaction	sa_quit;

	sa_int.sa_handler = handle_sigint;
	sigemptyset(&sa_int.sa_mask);
	sa_int.sa_flags = SA_RESTART;
	sigaction(SIGINT, &sa_int, NULL);
	sa_quit.sa_handler = SIG_IGN;
	sigemptyset(&sa_quit.sa_mask);
	sa_quit.sa_flags = 0;
	sigaction(SIGQUIT, &sa_quit, NULL);
}
