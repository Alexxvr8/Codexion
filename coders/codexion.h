/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alvicent <alvicent@student.42madrid.com    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/16 11:14:50 by alvicent          #+#    #+#             */
/*   Updated: 2026/11/18 11:47:53 by alvicent         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <sys/time.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <limits.h> 

typedef enum e_sched
{
	FIFO,
	EDF
}	t_sched;

typedef struct s_params
{
	int					n_coders;
	int					n_compiles;
	long				t_burnout;
	long				t_compile;
	long				t_debug;
	long				t_refactor;
	long				cooldown;
	t_sched				sched;
}	t_params;

typedef struct s_entry
{
	long				key;
	long				seq;
	int					id;
}	t_entry;

typedef struct s_heap
{
	t_entry				*data;
	int					size;
	int					cap;
}	t_heap;

typedef struct s_dongle
{
	pthread_mutex_t		mtx;
	pthread_cond_t		cond;
	int					in_use;
	long				avialable_at;
	t_heap				queue;
}	t_dongle;

typedef struct s_sim	t_sim;

typedef struct s_coder
{
	int					id;
	pthread_t			thread;
	t_dongle			*left;
	t_dongle			*right;
	long				last_compile;
	int					compiles;
	pthread_mutex_t		data_mtx;
	t_sim				*sim;
}	t_coder;

struct s_sim
{
	t_params			p;
	long				start;
	int					stop;
	pthread_mutex_t		stop_mtx;
	pthread_mutex_t		log_mtx;
	long				seq;
	pthread_mutex_t		seq_mtx;
	t_coder				*coders;
	t_dongle			*dongles;
	pthread_t			monitor;
};

int	print_error(const char *msg);

int	parse_args(int argc, char **argv, t_params *p);

#endif