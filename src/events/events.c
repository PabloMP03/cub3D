/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: pmunoz-p <pmunoz-p@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/27 12:41:07 by pmunoz-p          #+#    #+#             */
/*   Updated: 2025/11/26 09:04:38 by pmunoz-p         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	keypress(int keycode, t_game *game)
{
	t_player	*player;

	player = &game->player;
	if (keycode == XK_Escape)
		exit_game(game);
	else if (keycode == XK_W || keycode == XK_w)
		player->key_w = true;
	else if (keycode == XK_A || keycode == XK_a)
		player->key_a = true;
	else if (keycode == XK_S || keycode == XK_s)
		player->key_s = true;
	else if (keycode == XK_D || keycode == XK_d)
		player->key_d = true;
	else if (keycode == XK_K || keycode == XK_k)
		door_state(game, &game->player);
	else if (keycode == XK_Left)
		player->key_left = true;
	else if (keycode == XK_Right)
		player->key_right = true;
	return (0);
}

int	keyrelease(int keycode, t_player *player)
{
	if (keycode == XK_W || keycode == XK_w)
		player->key_w = false;
	else if (keycode == XK_A || keycode == XK_a)
		player->key_a = false;
	else if (keycode == XK_S || keycode == XK_s)
		player->key_s = false;
	else if (keycode == XK_D || keycode == XK_d)
		player->key_d = false;
	else if (keycode == XK_Left)
		player->key_left = false;
	else if (keycode == XK_Right)
		player->key_right = false;
	return (0);
}

int	exit_game(t_game *game)
{
	clean_eng(game);
	exit(EXIT_SUCCESS);
}
