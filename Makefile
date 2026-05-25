# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: magram <magram@student.42.fr>              +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/04/29 15:45:06 by magram            #+#    #+#              #
#    Updated: 2026/05/18 19:21:38 by magram           ###   ########.fr        #
#                                                                              #
# **************************************************************************** #


NAME = codexion

CC = cc
CFLAGS = -Wall -Wextra -Werror -pthread

SRCS = all/main.c all/initiz.c all/pqueue.c all/dongle.c all/monitor.c all/routine.c all/run_simulation.c all/pqueue_plus.c
OBJS = $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c codexion.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all