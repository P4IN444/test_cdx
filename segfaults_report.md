# Segmentation Faults Report

Here is a detailed report of the potential segmentation faults (segfaults) and undefined behaviors discovered in the project that can lead to crashes.

## 1. Uninitialized Pointer Dereference in `routine.c`
**Location:** `routine.c` inside the `request(t_coder *coder)` function.

**Description:**
```c
void request(t_coder *coder)
{
    cdr_node *cdr;
    t_data *data;

    cdr->cdr = coder; // <= SEGFAULT HERE
    ...
```
The variable `cdr` is declared as a pointer to `cdr_node`, but it is never initialized or allocated memory. Dereferencing this wild pointer on the line `cdr->cdr = coder;` will lead to an immediate segmentation fault when the thread runs.

## 2. Null Pointer Dereference in `main.c` (Error Handling Path)
**Location:** `main.c` inside the `setup_world(...)` function.

**Description:**
```c
	coders = malloc(sizeof(t_coder *) * (size_t)data->number_of_coders);
	if (!coders)
	{
		i = 0;
		while (i < data->number_of_coders)
		{
			pthread_mutex_destroy(&usbs[i]->dgl_mtx);
			pthread_mutex_destroy(&coders[i]->cdr_mtx); // <= SEGFAULT HERE
			free(usbs[i]);
			i++;
		}
		free(usbs);
		return (-1);
	}
```
If the memory allocation for `coders` fails, the `coders` pointer will be `NULL`. However, in the subsequent cleanup loop, the code attempts to dereference it by accessing `&coders[i]->cdr_mtx`. This will cause a segmentation fault since `coders` is a null pointer.

## 3. Uninitialized Mutex due to Logic Short-Circuit in `main.c`
**Location:** `main.c` inside the `new_coder(...)` function.

**Description:**
```c
	if (pthread_cond_init(&c->cond_cdr, NULL) != 0 && pthread_mutex_init(&c->cdr_mtx, NULL) != 0)
	{
        ...
```
Because the `&&` short-circuit operator is used, if `pthread_cond_init` successfully initializes the condition variable (returning 0), the right side of the condition is completely skipped. As a result, `pthread_mutex_init(&c->cdr_mtx, NULL)` is **never executed**.

Because `c->cdr_mtx` is never initialized, any subsequent attempts to lock or unlock this uninitialized mutex (e.g., in `coder_routine`, `all_coders_done`, or `check_burnout`) invoke Undefined Behavior. Depending heavily on the specific OS/Pthreads implementation, this will often trigger a segmentation fault or a fatal program crash.
