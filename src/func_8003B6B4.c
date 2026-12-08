#include "game.h"

typedef struct {
    u8 pad_00[4];
    u8 state;
} Task;

void func_8003B740(Task *task);
void func_8003B900(Task *task);
void func_8004FE30(Task *task);

void func_8003B6B4(Task *task) {
    switch (task->state) {
    case 0:
        func_8003B740(task);
        break;
    case 1:
        func_8003B900(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
