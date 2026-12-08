#include "game.h"

void func_8003D17C(Task *task);
void func_8003D4B0(Task *task);
void func_8004FE30(Task *task);

void func_8003D0F0(Task *task) {
    switch (task->state) {
    case 0:
        func_8003D17C(task);
        break;
    case 1:
        func_8003D4B0(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
