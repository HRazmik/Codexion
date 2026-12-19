/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rovnania <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/26 15:20:58 by rovnania          #+#    #+#             */
/*   Updated: 2026/12/17 16:24:30 by rovnania         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <limits.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_args			t_args;
typedef struct s_sim			t_sim;
typedef struct s_coder			t_coder;

typedef enum e_algoritm
{
	FIFO,
	EDF,
}					t_algoritm;

typedef struct s_heap
{
	t_coder			**arr;
	int				capacity;
	int				size;
	t_algoritm		scheduler;
	unsigned long	next_ticket;
}					t_heap;

typedef struct s_dongle
{
	int				held;
	int				claimed;
	long			available_at;
}					t_dongle;

struct s_args
{
	int				n_of_coders;
	int				t_to_burnout;
	int				t_to_compile;
	int				t_to_debug;
	int				t_to_refactor;
	int				n_of_compiles_required;
	int				dongle_cooldown;
	struct timeval	time_from_start;
	t_algoritm		scheduler;
};

struct s_coder
{
	int				id;
	t_args			*args;
	t_sim			*sim;
	pthread_mutex_t	mutex;
	pthread_cond_t	ready;
	int				granted;
	int				completed;
	long			edf_key;
	unsigned long	fifo_key;
	t_dongle		*left;
	t_dongle		*right;
};

struct s_sim
{
	t_args			*args;
	t_dongle		*dongles;
	t_coder			*coders;
	t_heap			queue;
	pthread_mutex_t	schedule_mutex;
	int				finished_coders;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	log_mutex;
	struct timeval	time_of_start;
};

struct timeval		time_timeval(struct timeval start_time);
long				to_ms(struct timeval tv);
long				now_ms(struct timeval tv);
struct timeval		start_timeval(void);
void				thread_coding(t_coder *coder, t_sim *sim);
void				init_heap(t_heap *heap, t_algoritm scheduler,
						t_coder **storage, int capacity);
int					heap_push(t_heap *heap, t_coder *coder);
t_coder				*heap_pop(t_heap *heap);
t_coder				*heap_peek(t_heap *heap);
int					init_coders(t_coder *coders, t_args *args,
						t_dongle *dongles, t_sim *sim);
void				dispatch(t_sim *sim);
void				release_dongles(t_coder *c, t_sim *sim);
int					coder_take_dongles(t_coder *c, t_sim *sim);
int					is_stopped(t_sim *sim);
void				stop_sim(t_sim *sim, int burned_out_id);
t_sim				*init_sim(t_args *args);
void				destroy_sim(t_sim *sim);
void				*coder_function(void *arg);
void				*supervisor_function(void *arg);
int					args_vallidation(int argc, char *argv[], t_args *args);
void				arr_to_args(int *arr, t_args *args);
int					str_to_int(char *nptr);
int					scheduler_validation(char *scheduler);
void				log_message(t_sim *sim, int id, const char *log);
void				pass_dongles_to_coder(t_coder *coder, t_dongle *dongles,
						int N, int i);

#endif
