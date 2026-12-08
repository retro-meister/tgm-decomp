#include "game.h"

typedef struct {
    u8 pad_00[4];
    u8 state;
} Task;

void func_80031CCC(Task *task);
void func_80032328(Task *task);
void func_8004FE30(Task *task);

void func_80031C40(Task *task) {
    switch (task->state) {
    case 0:
        func_80031CCC(task);
        break;
    case 1:
        func_80032328(task);
        break;
    case 2:
        task->state++;
        break;
    case 3:
        func_8004FE30(task);
        break;
    }
}
