/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_hex_lw.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:58:43 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 13:58:45 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putnbr_hex_lw(unsigned long nbr, size_t *counter)
{
	if (nbr > 15)
		ft_putnbr_hex_lw(nbr / 16, counter);
	nbr = nbr % 16;
	if (nbr < 10)
		ft_putchar_p(nbr + 48, counter);
	else
		ft_putchar_p(nbr + 87, counter);
}
