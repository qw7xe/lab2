#include "avlset.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(void) {
    AvlSet *set = avlset_create();
    if (!set) {
        fputs("avlset_create failed\n", stderr);
        return EXIT_FAILURE;
    }

    char cmd[32];
    int status = EXIT_SUCCESS;

    while (scanf("%31s", cmd) == 1) {
        if (strcmp(cmd, "INSERT") == 0) {
            int x;
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            avlset_insert(set, (int32_t)x);
        } else if (strcmp(cmd, "DELETE") == 0) {
            int x;
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            avlset_delete(set, (int32_t)x);
        } else if (strcmp(cmd, "EXISTS") == 0) {
            int x;
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_exists(set, (int32_t)x)) {
                printf("true\n");
            } else {
                printf("false\n");
            }
        } else if (strcmp(cmd, "NEXT") == 0) {
            int x;
            int32_t res;
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_next(set, (int32_t)x, &res)) {
                printf("%d\n", (int)res);
            } else {
                printf("none\n");
            }
        } else if (strcmp(cmd, "PREV") == 0) {
            int x;
            int32_t res;
            if (scanf("%d", &x) != 1) {
                status = EXIT_FAILURE;
                break;
            }
            if (avlset_prev(set, (int32_t)x, &res)) {
                printf("%d\n", (int)res);
            } else {
                printf("none\n");
            }
        }
    }

    avlset_destroy(set);
    return status;
}
