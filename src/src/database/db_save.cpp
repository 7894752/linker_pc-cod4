/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "db_primtypes_save_pc.h"
#include "../xanim/xanim_save_pc_db.h"
#include "../physics/physpreset_save_pc_db.h"
#include "../gfx_d3d/r_xsurface_save_pc_db.h"
#include "../qcommon/cm_brush_related_save_xenon_db.h"
#include "../xanim/xmodel_save_pc_db.h"
#include "../gfx_d3d/r_image_save_pc_db.h"
#include "../gfx_d3d/r_water_save_xenon_db.h"
#include "../gfx_d3d/r_material_save_pc_db.h"
#include "../gfx_d3d/r_light_save_pc_db.h"
#include "../gfx_d3d/r_bsp_save_pc_db.h"
#include "../win32/snd_driver_save_pc_db.h"
#include "../universal/com_sndalias_save_pc_db.h"
#include "../EffectsCore/fx_effect_save_xenon_db.h"
#include "../qcommon/map_ents_save_pc_db.h"
#include "../qcommon/com_bsp_save_xenon_db.h"
#include "../qcommon/cm_local_save_xenon_db.h"
#include "../gfx_d3d/r_font_save_xenon_db.h"
#include "../ui/ui_expressions_save_xenon_db.h"

/*
=============
DB_WriteStreamBlock

Writes a raw block of bytes into a specific fastfile stream section.
Dead-code reconstruction (not original source)
=============
*/
void DB_WriteStreamBlock( unsigned int streamIndex, const void *data, int size, void **outPtr )
{
	if ( !data || size <= 0 )
		return;
	DB_PushStreamPos( streamIndex );
	Save_Stream( true, data, size, outPtr );
	DB_PopStreamPos();
}

#include "../ui/ui_shared_save_xenon_db.h"
#include "../stringed/stringed_save_xenon_db.h"
#include "../bgame/bg_weapons_save_xenon_db.h"
#include "../qcommon/rawfile_save_xenon_db.h"
#include "../universal/com_stringtable_save_pc_db.h"
#include "../game/g_bsp_save_xenon_db.h"
#include "../game/pathnode_save_xenon_db.h"
#include "db_assetlist_save_pc.h"
#include "../cgame/cg_effects_save_xenon_db.h"
