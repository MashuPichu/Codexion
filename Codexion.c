/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 17:13:37 by klucchin          #+#    #+#             */
/*   Updated: 2026/07/28 15:09:25 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"
 
int	main(int argc, char **argv)
{
	t_config	cfg;
	t_sim		sim;
 
	if (!parse_args(argc, argv, &cfg))
		return (1);
	if (!sim_init(&sim, &cfg))
	{
		fprintf(stderr, "codexion: initialization failed (malloc)\n");
		return (1);
	}
	sim_run(&sim);
	sim_destroy(&sim);
	return (0);
}
