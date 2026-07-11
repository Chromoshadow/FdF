/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   line.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 15:31:45 by mlaurent          #+#    #+#             */
/*   Updated: 2025/03/14 14:38:18 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FdF.h"

void	place_pixel(t_env *data, int x, int y, int color)
{
	char	*dst;

	if (x >= 0 && x < 1920 && y >= 0 && y < 1080)
	{
		dst = data->addr + (y * data->line + x * (data->bpp / 8));
		*(unsigned int *)dst = color;
	}
}

t_iso_point	make_iso(t_map *map, int x, int y, int z)
{
	t_iso_point	iso_point;

	iso_point.x = (x - y) * cos(ANGLE30D);
	iso_point.y = (x + y) * sin(ANGLE30D) - z;
	if (map)
	{
		iso_point.x = (iso_point.x - map->center_x) * map->scale
			+ map->offset_x;
		iso_point.y = (iso_point.y - map->center_y) * map->scale
			+ map->offset_y;
	}
	return (iso_point);
}

void	draw_line(t_env *env, t_iso_point p1, t_iso_point p2, int color)
{
	t_line	line;

	init_line(&line, p1, p2);
	while (!((int)p1.x == (int)p2.x && (int)p1.y == (int)p2.y))
	{
		place_pixel(env, (int)p1.x, (int)p1.y, color);
		line.e2 = 2 * line.error;
		if (line.e2 > -line.dy)
		{
			line.error -= line.dy;
			p1.x += line.sx;
		}
		if (line.e2 < line.dx)
		{
			line.error += line.dx;
			p1.y += line.sy;
		}
	}
}

void	compute_bounds(t_map *map)
{
	int			x;
	int			y;
	t_iso_point	p;

	map->min_x = 2147483647.0f;
	map->max_x = -2147483648.0f;
	map->min_y = 2147483647.0f;
	map->max_y = -2147483648.0f;
	y = 0;
	while (++y < map->length)
	{
		x = 0;
		while (++x < map->width)
		{
			p = make_iso(NULL, x, y, map->points[y][x].height * 5);
			if (p.x < map->min_x)
				map->min_x = p.x;
			if (p.x > map->max_x)
				map->max_x = p.x;
			if (p.y < map->min_y)
				map->min_y = p.y;
			if (p.y > map->max_y)
				map->max_y = p.y;
		}
	}
}

void	draw_map(t_env *env, t_map *map)
{
	int			y;
	int			x;
	t_iso_point	p1;
	t_iso_point	p2;
	t_iso_point	p3;

	y = 0;
	while (++y < map->length)
	{
		x = 0;
		while (++x < map->width)
		{
			p1 = make_iso(map, x, y, map->points[y][x].height);
			if (x + 1 < map->width)
			{
				p2 = make_iso(map, x + 1, y, map->points[y][x + 1].height);
				draw_line(env, p1, p2, map->points[y][x].color);
			}
			if (y + 1 < map->length)
			{
				p3 = make_iso(map, x, y + 1, map->points[y + 1][x].height);
				draw_line(env, p1, p3, map->points[y][x].color);
			}
		}
	}
}
