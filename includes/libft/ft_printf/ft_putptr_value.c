/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putptr_value.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 13:26:58 by mdaman            #+#    #+#             */
/*   Updated: 2024/06/24 13:27:00 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	print_ptr(unsigned long long ptr)
{
	int			len;

	len = 0;
	if (ptr >= 16)
		len += print_ptr(ptr / 16);
	len += ft_putchar_value("0123456789abcdef"[ptr % 16]);
	return (len);
}

int	ft_putptr_value(void *ptr)
{
	if (!ptr)
		return (ft_putstr_value("(nil)"));
	ft_putstr_value("0x");
	return (print_ptr((unsigned long long)ptr) + 2);
}
