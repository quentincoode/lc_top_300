#include <stdio.h>
#include <string.h>
#include <unistd.h>

static char *g_ps_buffer = NULL;
static size_t g_ps_buffer_size = 0;

/*
 *  * Initialize the ps display buffer.
 *   * This simulates PostgreSQL's init_ps_display().
 *    */
void init_ps_display(int argc, char **argv, char **envp)
{
    char *start = argv[0];
    char *end = NULL;

    /* Find the end of the environment area (argv + environ are contiguous) */
    for (int i = 0; envp[i] != NULL; i++)
	end = envp[i] + strlen(envp[i]);

    if (end == NULL)
	end = start + strlen(start);

    g_ps_buffer = start;
    g_ps_buffer_size = end - start;

    /* Initial title */
    snprintf(g_ps_buffer, g_ps_buffer_size, "demo: starting");
}

/*
 *  * Update the ps display dynamically.
 *   * This simulates PostgreSQL's set_ps_display().
 *    */
void set_ps_display(const char *status)
{
    snprintf(g_ps_buffer, g_ps_buffer_size, "demo: %s", status);
}

int main(int argc, char **argv, char **envp)
{
    init_ps_display(argc, argv, envp);

    set_ps_display("initializing");
    sleep(3);

    set_ps_display("running SELECT query");
    sleep(3);

    set_ps_display("waiting on lock");
    sleep(5);

    set_ps_display("idle");
    sleep(3);

    set_ps_display("shutting down");
    sleep(3);

    return 0;
}

