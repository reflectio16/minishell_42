/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   process_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 16:53:22 by meelma            #+#    #+#             */
/*   Updated: 2025/12/04 16:53:42 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

void	setup_child_signals(void)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
}

int	try_direct_exec(t_child_ctx *ctx)
{
	if (!ft_strchr(ctx->cmd->argv[0], '/'))
		return (0);
	execve(ctx->cmd->argv[0], ctx->cmd->argv, ctx->sh->envp);
	perror(ctx->cmd->argv[0]);
	child_cleanup(ctx->sh, ctx->head);
	exit(127);
}

static void	try_exec_from_paths(t_child_ctx *ctx, char **paths)
{
	char	*full_path;
	int		i;

	i = 0;
	while (paths[i])
	{
		full_path = ft_strjoin(paths[i], "/");
		full_path = ft_strjoin_free(full_path, ctx->cmd->argv[0]);
		if (full_path)
		{
			execve(full_path, ctx->cmd->argv, ctx->sh->envp);
			free(full_path);
		}
		i++;
	}
}

void	exec_from_path(t_child_ctx *ctx)
{
	char	*path_env;
	char	**paths;
	int		i;

	path_env = get_env_value(ctx->sh->envp, "PATH");
	if (!path_env || path_env[0] == '\0')
	{
		ft_putstr_fd(ctx->cmd->argv[0], STDERR_FILENO);
		ft_putstr_fd(": No such file or directory\n", STDERR_FILENO);
		child_cleanup(ctx->sh, ctx->head);
		exit(127);
	}
	paths = ft_split(path_env, ':');
	if (!paths)
	{
		perror("split PATH");
		child_cleanup(ctx->sh, ctx->head);
		exit(127);
	}
	try_exec_from_paths(ctx, paths);
	i = -1;
	while (paths[++i])
		free(paths[i]);
	free(paths);
	ft_putstr_fd(ctx->cmd->argv[0], STDERR_FILENO);
	ft_putstr_fd(": command not found\n", STDERR_FILENO);
	child_cleanup(ctx->sh, ctx->head);
	exit(127);
}