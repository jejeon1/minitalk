/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 13:18:17 by jejeon            #+#    #+#             */
/*   Updated: 2025/07/16 12:57:02 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include <sys/types.h>

int	ft_atoi(const char *str);

volatile sig_atomic_t	g_ack_re = 0;

int	valid_pid(const char *str)
{
	int		i;
	long	res;

	i = 0;
	res = 0;
	if (!str || str[0] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		res = res * 10 + (str[i] - '0');
		if (res > 4194304)
			return (0);
		i++;
	}
	if (res <= 0)
		return (0);
	return (1);
}

void	ack_handler(int sig)
{
	(void)sig;
	g_ack_re = 1;
}

int	ack_time(int max)
{
	int	i;

	i = 0;
	while (!g_ack_re && i < max)
	{
		usleep(100);
		i++;
	}
	return (g_ack_re);
}

int	send_str(pid_t server_pid, char *str)
{
	int				i;
	int				bit;
	unsigned char	c;

	i = 0;
	while (1)
	{
		c = (unsigned char)str[i];
		bit = 7;
		while (bit >= 0)
		{
			if ((c >> bit) & 1)
				kill(server_pid, SIGUSR2);
			else
				kill(server_pid, SIGUSR1);
			if (!ack_time(10000))
				return (0);
			g_ack_re = 0;
			bit--;
		}
		if (c == '\0')
			break ;
		i++;
	}
	return (1);
}

int	main(int ac, char *av[])
{
	pid_t	server_pid;

	if (ac != 3)
		return (1);
	if (!valid_pid(av[1]))
		return (1);
	server_pid = (pid_t)ft_atoi(av[1]);
	if (server_pid <= 0)
		return (1);
	signal(SIGUSR1, ack_handler);
	send_str(server_pid, av[2]);
	return (0);
}
