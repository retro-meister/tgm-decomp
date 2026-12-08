#include "game.h"

void func_8003E3BC(Task *task);
void func_8003E554(Task *task);
void func_8004FE30(Task *task);

void func_8003E330(Task *task) {
    switch (task->state) {
    case 0:
        func_8003E3BC(task);
        break;
    case 1:
        func_8003E554(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
