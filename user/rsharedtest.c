
#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
    int pid;
    struct survivor s;
    struct survivor result;

    printf("\n=== Shared Rescue Data Test ===\n");

    pid = fork();

    if (pid < 0) {
        printf("FAIL: Fork failed\n");
        exit(1);
    }

    if (pid == 0) {
        // Child process (Robot A) registers a survivor.
        s.id = 909;
        s.x = 10;
        s.y = 20;
        s.medical_urgency = 5;
        s.hazard_level = 3;
        s.status = 0;

        if (rescue_add(&s) < 0) {
            printf("FAIL: Survivor registration\n");
            exit(1);
        }

        printf("PASS: Robot A registered survivor 909\n");
        exit(0);
    }

    // Parent process (Robot B) waits for Robot A.
    wait(0);

    // Robot B retrieves the survivor from kernel storage.
    if (rescue_get(909, &result) < 0) {
        printf("FAIL: Robot B could not retrieve survivor\n");
        exit(1);
    }

    printf("PASS: Robot B retrieved survivor 909\n");

    if (result.id == 909 &&
        result.x == 10 &&
        result.y == 20 &&
        result.medical_urgency == 5 &&
        result.hazard_level == 3 &&
        result.status == 0) {
        printf("PASS: Survivor information matches\n");
        printf("=== SHARED DATA TEST PASSED ===\n");
    } else {
        printf("FAIL: Survivor information does not match\n");
    }

    exit(0);
}
