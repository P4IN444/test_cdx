#include "codexion.h"

static int can_grant_dongles(t_coder *c, long now)
{
    t_dongle *l;
    t_dongle *r;
    int ok;

    l = c->left;
    r = c->right;
    lock_dongles_pair(c);
    if (l == r)
        ok = (!l->busy && now >= l->available);
    else
        ok = (!l->busy && now >= l->available && !r->busy && now >= r->available);
    unlock_dongles_pair(c);
    return (ok);
}

static void mark_busy(t_coder *c)
{
    t_dongle *l;
    t_dongle *r;

    l = c->left;
    r = c->right;
    lock_dongles_pair(c);
    if (l == r)
        l->busy = 1;
    else
    {
        l->busy = 1;
        r->busy = 1;
    }
    unlock_dongles_pair(c);
}

static void try_grant_dongles(t_data *data)
{
    t_heap buffer;
    int moved;

    heap_init(&buffer);
    do
    {
        moved = 0;
        while (heap_size(&data->t_heap) > 0)
        {
            cdr_node cdr;
            long now;

            pop(&data->t_heap, &cdr);
            now = get_time();
            if (!data->stop_simulation && can_grant_dongles(cdr.cdr, now))
            {
                mark_busy(cdr.cdr);
                pthread_mutex_lock(&cdr.cdr->cdr_mtx);
                cdr.cdr->last_compile = now;
                cdr.cdr->situation = COMPILING;
                cdr.cdr->took_them = 1;
                pthread_mutex_unlock(&cdr.cdr->cdr_mtx);
                pthread_cond_broadcast(&cdr.cdr->cond_cdr);
                moved = 1;
            }
            else
                insert(&buffer, &cdr);
        }
        while (heap_size(&buffer) > 0)
        {
            cdr_node cdr2;

            pop(&buffer, &cdr2);
            insert(&data->t_heap, &cdr2);
        }
    } while (moved);
    heap_free(&buffer);
}

int all_coders_done(t_data *data, t_coder **coders)
{
    int i;

    i = 0;
    while (i < data->number_of_coders)
    {
        pthread_mutex_lock(&coders[i]->cdr_mtx);
        if (coders[i]->compiled < data->number_of_compiles_required)
        {
            pthread_mutex_unlock(&coders[i]->cdr_mtx);
            return (0);
        }
        pthread_mutex_unlock(&coders[i]->cdr_mtx);
        i++;
    }
    return (1);
}

void *monitor_routine(void *args)
{
    t_monitor_args *m;
    t_data *data;
    t_coder **coders;

    m = (t_monitor_args *)args;
    data = m->data;
    coders = m->coders;
    while (1)
    {
        pthread_mutex_lock(&data->data_mtx);
        if (data->stop_simulation)
        {
            pthread_mutex_unlock(&data->data_mtx);
            break;
        }
        if (all_coders_done(data, coders))
        {
            data->stop_simulation = 1;
            wake_all_waiting(data, coders);
            pthread_mutex_unlock(&data->data_mtx);
            break;
        }
        check_burnout(data, coders);
        if (!data->stop_simulation)
            try_grant_dongles(data);
        pthread_mutex_unlock(&data->data_mtx);
        usleep(100);
    }
    return (NULL);
}