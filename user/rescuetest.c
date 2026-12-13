#include "kernel/types.h"
#include "kernel/stat.h"
#include "kernel/rescue.h"
#include "user/user.h"

int
main(void)
{
    struct survivor s, result;

    printf("\n=== ResQOS Survivor Test ===\n");

    // Register a survivor
    s.id = 101;
    s.x = 10;
    s.y = 20;
    s.medical_urgency = 5;
    s.hazard_level = 3;
    s.status = 0;

    if (rescue_add(&s) < 0) {
        printf("FAIL: Survivor registration\n");
        exit(1);
    }

    printf("PASS: Survivor registered\n");

    // Retrieve survivor
    if (rescue_get(101, &result) < 0) {
        printf("FAIL: Survivor retrieval\n");
        exit(1);
    }

    printf("PASS: Survivor retrieved\n");
    printf("ID: %d, Location: (%d,%d)\n",
           result.id, result.x, result.y);

    // Update survivor status
    if (rescue_update(101, 1) < 0) {
        printf("FAIL: Status update\n");
        exit(1);
    }

    printf("PASS: Survivor status updated\n");

    // Verify updated status
    if (rescue_get(101, &result) < 0 || result.status != 1) {
        printf("FAIL: Status verification\n");
        exit(1);
    }

    printf("PASS: Updated status verified\n");

    printf("\n=== ALL SURVIVOR TESTS PASSED ===\n");

    exit(0);
}
