/* Arika's hand-written copy of AddPrim (0x8005018C): links a primitive in
 * front of an ordering-table entry. */
#include "common.h"
#include "psyq.h"

void Ot_AddPrim(OT_TYPE* ot, void* prim) { addPrim(ot, prim); }
