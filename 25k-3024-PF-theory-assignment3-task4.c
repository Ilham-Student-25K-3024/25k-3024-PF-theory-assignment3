#include <stdio.h>
#include <string.h>

struct Book {
    int id;
    int popularity;
    int lastUsed;
};

int findBook(struct Book shelf[], int cap, int id) {
    int i;
    for (i = 0; i < cap; i++) {
        if (shelf[i].id == id) return i;
    }
    return -1;
}

int findLRU(struct Book shelf[], int cap) {
    int i;
    int minIndex = 0;
    for (i = 1; i < cap; i++) {
        if (shelf[i].lastUsed < shelf[minIndex].lastUsed) minIndex = i;
    }
    return minIndex;
}

int main() {
    int cap, Q;
    scanf("%d %d", &cap, &Q);

    struct Book shelf[100];  // max 100 books
    int i;
    for (i = 0; i < cap; i++) {
        shelf[i].id = -1;
        shelf[i].lastUsed = -1;
    }

    int time = 0;

    while (Q--) {
        char op[10];
        scanf(" %s", op);  // added space to skip newline

        if (strcmp(op, "ADD") == 0) {
            int x, y;
            scanf("%d %d", &x, &y);

            int idx = findBook(shelf, cap, x);

            if (idx != -1) {
                shelf[idx].popularity = y;
                shelf[idx].lastUsed = time++;
            } else {
                int freeSlot = -1;
                for (i = 0; i < cap; i++) {
                    if (shelf[i].id == -1) {
                        freeSlot = i;
                        break;
                    }
                }

                if (freeSlot != -1) {
                    shelf[freeSlot].id = x;
                    shelf[freeSlot].popularity = y;
                    shelf[freeSlot].lastUsed = time++;
                } else {
                    int old = findLRU(shelf, cap);
                    shelf[old].id = x;
                    shelf[old].popularity = y;
                    shelf[old].lastUsed = time++;
                }
            }
        }

        else if (strcmp(op, "ACCESS") == 0) {
            int x;
            scanf("%d", &x);

            int idx = findBook(shelf, cap, x);

            if (idx == -1) printf("-1\n");
            else {
                printf("%d\n", shelf[idx].popularity);
                shelf[idx].lastUsed = time++;
            }
        }
    }

    return 0;
}

