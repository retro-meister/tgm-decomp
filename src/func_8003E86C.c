#include "game.h"

void func_8003E8F8(Task *task);
void func_8003EA44(Task *task);
void func_8004FE30(Task *task);

void func_8003E86C(Task *task) {
    switch (task->state) {
    case 0:
        func_8003E8F8(task);
        break;
    case 1:
        func_8003EA44(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
