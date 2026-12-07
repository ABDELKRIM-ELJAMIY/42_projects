/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlen.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 16:07:59 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/07 16:08:01 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "../push_swap.h"
#include <stddef.h>

size_t	ft_strlen(const char *str)
{
	size_t	i;

	if (!str)
		return (0);
	i = 0;
	while (str[i] != '\0')
	{
		i++;
	}
	return (i);
}
/*
DESCRIPTION: Calculates the length of the string 's' (excluding '\0').
PARAM: 'str' -> Pointer to the string.
RETURN: Number of characters in 'str'.

#include <stdio.h>

int	main(void)
{
printf ("--testing ft_strlen--\n");
printf ("test: %zu\n", ft_strlen("testing ft_strlen"));
return (0);
}*/
