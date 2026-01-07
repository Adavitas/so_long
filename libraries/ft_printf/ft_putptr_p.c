/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr_p.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: adavitas <adavitas@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/10/07 13:59:05 by adavitas          #+#    #+#             */
/*   Updated: 2025/10/07 13:59:07 by adavitas         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	ft_putptr_p(void *ptr, size_t *counter)
{
	unsigned long	ptr_value;

	if (ptr == NULL)
	{
		ft_putstr_p("(nil)", counter);
		return ;
	}
	ptr_value = (unsigned long)ptr;
	ft_putstr_p("0x", counter);
	ft_putnbr_hex_lw(ptr_value, counter);
}
