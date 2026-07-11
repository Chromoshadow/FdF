/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 15:19:17 by mlaurent          #+#    #+#             */
/*   Updated: 2025/03/11 15:45:01 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FdF.h"

void	init_line(t_line *line, t_iso_point p1, t_iso_point p2)
{
	line->dx = abs((int)p2.x - (int)p1.x);
	line->dy = abs((int)p2.y - (int)p1.y);
	if (p1.x < p2.x)
		line->sx = 1;
	else
		line->sx = -1;
	if (p1.y < p2.y)
		line->sy = 1;
	else
		line->sy = -1;
	line->error = line->dx - line->dy;
}

void	init_drawing(t_map *map)
{
	compute_bounds(map);
	map->map_width = map->max_x - map->min_x;
	map->map_height = map->max_y - map->min_y;
	map->scale_x = (float)(1920 - 100) / map->map_width;
	map->scale_y = (float)(1080 - 100) / map->map_height;
	if (map->scale_x < map->scale_y)
		map->scale = map->scale_x;
	else
		map->scale = map->scale_y;
	map->center_x = (map->max_x + map->min_x) / 2;
	map->center_y = (map->max_y + map->min_y) / 2;
	map->offset_x = 1920 / 2;
	map->offset_y = 1080 / 2;
}

t_env	*init_env(char *argv1)
{
	t_env	*env;

	env = (t_env *)malloc(sizeof(t_env));
	if (env == NULL)
	{
		exit(EXIT_FAILURE);
	}
	env->mlx = mlx_init();
	if (env->mlx == NULL)
	{
		free(env);
		exit(EXIT_FAILURE);
	}
	env->title = argv1;
	env->win = mlx_new_window(env->mlx, 1920, 1080, env->title);
	env->img = mlx_new_image(env->mlx, 1920, 1080);
	env->addr = mlx_get_data_addr(env->img, &env->bpp, &env->line,
			&env->endian);
	return (env);
}

t_map	*init_map(void)
{
	t_map	*map;

	map = malloc(sizeof(t_map));
	if (!map)
		error_exit("init_map");
	map->points = NULL;
	map->length = 0;
	map->width = 0;
	return (map);
}
