/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Codexion.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: klucchin <klucchin@student.42nice.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/19 17:13:37 by klucchin          #+#    #+#             */
/*   Updated: 2026/05/21 21:47:46 by klucchin         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Codexion.h"

int main(void)
{
    pthread_t thread1;

    pthread_create(&thread1, NULL, msg, NULL);
    pthread_join(thread1, NULL);
    return (0);
}
