/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putstr_value.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 13:27:03 by mdaman            #+#    #+#             */
/*   Updated: 2024/06/24 13:27:05 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_putstr_value(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (ft_putstr_value("(null)"));
	while (str[i])
		ft_putchar_value(str[i++]);
	return (i);
}
