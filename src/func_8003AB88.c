#include "game.h"

typedef struct {
    u8 pad_00[4];
    u8 state;
} Task;

void func_8003AC14(Task *task);
void func_8003AE0C(Task *task);
void func_8004FE30(Task *task);

void func_8003AB88(Task *task) {
    switch (task->state) {
    case 0:
        func_8003AC14(task);
        break;
    case 1:
        func_8003AE0C(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
