#include "game.h"

extern s32 g_grade_score_table[];

s32 func_8002A544(s16 grade)
{
    if (grade >= 18) {
        grade = 17;
    }
    return g_grade_score_table[grade];
}
