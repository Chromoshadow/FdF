/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 15:22:10 by mlaurent          #+#    #+#             */
/*   Updated: 2025/07/08 16:44:36 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FdF.h"

int	open_file(char *filename)
{
	int	fd;

	fd = open(filename, O_RDONLY);
	if (fd == -1)
		error_exit("open_file");
	return (fd);
}

void	free_split(char **split)
{
	int	i;

	if (split == NULL)
		return ;
	i = 0;
	while (split[i] != NULL)
	{
		free(split[i]);
		i++;
	}
	free(split);
}

void	free_map(t_map *map)
{
	int	i;

	if (!map)
		return ;
	i = 0;
	while (i < map->length)
	{
		free(map->points[i]);
		i++;
	}
	free(map->points);
	free(map);
}

void	error_exit(char *message)
{
	perror(message);
	exit(EXIT_FAILURE);
}

int	end_fdf(t_env *env)
{
	if (env != NULL)
	{
		if (env->img != NULL)
			mlx_destroy_image(env->mlx, env->img);
		if (env->win != NULL)
			mlx_destroy_window(env->mlx, env->win);
		if (env->mlx != NULL)
		{
			mlx_destroy_display(env->mlx);
			free(env->mlx);
		}
		free(env);
	}
	exit(0);
	return (0);
}
