/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../bgame/bg_public.h"

int marker_g_scr_load_obj = 0;
// Dead-code reconstruction (not original source): unreferenced script-object load state
static int s_scrLoadObjCount = 0;
static int s_scrLoadObjErrors = 0;
static int s_scrLoadObjInitialized = 0;
