/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abeljami <abeljami@student.42malaga.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 15:50:00 by abeljami          #+#    #+#             */
/*   Updated: 2026/12/01 15:50:00 by abeljami         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	zero_bytes(void *p, size_t n)
{
	unsigned char	*b;

	b = p;
	while (n-- > 0)
		*b++ = 0;
}

int	same_text(const char *a, const char *b)
{
	while (*a && *a == *b)
	{
		a++;
		b++;
	}
	return (*a == *b);
}

int	is_blank(char ch)
{
	return (ch == ' ' || (ch >= '\t' && ch <= '\r'));
}

void	write_text(const char *s, int fd)
{
	int	len;

	len = 0;
	while (s[len])
		len++;
	write(fd, s, len);
}

void	write_num(long long n, int fd)
{
	char	ch;

	if (n < 0)
	{
		write(fd, "-", 1);
		n = -n;
	}
	if (n >= 10)
		write_num(n / 10, fd);
	ch = '0' + n % 10;
	write(fd, &ch, 1);
}
