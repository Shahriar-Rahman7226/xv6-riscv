#ifndef RESCUE_H
#define RESCUE_H

struct survivor{
	int id;
	int x;
	int y;
	int medical_urgency;
	int hazard_level;
	int status;
};

struct rescue_task {
    int task_id;
    int survivor_id;
    int priority;
    int status;
};


int rescue_generate_task(int survivor_id);
int rescue_get_task(int task_id, struct rescue_task *result);
int rescue_update_task_status(int task_id, int status);

void rescueinit(void);
int rescue_add(struct survivor *s);
int rescue_get(int id, struct survivor *result);
int rescue_update_status(int id, int status);

#endif