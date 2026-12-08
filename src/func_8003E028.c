#include "game.h"

void func_8003E0B4(Task *task);
void func_8003E0D0(Task *task);
void func_8004FE30(Task *task);

void func_8003E028(Task *task) {
    switch (task->state) {
    case 0:
        func_8003E0B4(task);
        break;
    case 1:
        func_8003E0D0(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
