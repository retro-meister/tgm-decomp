#include "game.h"

void func_8003C7F4(Task *task);
void func_8003CA6C(Task *task);
void func_8004FE30(Task *task);

void func_8003C768(Task *task) {
    switch (task->state) {
    case 0:
        func_8003C7F4(task);
        break;
    case 1:
        func_8003CA6C(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
