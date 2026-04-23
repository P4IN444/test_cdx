#include "codexion.h"

long get_time(void)
{
    struct timeval t;

    gettimeofday(&t, NULL);
    return (((long)t.tv_sec * 1000) + (t.tv_usec / 1000));
}

void request(t_coder *coder)
{
    cdr_node cdr;
    t_data *data;

    cdr.cdr = coder;
    data = coder->data;

    pthread_mutex_lock(&data->data_mtx);
    if (data->stop_simulation)
    {
        pthread_mutex_unlock(&data->data_mtx);
        return;
    }
    coder->situation = WAITING;
    coder->took_them = 0;
    cdr.cdr_id = ++data->id_req;
    /* read last_compile under coder mutex while holding data mutex to
     * preserve lock ordering (data_mtx -> cdr_mtx) and avoid races */
    pthread_mutex_lock(&coder->cdr_mtx);
    if (coder->last_compile != 0)
        cdr.deadline = coder->last_compile + (long)data->time_to_burnout;
    else
        cdr.deadline = data->start_time + (long)data->time_to_burnout;
    pthread_mutex_unlock(&coder->cdr_mtx);
    insert(&data->t_heap, &cdr);
    while (!coder->took_them && !data->stop_simulation)
        pthread_cond_wait(&coder->cond_cdr, &data->data_mtx);
    pthread_mutex_unlock(&data->data_mtx);
}

void lock_dongles_pair(t_coder *coder)
{
    t_dongle *a;
    t_dongle *b;
    t_dongle *first;
    t_dongle *second;

    a = coder->left;
    b = coder->right;
    first = a;
    second = b;
    if (a > b)
    {
        first = b;
        second = a;
    }
    pthread_mutex_lock(&first->dgl_mtx);
    if (first != second)
        pthread_mutex_lock(&second->dgl_mtx);
}

void unlock_dongles_pair(t_coder *coder)
{
    t_dongle *a;
    t_dongle *b;
    t_dongle *first;
    t_dongle *second;

    a = coder->left;
    b = coder->right;
    first = a;
    second = b;
    if (a > b)
    {
        first = b;
        second = a;
    }
    pthread_mutex_unlock(&first->dgl_mtx);
    if (first != second)
        pthread_mutex_unlock(&second->dgl_mtx);
}

void release_dongles(t_coder *coder)
{
    long now;
    long after;

    now = get_time();
    after = now + (long)coder->data->dongle_cooldown;
    lock_dongles_pair(coder);
    if (coder->left == coder->right)
    {
        coder->left->busy = 0;
        coder->left->available = after;
    }
    else
    {
        coder->left->busy = 0;
        coder->right->busy = 0;
        coder->left->available = after;
        coder->right->available = after;
    }
    unlock_dongles_pair(coder);
}

void *coder_routine(void *arg)
{
    t_coder *coder;
    int done;

    coder = (t_coder *)arg;
    while (1)
    {
        pthread_mutex_lock(&coder->data->data_mtx);
        done = coder->data->stop_simulation || coder->compiled == coder->data->number_of_compiles_required;
        pthread_mutex_unlock(&coder->data->data_mtx);
        if (done)
            break;
        request(coder);
        pthread_mutex_lock(&coder->data->data_mtx);
        if (coder->data->stop_simulation)
        {
            pthread_mutex_unlock(&coder->data->data_mtx);
            break;
        }
        pthread_mutex_unlock(&coder->data->data_mtx);

        log_take_dongles(coder);

        pthread_mutex_lock(&coder->data->data_mtx);
        pthread_mutex_lock(&coder->cdr_mtx);
        coder->last_compile = get_time();
        coder->situation = COMPILING;
        pthread_mutex_unlock(&coder->cdr_mtx);
        pthread_mutex_unlock(&coder->data->data_mtx);
        log_state(coder, "compiling");

        smart_sleep(coder, coder->data->time_to_compile);

        release_dongles(coder);
        /* update compiled count and situation under coder mutex */
        pthread_mutex_lock(&coder->cdr_mtx);
        coder->compiled++;
        coder->situation = DEBUGGING;
        pthread_mutex_unlock(&coder->cdr_mtx);

        log_state(coder, "debugging");

        smart_sleep(coder, coder->data->time_to_debug);
        pthread_mutex_lock(&coder->cdr_mtx);
        coder->situation = REFACTORING;
        pthread_mutex_unlock(&coder->cdr_mtx);
        log_state(coder, "refactoring");
        smart_sleep(coder, coder->data->time_to_refactor);
    }
    return (NULL);
}