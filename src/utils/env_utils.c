/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   env_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: meelma <meelma@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/20 15:10:34 by meelma            #+#    #+#             */
/*   Updated: 2025/12/09 12:03:05 by meelma           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../include/minishell.h"

/*
** @brief Add or update environment variable
** @param envp: Double pointer to environment variables array
** @param new_var: New environment variable string to add
** @return 0 on success, -1 on memory allocation failure
** @note Appends new variable to environment array
*/
static int	append_env_var(char ***envp, char *new_var)
{
	int		count;
	char	**new_env;
	int		i;

	count = 0;
	while ((*envp)[count])
		count++;
	new_env = malloc(sizeof(char *) * (count + 2));
	if (!new_env)
	{
		free(new_var);
		return (-1);
	}
	i = 0;
	while (i < count)
	{
		new_env[i] = (*envp)[i];
		i++;
	}
	new_env[count] = new_var;
	new_env[count + 1] = NULL;
	free(*envp);
	*envp = new_env;
	return (0);
}

/*
** @brief Set environment variable - add or update existing
** @param envp: Double pointer to environment variables array
** @param key: Variable name to set
** @param value: Variable value to set
** @return 0 on success, -1 on memory allocation failure
** @note Updates existing variable or appends new one
*/
int	set_env_var(char ***envp, const char *key, const char *value)
{
	int		i;
	size_t	key_len;
	char	*new_var;

	new_var = build_env_var(key, value);
	if (!new_var)
		return (-1);
	i = 0;
	key_len = ft_strlen(key);
	while ((*envp)[i])
	{
		if (!ft_strncmp((*envp)[i], key, key_len) && (*envp)[i][key_len] == '=')
		{
			free((*envp)[i]);
			(*envp)[i] = new_var;
			return (0);
		}
		i++;
	}
	return (append_env_var(envp, new_var));
}

/*
** @brief Remove environment variable
** @param envp: Double pointer to environment variables array
** @param key: Variable name to remove
** @return 0 on success (even if variable didn't exist)
** @note Removes variable and shifts remaining array elements
*/
int	unset_env_var(char ***envp, const char *key)
{
	int		i;
	int		j;
	size_t	len;

	i = 0;
	len = ft_strlen(key);
	while ((*envp)[i])
	{
		if (!ft_strncmp((*envp)[i], key, len) && (*envp)[i][len] == '=')
		{
			free((*envp)[i]);
			j = i;
			while ((*envp)[j])
			{
				(*envp)[j] = (*envp)[j + 1];
				j++;
			}
			return (0);
		}
		i++;
	}
	return (0);
}
