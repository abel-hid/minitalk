/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   server_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abel-hid <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/15 19:09:59 by abel-hid          #+#    #+#             */
/*   Updated: 2026/12/02 12:00:00 by abel-hid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk_bonus.h"

static void	handle_signal(int signum, siginfo_t *info, void *context)
{
	static unsigned char	c;
	static int				bits;
	static pid_t			client_pid;

	(void)context;
	if (info->si_pid != client_pid)
	{
		client_pid = info->si_pid;
		c = 0;
		bits = 0;
	}
	c = (c << 1) | (signum == SIGUSR1);
	bits++;
	if (bits == 8)
	{
		if (c == '\0')
		{
			ft_putchar('\n');
			kill(client_pid, SIGUSR1);
		}
		else
			ft_putchar(c);
		c = 0;
		bits = 0;
	}
}

static void	setup_signals(void)
{
	struct sigaction	sa;

	sa.sa_sigaction = handle_signal;
	sa.sa_flags = SA_SIGINFO;
	sigemptyset(&sa.sa_mask);
	sigaddset(&sa.sa_mask, SIGUSR1);
	sigaddset(&sa.sa_mask, SIGUSR2);
	if (sigaction(SIGUSR1, &sa, NULL) == -1
		|| sigaction(SIGUSR2, &sa, NULL) == -1)
	{
		ft_putstr_fd("Error: sigaction failed\n", 2);
		exit(EXIT_FAILURE);
	}
}

int	main(int argc, char **argv)
{
	(void)argv;
	if (argc != 1)
	{
		ft_putstr_fd("Usage: ./server_bonus\n", 2);
		return (EXIT_FAILURE);
	}
	ft_putstr_fd("Server PID: ", 1);
	ft_putnbr(getpid());
	ft_putchar('\n');
	setup_signals();
	while (1)
		pause();
	return (EXIT_SUCCESS);
}
