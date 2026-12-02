/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   client.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abel-hid <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2023/01/01 16:16:43 by abel-hid          #+#    #+#             */
/*   Updated: 2026/12/02 12:00:00 by abel-hid         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minitalk.h"

static void	send_bit(int pid, int bit)
{
	int	signum;

	if (bit)
		signum = SIGUSR1;
	else
		signum = SIGUSR2;
	if (kill(pid, signum) == -1)
	{
		ft_putstr_fd("Error: could not send signal to the server\n", 2);
		exit(EXIT_FAILURE);
	}
	usleep(SIGNAL_DELAY);
}

static void	send_char(int pid, unsigned char c)
{
	int	bit;

	bit = 7;
	while (bit >= 0)
	{
		send_bit(pid, (c >> bit) & 1);
		bit--;
	}
}

static void	send_message(int pid, char *message)
{
	int	i;

	i = 0;
	while (message[i])
	{
		send_char(pid, message[i]);
		i++;
	}
	send_char(pid, '\0');
}

int	main(int argc, char **argv)
{
	int	pid;

	if (argc != 3)
	{
		ft_putstr_fd("Usage: ./client <server_pid> <message>\n", 2);
		return (EXIT_FAILURE);
	}
	pid = parse_pid(argv[1]);
	if (pid == -1)
	{
		ft_putstr_fd("Error: invalid PID\n", 2);
		return (EXIT_FAILURE);
	}
	send_message(pid, argv[2]);
	return (EXIT_SUCCESS);
}
