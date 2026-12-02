/* ************************************************************************** */
/*                                                                          */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: hfandino <hfandino@student.42barcelona.co  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:52:41 by hfandino          #+#    #+#             */
/*   Updated: 2026/12/02 12:46:18 by hfandino         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>

typedef struct s_simulation	t_simulation;

typedef enum e_scheduler
{
	FIFO,
	EDF
}	t_scheduler;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	long long		last_release_ms;
	int				in_use;
}	t_dongle;

typedef struct s_coder
{
	t_simulation	*sim;
	pthread_t		coder;
	long long		compile_start;
	int				id_coder;
	int				times_compiled;
}	t_coder;

typedef struct s_request
{
	t_coder		*coder;
	long long	arrival_time;
	long long	deadline;
	long long	sequence;
}	t_request;

typedef struct s_heap
{
	t_request	*requests;
	int			size;
	int			capacity;
}	t_heap;

struct s_simulation
{
	t_heap			heap;
	t_scheduler		scheduler;
	pthread_mutex_t	mutex;
	t_coder			*coders;
	t_dongle		*dongles;
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_required;
	int				dongle_cooldown;
	long long		start_time;
	int				finish;
};

int			arguments_valid(char **argv);
int			scheduler_valid(char **argv, t_scheduler *scheduler);
void		init_config(char **argv, t_simulation *sim);
int			init_resources(t_simulation *sim);
int			init_dongles(t_simulation *sim);
void		init_coders(t_simulation *sim);
int			init_simulation(t_simulation *sim);
void		destroy_simulation(t_simulation *sim);
void		destroy_dongles(t_simulation *sim);
long long	get_time_ms(void);
void		*coder_routine(void *arg);
int			create_coder_threads(t_simulation *sim);
int			join_coders(t_simulation *sim, int created);
int			simulation_finished(t_simulation *sim);
int			request_has_priority(t_request *a, t_request *b,
				t_scheduler scheduler);
int			heap_push(t_heap *heap, t_request request,
				t_scheduler scheduler);
int			heap_pop(t_heap *heap, t_request *result,
				t_scheduler scheduler);
int			init_heap(t_simulation *sim);
int			init_heap_and_time(t_simulation *sim);
int			submit_request(t_simulation *sim, t_request request);
int			take_request(t_simulation *sim, t_request *request);
#endif
