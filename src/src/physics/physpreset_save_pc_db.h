/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef PHYSPRESET_SAVE_PC_DB_H
#define PHYSPRESET_SAVE_PC_DB_H

PhysPreset *varPhysPreset;
PhysPreset *streamPhysPreset;
PhysPreset *outPhysPreset;

PhysPreset * *varPhysPresetPtr;
PhysPreset * *streamPhysPresetPtr;
PhysPreset * *outPhysPresetPtr;

PhysMass *varPhysMass;
PhysMass *streamPhysMass;
PhysMass *outPhysMass;

#endif

void Save_PhysPreset( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_PHYSPRESET, varPhysPreset );
	Save_Stream( atStreamStart, varPhysPreset, sizeof( PhysPreset ), (void **)&outPhysPreset );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varPhysPreset->name;
	streamXString = &streamPhysPreset->name;
	outXString = &outPhysPreset->name;
	Save_XString( false );
	varint = &varPhysPreset->type;
	streamint = &streamPhysPreset->type;
	outint = &outPhysPreset->type;
	Save_int( false );
	varfloat = &varPhysPreset->mass;
	streamfloat = &streamPhysPreset->mass;
	outfloat = &outPhysPreset->mass;
	Save_float( false );
	varfloat = &varPhysPreset->bounce;
	streamfloat = &streamPhysPreset->bounce;
	outfloat = &outPhysPreset->bounce;
	Save_float( false );
	varfloat = &varPhysPreset->friction;
	streamfloat = &streamPhysPreset->friction;
	outfloat = &outPhysPreset->friction;
	Save_float( false );
	varfloat = &varPhysPreset->bulletForceScale;
	streamfloat = &streamPhysPreset->bulletForceScale;
	outfloat = &outPhysPreset->bulletForceScale;
	Save_float( false );
	varfloat = &varPhysPreset->explosiveForceScale;
	streamfloat = &streamPhysPreset->explosiveForceScale;
	outfloat = &outPhysPreset->explosiveForceScale;
	Save_float( false );
	varXString = &varPhysPreset->sndAliasPrefix;
	streamXString = &streamPhysPreset->sndAliasPrefix;
	outXString = &outPhysPreset->sndAliasPrefix;
	Save_XString( false );
	varfloat = &varPhysPreset->piecesSpreadFraction;
	streamfloat = &streamPhysPreset->piecesSpreadFraction;
	outfloat = &outPhysPreset->piecesSpreadFraction;
	Save_float( false );
	varfloat = &varPhysPreset->piecesUpwardVelocity;
	streamfloat = &streamPhysPreset->piecesUpwardVelocity;
	outfloat = &outPhysPreset->piecesUpwardVelocity;
	Save_float( false );
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static PhysPreset *AllocSave_PhysPreset()
{
	return reinterpret_cast< PhysPreset * >( DB_AllocStreamPos( 3 ) );
}

void Save_PhysPresetPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPhysPresetPtr, sizeof( PhysPreset * ), (void **)&outPhysPresetPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varPhysPresetPtr )
	{
		*outPhysPresetPtr = reinterpret_cast< PhysPreset * >( DB_FindStreamData( *varPhysPresetPtr ) );
#line 471
		assert( *outPhysPresetPtr != reinterpret_cast< PhysPreset * >( 0xFFFFFFFF ) );
		if ( !*outPhysPresetPtr )
		{
			*outPhysPresetPtr = AllocSave_PhysPreset();
			varPhysPreset = *varPhysPresetPtr;
			streamPhysPreset = *outPhysPresetPtr;
			DB_AddStreamData( *varPhysPresetPtr, DB_ConvertPointerToAlias( streamPhysPresetPtr, reinterpret_cast< unsigned int * >( outPhysPresetPtr ) ) );
			Save_PhysPreset( true );
		}
	}
	DB_PopStreamPos();
}

void Save_PhysMass( bool atStreamStart )
{
	Save_Stream( atStreamStart, varPhysMass, sizeof( PhysMass ), (void **)&outPhysMass );
	varvec3_t = &varPhysMass->centerOfMass;
	streamvec3_t = &streamPhysMass->centerOfMass;
	outvec3_t = &outPhysMass->centerOfMass;
	Save_vec3_t( false );
	varvec3_t = &varPhysMass->momentsOfInertia;
	streamvec3_t = &streamPhysMass->momentsOfInertia;
	outvec3_t = &outPhysMass->momentsOfInertia;
	Save_vec3_t( false );
	varvec3_t = &varPhysMass->productsOfInertia;
	streamvec3_t = &streamPhysMass->productsOfInertia;
	outvec3_t = &outPhysMass->productsOfInertia;
	Save_vec3_t( false );
}

static PhysPreset * *AllocSave_PhysPresetPtr()
{
	return reinterpret_cast< PhysPreset * * >( DB_AllocStreamPos( 3 ) );
}

static PhysMass *AllocSave_PhysMass()
{
	return reinterpret_cast< PhysMass * >( DB_AllocStreamPos( 3 ) );
}

void Mark_PhysPreset( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysPreset, sizeof( PhysPreset ) );
	varXString = &varPhysPreset->name;
	Mark_XString( false );
	varXString = &varPhysPreset->sndAliasPrefix;
	Mark_XString( false );
}

void Mark_PhysPresetPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varPhysPresetPtr, sizeof( PhysPreset * ) );
	if ( *varPhysPresetPtr )
	{
		if ( !DB_FindStreamData( *varPhysPresetPtr ) )
		{
			varPhysPreset = *varPhysPresetPtr;
			DB_AddStreamData( *varPhysPresetPtr, 0xFFFFFFFF );
			Mark_PhysPreset( true );
		}
	}
}
