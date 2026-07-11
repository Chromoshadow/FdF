/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 15:25:55 by mlaurent          #+#    #+#             */
/*   Updated: 2025/03/14 14:28:44 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FdF.h"

t_point	make_point(char *cord)
{
	t_point	point;
	char	**split;

	split = NULL;
	if (ft_strchr(cord, ','))
	{
		split = ft_split(cord, ',');
		if (!split || !split[0] || !split[1])
		{
			perror("make_point : ft_split error");
			exit(EXIT_FAILURE);
		}
		point.height = ft_atoi(split[0]);
		point.color = ft_atoi_base(split[1] + 2, "0123456789ABCDEF");
		free_split(split);
	}
	else
	{
		point.height = ft_atoi(cord);
		point.color = 16777215;
	}
	return (point);
}

void	size_map(int fd, t_map *map)
{
	char	*line;
	char	**split;

	line = ft_get_next_line(fd);
	while (line)
	{
		split = ft_split(line, ' ');
		if (!split)
			error_exit("size_map : ft_split");
		if (map->width == 0)
		{
			while (split[map->width] != NULL)
				map->width++;
		}
		free(line);
		free_split(split);
		map->length++;
		line = ft_get_next_line(fd);
	}
	close(fd);
}

void	allocate_map(t_map *map)
{
	int	i;

	map->points = malloc(sizeof(t_point *) * map->length);
	if (!map->points)
		error_exit("allocate_map : map->points");
	i = 0;
	while (i < map->length)
	{
		map->points[i] = malloc(sizeof(t_point) * map->width);
		if (!map->points[i])
		{
			perror("allocate_map : map->points[i]");
			while (--i >= 0)
				free(map->points[i]);
			free(map->points);
			free(map);
			exit(EXIT_FAILURE);
		}
		i++;
	}
}

void	fill_map(int fd, t_map *map)
{
	char	*line;
	char	**split;
	int		row;
	int		col;

	row = 0;
	line = ft_get_next_line(fd);
	while (line)
	{
		split = ft_split(line, ' ');
		if (!split)
			error_exit("fill_map : ft_split");
		col = 0;
		while (split[col] != NULL && col < map->width)
		{
			map->points[row][col] = make_point(split[col]);
			col++;
		}
		free(line);
		free_split(split);
		row++;
		line = ft_get_next_line(fd);
	}
	close(fd);
}

t_map	*make_map(char *filename)
{
	int		fd;
	t_map	*map;

	fd = open_file(filename);
	map = init_map();
	size_map(fd, map);
	allocate_map(map);
	fd = open_file(filename);
	fill_map(fd, map);
	return (map);
}
