#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "spinlock.h"
#include "rescue.h"

#define MAX_SURVIVORS 64

static struct spinlock rescue_lock;

static struct survivor survivors[MAX_SURVIVORS];
static int survivor_count = 0;

#define MAX_TASKS 64

static struct rescue_task tasks[MAX_TASKS];
static int task_count = 0;
static int next_task_id = 1;

void
rescueinit(void)
{
    initlock(&rescue_lock, "rescue");
    survivor_count = 0;
    task_count = 0;
    next_task_id = 1;
}

int
rescue_add(struct survivor *s)
{
    acquire(&rescue_lock);

    if (survivor_count >= MAX_SURVIVORS) {
        release(&rescue_lock);
        return -1;
    }

    for (int i = 0; i < survivor_count; i++) {
        if (survivors[i].id == s->id) {
            release(&rescue_lock);
            return -1;
        }
    }

    survivors[survivor_count++] = *s;

    release(&rescue_lock);
    return 0;
}

int
rescue_get(int id, struct survivor *result)
{
    acquire(&rescue_lock);

    for (int i = 0; i < survivor_count; i++) {
        if (survivors[i].id == id) {
            *result = survivors[i];
            release(&rescue_lock);
            return 0;
        }
    }

    release(&rescue_lock);
    return -1;
}

int
rescue_update_status(int id, int status)
{
    acquire(&rescue_lock);

    for (int i = 0; i < survivor_count; i++) {
        if (survivors[i].id == id) {
            survivors[i].status = status;
            release(&rescue_lock);
            return 0;
        }
    }

    release(&rescue_lock);
    return -1;
}


int
rescue_generate_task(int survivor_id)
{
    acquire(&rescue_lock);

    if (task_count >= MAX_TASKS) {
        release(&rescue_lock);
        return -1;
    }

    for (int i = 0; i < survivor_count; i++) {
        if (survivors[i].id == survivor_id) {

            struct rescue_task *t = &tasks[task_count];

            t->task_id = next_task_id++;
            t->survivor_id = survivor_id;
            t->priority = survivors[i].medical_urgency
                          + survivors[i].hazard_level;
            t->status = 0;

            task_count++;

            int id = t->task_id;
            release(&rescue_lock);
            return id;
        }
    }

    release(&rescue_lock);
    return -1;
}

int
rescue_get_task(int task_id, struct rescue_task *result)
{
    acquire(&rescue_lock);

    for (int i = 0; i < task_count; i++) {
        if (tasks[i].task_id == task_id) {
            *result = tasks[i];
            release(&rescue_lock);
            return 0;
        }
    }

    release(&rescue_lock);
    return -1;
}

int
rescue_update_task_status(int task_id, int status)
{
    acquire(&rescue_lock);

    for (int i = 0; i < task_count; i++) {
        if (tasks[i].task_id == task_id) {
            tasks[i].status = status;
            release(&rescue_lock);
            return 0;
        }
    }

    release(&rescue_lock);
    return -1;
}
