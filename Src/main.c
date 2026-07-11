/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mlaurent <mlaurent@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/03/05 15:27:26 by mlaurent          #+#    #+#             */
/*   Updated: 2025/07/08 17:01:00 by mlaurent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "FdF.h"

int	key_hook(int key, t_env *env)
{
	if (key == 65307)
		end_fdf(env);
	return (0);
}

int	main(int argc, char *argv[])
{
	t_map	*map;
	t_env	*env;

	if (argc != 2)
		return (0);
	map = make_map(argv[1]);
	env = init_env(argv[1]);
	init_drawing(map);
	draw_map(env, map);
	free_map(map);
	mlx_put_image_to_window(env->mlx, env->win, env->img, 0, 0);
	mlx_hook(env->win, 17, 0, end_fdf, env);
	mlx_key_hook(env->win, key_hook, env);
	mlx_loop(env->mlx);
	return (0);
}
