# minitalk

A small client/server program from the 42 curriculum. The client sends a text
message to the server using **only two UNIX signals**: `SIGUSR1` and `SIGUSR2`.
The full subject is in [docs/en.subject.pdf](docs/en.subject.pdf).

## How it works

Signals carry no data, so a message is sent one **bit** at a time:

| Signal    | Meaning |
|-----------|---------|
| `SIGUSR1` | bit `1` |
| `SIGUSR2` | bit `0` |

For each character, the client sends 8 signals, most significant bit first.
For example, `'A'` (`0b01000001`) becomes:

```
SIGUSR2 SIGUSR1 SIGUSR2 SIGUSR2 SIGUSR2 SIGUSR2 SIGUSR2 SIGUSR1
```

After the last character the client sends `'\0'` (8 × `SIGUSR2`) to mark the
end of the message.

The server rebuilds each byte inside its signal handler:

```c
c = (c << 1) | (signum == SIGUSR1);   // shift in the new bit
if (++bits == 8) -> print c, reset
```

The handler is registered with `sigaction` and `SA_SIGINFO`, so it can read the
sender's PID (`info->si_pid`). If a different client starts sending, the half-built
byte is thrown away, which lets the server handle several clients one after another
without restarting.

The client waits `SIGNAL_DELAY` microseconds (1000, set in
[include/minitalk.h](include/minitalk.h)) between signals. Standard signals of the
same type do not queue, so sending too fast would lose bits.

### Bonus

- **Acknowledgement:** when the server receives the final `'\0'`, it sends
  `SIGUSR1` back to the client, which prints `Message received by the server`.
- **Unicode:** UTF-8 characters are just several bytes. The server writes each
  byte as it arrives, and the terminal puts them back together, so `é`, `日本`
  and emoji display correctly.

## Project layout

```
minitalk/
├── Makefile
├── README.md
├── docs/
│   └── en.subject.pdf       # project subject
├── include/
│   ├── minitalk.h           # protocol notes, SIGNAL_DELAY, shared prototypes
│   └── minitalk_bonus.h     # bonus header (reuses minitalk.h)
├── src/                     # mandatory part
│   ├── server.c             # prints its PID, decodes signals into text
│   ├── client.c             # encodes a string into signals
│   └── utils.c              # ft_putchar, ft_putstr_fd, ft_putnbr, parse_pid
└── bonus/                   # bonus part
    ├── server_bonus.c       # + acknowledgement to the client
    └── client_bonus.c       # + waits for the acknowledgement
```

## Usage

```sh
make            # builds ./server and ./client
make bonus      # builds ./server_bonus and ./client_bonus
make clean      # removes obj/
make fclean     # removes obj/ and the binaries
make re         # fclean + all
```

In one terminal:

```sh
./server
Server PID: 4242
```

In another:

```sh
./client 4242 "Hello, world!"
./client_bonus 4242 "Unicode works too: héllo 👋"   # with ./server_bonus
```

The client rejects a PID that is not a positive number (for example `0`, `-1` or
`abc`), because `kill(0, ...)` and `kill(-1, ...)` would signal many processes.
