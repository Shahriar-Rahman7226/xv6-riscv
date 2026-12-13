#include "kernel/types.h"
#include "user/user.h"

int
main(void)
{
    int ready[2], go[2];
    int pid, msg;
    char signal = 'R';

    printf("\n=== ResQOS IPC Test ===\n");

    if (pipe(ready) < 0 || pipe(go) < 0) {
        printf("FAIL: Pipe creation\n");
        exit(1);
    }

    pid = fork();

    if (pid < 0) {
        printf("FAIL: Fork\n");
        exit(1);
    }

    if (pid == 0) {
        close(ready[0]);
        close(go[1]);

        // Tell parent that child is ready.
        write(ready[1], &signal, 1);

        // Wait until parent sends the message.
        read(go[0], &signal, 1);

        close(ready[1]);
        close(go[0]);

        msg = rescue_receive();

        if (msg != 12345) {
            printf("FAIL: Received message: %d\n", msg);
            exit(1);
        }

        printf("PASS: Message received correctly (%d)\n", msg);
        exit(0);
    }

    close(ready[1]);
    close(go[0]);

    // Wait until child is ready.
    read(ready[0], &signal, 1);
    close(ready[0]);

    if (rescue_send(pid, 12345) < 0) {
        printf("FAIL: Message send\n");
        exit(1);
    }

    printf("PASS: Message sent successfully\n");

    // Allow child to receive the message.
    write(go[1], &signal, 1);
    close(go[1]);

    wait(0);

    printf("=== IPC TEST COMPLETED ===\n");
    exit(0);
}
