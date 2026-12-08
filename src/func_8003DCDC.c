#include "game.h"

void func_8003DD68(Task *task);
void func_8003DE44(Task *task);
void func_8004FE30(Task *task);

void func_8003DCDC(Task *task) {
    switch (task->state) {
    case 0:
        func_8003DD68(task);
        break;
    case 1:
        func_8003DE44(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
