/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_value.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 13:26:53 by mdaman            #+#    #+#             */
/*   Updated: 2024/06/24 13:26:56 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putnbr_value(int nbr)
{
	int	len;

	len = 0;
	if (nbr == -2147483648)
		len += ft_putstr_value("-2147483648");
	else
	{
		if (nbr < 0)
		{
			len += ft_putchar_value('-');
			nbr *= -1;
		}
		if (nbr > 9)
		{
			len += ft_putnbr_value(nbr / 10);
			len += ft_putnbr_value(nbr % 10);
		}
		else
			len += ft_putchar_value((nbr + '0'));
	}
	return (len);
}
