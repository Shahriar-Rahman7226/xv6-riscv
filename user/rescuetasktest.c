#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/rescue.h"
#include "user/user.h"

int
main(void)
{
    struct survivor s;
    struct rescue_task t, result;
    int task_id;

    printf("\n=== ResQOS Task Test ===\n");

    // Register survivor
    s.id = 202;
    s.x = 15;
    s.y = 25;
    s.medical_urgency = 5;
    s.hazard_level = 3;
    s.status = 0;

    if (rescue_add(&s) < 0) {
        printf("FAIL: Survivor registration\n");
        exit(1);
    }

    printf("PASS: Survivor registered\n");

    // Generate rescue task
    task_id = rescue_generate(202);

    if (task_id < 0) {
        printf("FAIL: Task generation\n");
        exit(1);
    }

    printf("PASS: Task generated (ID: %d)\n", task_id);

    // Retrieve task
    if (rescue_get_task(task_id, &result) < 0) {
        printf("FAIL: Task retrieval\n");
        exit(1);
    }

    printf("PASS: Task retrieved\n");

    printf("Task ID: %d\n", result.task_id);
    printf("Survivor ID: %d\n", result.survivor_id);
    printf("Priority: %d\n", result.priority);

    // Verify task information
    if (result.survivor_id != 202 ||
        result.priority != 8 ||
        result.status != 0) {
        printf("FAIL: Task data verification\n");
        exit(1);
    }

    printf("PASS: Task data verified\n");

    // Update task status
    if (rescue_update_task(task_id, 1) < 0) {
        printf("FAIL: Task status update\n");
        exit(1);
    }

    printf("PASS: Task status updated\n");

    // Verify updated status
    if (rescue_get_task(task_id, &t) < 0 ||
        t.status != 1) {
        printf("FAIL: Task status verification\n");
        exit(1);
    }

    printf("PASS: Updated task status verified\n");

    printf("\n=== ALL TASK TESTS PASSED ===\n");

    exit(0);
}
