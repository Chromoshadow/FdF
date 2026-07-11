/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   FdF.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/11 14:33:53 by mlaurent          #+#    #+#             */
/*   Updated: 2025/03/14 14:32:15 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FDF_H
# define FDF_H

# define ANGLE30D 0.523599

# include "libft.h"
# include "mlx.h"
# include <math.h>
# include <stdio.h>

typedef struct s_env
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	char	*title;
	int		bpp;
	int		endian;
	int		line;
}			t_env;

typedef struct s_point
{
	int		height;
	int		color;
}			t_point;

typedef struct s_map
{
	int		length;
	int		width;

	float	min_x;
	float	max_x;
	float	min_y;
	float	max_y;
	float	map_width;
	float	map_height;
	float	scale_x;
	float	scale_y;
	float	scale;
	float	center_x;
	float	center_y;
	int		offset_x;
	int		offset_y;

	t_point	**points;
}			t_map;

typedef struct s_iso_point
{
	float	x;
	float	y;
}			t_iso_point;

typedef struct s_line
{
	int		dx;
	int		dy;
	int		sx;
	int		sy;
	int		error;
	int		e2;
}			t_line;

int			key_hook(int key, t_env *env);

// line.c
void		place_pixel(t_env *data, int x, int y, int color);
t_iso_point	make_iso(t_map *map, int x, int y, int z);
void		draw_line(t_env *env, t_iso_point p1, t_iso_point p2, int color);
void		compute_bounds(t_map *map);
void		draw_map(t_env *env, t_map *map);

// utils.c
int			open_file(char *filename);
void		free_split(char **split);
void		free_map(t_map *map);
void		error_exit(char *message);
int			end_fdf(t_env *env);

// init.c
void		init_line(t_line *line, t_iso_point p1, t_iso_point p2);
t_env		*init_env(char *argv1);
t_map		*init_map(void);
void		init_drawing(t_map *map);

// map.c
t_map		*make_map(char *filename);
void		size_map(int fd, t_map *map);
void		allocate_map(t_map *map);
void		fill_map(int fd, t_map *map);
t_point		make_point(char *cord);

#endif