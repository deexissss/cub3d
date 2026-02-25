/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdaman <mdaman@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/06/24 13:26:39 by mdaman            #+#    #+#             */
/*   Updated: 2024/06/24 13:26:42 by mdaman           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <stdarg.h>
# include <stdint.h>
# include <unistd.h>

int	ft_printf(const char *str, ...);
int	ft_handle_conversion(va_list args, const char c);
int	ft_putchar_value(char c);
int	ft_putstr_value(char *str);
int	ft_putptr_value(void *ptr);
int	ft_putnbr_value(int nbr);
int	ft_putunsigned_value(unsigned int nbr);
int	ft_puthex_value(unsigned int nbr, char format);

#endif
