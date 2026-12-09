/* Arika's hand-written copy of AddPrim (0x8005018C): links a primitive in
 * front of an ordering-table entry. */
#include "common.h"
#include "psyq.h"

void func_8005018C(OT_TYPE* ot, void* prim) { addPrim(ot, prim); }
