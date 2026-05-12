/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: jejeon <jejeon@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/16 13:20:27 by jejeon            #+#    #+#             */
/*   Updated: 2025/07/16 11:22:24 by jejeon           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <signal.h>
#include <unistd.h>
#include <stdlib.h>

char	*ft_itoa(int n);

volatile pid_t	g_client_pid = 0;

void	bit_handler(int sig, siginfo_t *info, void *context)
{
	static unsigned char	c;
	static int				bit_count;

	(void)context;
	if (info && info->si_pid != g_client_pid)
		g_client_pid = info->si_pid;
	c <<= 1;
	if (sig == SIGUSR2)
		c |= 1;
	bit_count++;
	if (bit_count == 8)
	{
		write(1, &c, 1);
		if (c == '\0')
			write(1, "\n", 1);
		c = 0;
		bit_count = 0;
	}
	if (g_client_pid != 0)
		kill(g_client_pid, SIGUSR1);
}

int	main(void)
{
	struct sigaction	sa;
	pid_t				pid;
	char				*pid_str;
	int					i;

	pid = getpid();
	pid_str = ft_itoa(pid);
	i = 0;
	while (pid_str[i])
		write(1, &pid_str[i++], 1);
	write(1, "\n", 1);
	free(pid_str);
	sa.sa_flags = SA_SIGINFO;
	sa.sa_sigaction = bit_handler;
	sigemptyset(&sa.sa_mask);
	sigaction(SIGUSR1, &sa, NULL);
	sigaction(SIGUSR2, &sa, NULL);
	while (1)
		pause();
	return (0);
}
