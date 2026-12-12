#include "types.h"
#include "riscv.h"
#include "defs.h"
#include "spinlock.h"
#include "rescue.h"

#define MAX_SURVIVORS 64

static struct spinlock rescue_lock;

static struct survivor survivors[MAX_SURVIVORS];
static int survivor_count = 0;

void
rescueinit(void)
{
    initlock(&rescue_lock, "rescue");
    survivor_count = 0;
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
