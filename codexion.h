/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aamajjou <aamajjou@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/24 18:29:04 by aamajjou          #+#    #+#             */
/*   Updated: 2026/05/23 22:05:47 by aamajjou         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <errno.h>
# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_dongle	t_dongle;
typedef struct s_coder	t_coder;
typedef struct s_data	t_data;

typedef enum e_situation
{
	WAITING = 0,
	COMPILING = 1,
	DEBUGGING = 2,
	REFACTORING = 3
}						t_situation;

typedef struct s_coder
{
	pthread_t			tid;
	pthread_mutex_t		cdr_mtx;
	pthread_cond_t		cond_cdr;
	t_dongle			*left;
	t_dongle			*right;
	t_data				*data;
	int					compiled;
	long				last_compile;
	int					id;
	int					took_them;
	int					situation;
}						t_coder;

typedef struct s_node
{
	t_coder				*cdr;
	long				cdr_id;
	long				deadline;
}						t_cdr_node;

typedef struct s_heap
{
	t_cdr_node			*arr;
	long				size;
	long				capacity;
}						t_heap;

typedef struct s_data
{
	int					number_of_coders;
	int					time_to_burnout;
	int					time_to_compile;
	int					time_to_debug;
	int					time_to_refactor;
	int					number_of_compiles_required;
	int					dongle_cooldown;
	int					scheduler_type;
	int					stop_simulation;
	long				start_time;
	long				id_req;
	t_heap				t_heap;
	pthread_mutex_t		prt_mtx;
	pthread_mutex_t		data_mtx;
}						t_data;

typedef struct s_dongle
{
	pthread_mutex_t		dgl_mtx;
	long				available;
	int					busy;
}						t_dongle;

typedef struct s_monitor_args
{
	t_data				*data;
	t_coder				**coders;
}						t_monitor_args;

int						insert(t_heap *h, t_cdr_node *element);
void					heap_init(t_heap *h);
size_t					heap_size(t_heap *h);
int						pop(t_heap *h, t_cdr_node *out);
long					get_time(void);
void					lock_dongles_pair(t_coder *coder);
void					unlock_dongles_pair(t_coder *coder);
void					log_take_dongles(t_coder *coder);
void					wake_all_waiting(t_data *data, t_coder **coders);
void					check_burnout(t_data *data, t_coder **coders);
void					cleanup(t_data *data, t_dongle **usbs,
							t_coder **coders);
void					heap_free(t_heap *h);
void					release_dongles(t_coder *coder);
void					request(t_coder *coder);
void					log_state(t_coder *coder, const char *str);
void					smart_sleep(t_coder *coder, long time);
void					*coder_routine(void *arg);
void					*monitor_routine(void *args);
int						parse_args(int argc, char **argv, t_data *out);
void					sig_stop_all(t_data *data, t_coder **coders);
void					swap(t_cdr_node *a, t_cdr_node *b);
t_coder					**create_coders(t_data *data, t_dongle **usbs);
t_dongle				**create_usbs(t_data *data);
t_coder					*new_coder(t_data *data, t_dongle **usbs, int i);
t_dongle				*new_dongle(void);
void					try_grant_dongles(t_data *data);
int						can_grant_dongles(t_coder *c, long now);
void					log_line(t_data *data, long t, int id, const char *msg);
void					peek(t_heap *heap, t_cdr_node *out);

#endif
