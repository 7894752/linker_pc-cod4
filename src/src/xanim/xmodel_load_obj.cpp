/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#line 1
#include <string.h>
#include <math.h>
#include <float.h>
#include "../../common/q_shared.h"
#include "../../common/con_channels.h"
#include "qcommon.h"
#include "com_math.h"
#include "../universal/com_vector.h"
#include "../universal/com_memory.h"
#include "dobj.h"
#include "xmodel.h"
#include "../database/db_assettypes.h"
#include "../gfx_d3d/r_xsurface.h"
#include "../script/scr_memorytree.h"
#include "../script/scr_stringlist.h"
#include "dobj_skel_inlines.h"
#include "../universal/surfaceflags.h"
#include "../universal/q_math.h"
void QuatMultiply(const float *in1, const float *in2, float *out);
char *I_strlwr(char *s);

/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/


#define XMODEL_VERSION 25


extern "C" int FS_ReadFile(const char *, void **);
extern "C" void FS_FreeFile(void *buffer);
static int XModelSurfsPrecache(
	XModel *model, const char *name, void *(*alloc)(int),
	short numSurfs, const char *modelName, XModelSurfs *outSurfs);

#line 39
#include "../universal/consumedata.h"
PhysPreset *PhysPresetPrecache(const char *name, void *(*alloc)(int));
Material *Material_RegisterHandle(const char *name, int imageTrack);
XModel *R_RegisterModel(const char *name);
PhysGeomList *XModel_LoadPhysicsCollMap(const char *name, void *(*alloc)(int));
static bool XModelAllowLoadMesh();
void R_GetXModelBounds(XModel *model, const float axis[3][3], float mins[3], float maxs[3]);

/*
=============
XModel_LoadPhysPreset
=============
*/
PhysPreset *XModel_LoadPhysPreset( const char *name, void *(*alloc)(int) )
{
#line 37
	assert( name );
	return PhysPresetPrecache( name, alloc );
}
/*
=============
ConsumeQuatNoSwap
=============
*/
static void ConsumeQuatNoSwap(const byte **position, short *quaternion)
{
	quaternion[0] = ConsumeShort(position);
	quaternion[1] = ConsumeShort(position);
	quaternion[2] = ConsumeShort(position);
	int iQ[4];
	iQ[0] = quaternion[0];
	iQ[1] = quaternion[1];
	iQ[2] = quaternion[2];
	int t = 32767 * 32767 - iQ[2] * iQ[2] - iQ[1] * iQ[1] - iQ[0] * iQ[0];
	if (t > 0)
		iQ[3] = (int)floorf((float)(sqrt((float)t) + 0.5));
	else
		iQ[3] = 0;
#line 60
	iassert(iQ[3] == (short)iQ[3]);
	quaternion[3] = (short)iQ[3];
}
/*
=============
XModelCalcBasePose
=============
*/
static void XModelCalcBasePose(XModelPartsLoad *parts)
{
	float tempQuat[4];
	unsigned char *parentList = parts->parentList;
	const int numBones = parts->numBones;
	short *quats = parts->quats;
	float *trans = parts->trans;
	DObjAnimMat *quatTrans = parts->baseMat;
	int remaining;

	for (remaining = parts->numRootBones; remaining; --remaining, ++quatTrans)
	{
		Vec3Set(quatTrans->quat, 0.0f, 0.0f, 0.0f);
		quatTrans->quat[3] = 1.0f;
		Vec3Set(quatTrans->trans, 0.0f, 0.0f, 0.0f);
		quatTrans->transWeight = 2.0f;
	}

	for (remaining = numBones - parts->numRootBones; remaining;
	     --remaining, quats += 4, trans += 3, ++quatTrans, ++parentList)
	{
		tempQuat[0] = (float)(quats[0] * (double)(1.0f / 32767.0f));
		tempQuat[1] = (float)(quats[1] * (double)(1.0f / 32767.0f));
		tempQuat[2] = (float)(quats[2] * (double)(1.0f / 32767.0f));
		tempQuat[3] = (float)(quats[3] * (double)(1.0f / 32767.0f));
		QuatMultiply(tempQuat, quatTrans[-*parentList].quat, quatTrans->quat);

		SkelSetQuatWeight(quatTrans);

		LocalMatrixTransformVectorQuatTrans(
		    trans, &quatTrans[-*parentList], quatTrans->trans);
	}
}
/*
=============
XModelPartsLoadFile
=============
*/
static XModelPartsLoad *XModelPartsLoadFile(
	XModel *model, const char *name, void *(*alloc)(int))
{
	char filename[MAX_QPATH];
	unsigned char *buf;
	int len = Com_sprintf(filename, sizeof(filename), "xmodelparts/%s", name);
	if (len < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename);
		return 0;
	}

	const int fileSize = FS_ReadFile(filename, (void **)(&buf));
	if (fileSize < 0)
	{
#line 144
		iassert(!buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelparts '%s' not found\n", name);
		return 0;
	}
	if (!fileSize)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelparts '%s' has 0 length\n", name);
		FS_FreeFile(buf);
		return 0;
	}
#line 156
	iassert(buf);

	const byte *pos = buf;
	const short version = ConsumeShort(&pos);
	if (version != XMODEL_VERSION)
	{
		FS_FreeFile(buf);
		Com_PrintError(
		    CON_CHANNEL_ANIM, "ERROR: xmodelparts '%s' out of date (version %d, expecting %d).\n",
		    name, version, XMODEL_VERSION);
		return 0;
	}

	int i;
	const short numChildBones = ConsumeShort(&pos);
	const int numRootBones = ConsumeShort(&pos);
	const int numBones = numRootBones + numChildBones;
	unsigned short *boneNames = (unsigned short *)alloc(2 * numBones);
	model->memUsage += 2 * numBones;
	if (numBones >= DOBJ_MAX_PARTS)
	{
		FS_FreeFile(buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' has more than %d bones\n", name, DOBJ_MAX_PARTS - 1);
		return 0;
	}

	const int parentListBytes = numChildBones;
	unsigned char *parentList = parentListBytes
	                                ? (unsigned char *)alloc(parentListBytes)
	                                : 0;
	model->memUsage += parentListBytes;
	XModelPartsLoad *modelParts = (XModelPartsLoad *)alloc(sizeof(XModelPartsLoad));
	model->memUsage += sizeof(XModelPartsLoad);
	modelParts->parentList = parentList;
	modelParts->boneNames = boneNames;
	int allocationSize = sizeof(DObjAnimMat) * numBones;
	modelParts->baseMat = (DObjAnimMat *)alloc(allocationSize);
	model->memUsage += allocationSize;
	if (numChildBones)
	{
		modelParts->quats = (short *)alloc(8 * numChildBones);
		model->memUsage += 8 * numChildBones;
		allocationSize = 16 * numChildBones;
		modelParts->trans = (float *)alloc(allocationSize);
		model->memUsage += allocationSize;
	}
	else
	{
		modelParts->quats = 0;
		modelParts->trans = 0;
	}
	modelParts->partClassification = (unsigned char *)alloc(numBones);
	model->memUsage += numBones;
	modelParts->numBones = (unsigned char)numBones;
#line 219
	iassert(modelParts->numBones == numBones);
	modelParts->numRootBones = (unsigned char)numRootBones;
#line 222
	iassert(modelParts->numRootBones == numRootBones);

	short *quats = modelParts->quats;
	float *trans = modelParts->trans;
	for (i = numRootBones; i < numBones; ++i)
	{
		const int index = *pos++;
#line 232
		iassert(index >= 0);
#line 233
		iassert(index < i);
		*parentList = (unsigned char)(i - index);
#line 235
		iassert(i - index == *parentList);
		trans[0] = ConsumeFloat(&pos);
		trans[1] = ConsumeFloat(&pos);
		trans[2] = ConsumeFloat(&pos);
		ConsumeQuatNoSwap(&pos, quats);
		quats += 4;
		trans += 3;
		++parentList;
	}
	for (i = 0; i < numBones; ++i)
	{
		const char *boneName = (const char *)pos;
		const unsigned int length = strlen(boneName) + 1;
		boneNames[i] = (unsigned short)SL_GetStringOfSize(boneName, 0, length, MT_TYPE_MODEL_PART);
		pos += length;
	}
	memcpy(modelParts->partClassification, pos, numBones);
	pos += numBones;
	const bool useBones = *pos++ != 0;
	FS_FreeFile(buf);
	XModelCalcBasePose(modelParts);
	if (!useBones)
		memset(modelParts->trans, 0, 16 * numChildBones);
	return modelParts;
}
/*
=============
XModelLoadConfigFile
=============
*/
static bool XModelLoadConfigFile(const char *name, const byte **pos, XModelConfig *config)
{
	const short version = ConsumeShort(pos);
	if (version != XMODEL_VERSION)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' out of date (version %d, expecting %d).\n",
		               name, version, XMODEL_VERSION);
		return false;
	}
	config->flags = **pos;
	++*pos;
	config->mins[0] = ConsumeFloat(pos);
	config->mins[1] = ConsumeFloat(pos);
	config->mins[2] = ConsumeFloat(pos);
	config->maxs[0] = ConsumeFloat(pos);
	config->maxs[1] = ConsumeFloat(pos);
	config->maxs[2] = ConsumeFloat(pos);
	strcpy(config->physicsPresetFilename, (const char *)(*pos));
	*pos += strlen((const char *)(*pos)) + 1;
	for (int lod = 0; lod < MAX_LODS; ++lod)
	{
		config->entries[lod].dist = ConsumeFloat(pos);
		strcpy(config->entries[lod].filename, (const char *)(*pos));
		*pos += strlen((const char *)(*pos)) + 1;
	}
	config->collLod = ConsumeLong(pos);
	return true;
}
/*
=============
XModelLoadCollData
=============
*/
static void XModelLoadCollData(
	const byte **pos, XModel *model, void *(*alloc)(int), const char *name)
{
#line 319
	iassert(!model->contents);
	float plane[4], svec[4], tvec[4];
	model->numCollSurfs = ConsumeLong(pos);
	if (!model->numCollSurfs)
	{
#line 323
		iassert(!model->collSurfs);
		return;
	}
	model->collSurfs = (XModelCollSurf_s *)alloc(sizeof(XModelCollSurf_s) * model->numCollSurfs);
	for (int surfIndex = 0; surfIndex < model->numCollSurfs; ++surfIndex)
	{
		XModelCollSurf_s *surf = &model->collSurfs[surfIndex];
		const int numCollTris = ConsumeLong(pos);
#line 334
		iassert(numCollTris);
		surf->numCollTris = numCollTris;
		surf->collTris = (XModelCollTri_s *)alloc(sizeof(XModelCollTri_s) * numCollTris);
		for (int triIndex = 0; triIndex < numCollTris; ++triIndex)
		{
			plane[0] = ConsumeFloat(pos);
			plane[1] = ConsumeFloat(pos);
			plane[2] = ConsumeFloat(pos);
			plane[3] = ConsumeFloat(pos);
#line 348
			assertWithString( I_fabs( Vec3Length( plane ) - 1.0f ) < 0.01f, name );
			svec[0] = ConsumeFloat(pos);
			svec[1] = ConsumeFloat(pos);
			svec[2] = ConsumeFloat(pos);
			svec[3] = ConsumeFloat(pos);
			tvec[0] = ConsumeFloat(pos);
			tvec[1] = ConsumeFloat(pos);
			tvec[2] = ConsumeFloat(pos);
			tvec[3] = ConsumeFloat(pos);
			XModelCollTri_s *tri = &surf->collTris[triIndex];
			Vec4Copy(plane, tri->plane);
			Vec4Copy(svec, tri->svec);
			Vec4Copy(tvec, tri->tvec);
		}
		surf->mins[0] = ConsumeFloat(pos) - 0.001f;
		surf->mins[1] = ConsumeFloat(pos) - 0.001f;
		surf->mins[2] = ConsumeFloat(pos) - 0.001f;
		surf->maxs[0] = ConsumeFloat(pos) + 0.001f;
		surf->maxs[1] = ConsumeFloat(pos) + 0.001f;
		surf->maxs[2] = ConsumeFloat(pos) + 0.001f;
		surf->boneIdx = ConsumeLong(pos);
		surf->contents = ConsumeLong(pos) & ~(CONTENTS_TRANSLUCENT | CONTENTS_NONCOLLIDING);
#line 379
		iassert(!surf->contents || (surf->boneIdx >= 0));
		surf->surfFlags = ConsumeLong(pos);
		model->contents |= surf->contents;
	}
}
#line 1220
/*
=============
XModelPartsPrecache
=============
*/
static XModelPartsLoad *XModelPartsPrecache(XModel *model, const char *name, void *(*alloc)(int))
{
	XModelPartsLoad *parts = XModelPartsFindData(name);
	if (parts)
		return parts;
	parts = XModelPartsLoadFile(model, name, alloc);
	if (!parts)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: Cannot find xmodelparts '%s'.\n", name);
		return 0;
	}
	XModelPartsSetData(name, parts, alloc);
	return parts;
}
/*
=============
XModelCopyXModelParts
=============
*/
void XModelCopyXModelParts(const XModelPartsLoad *modelParts, XModel *model)
{
	model->numBones = modelParts->numBones;
	model->numRootBones = modelParts->numRootBones;
	model->boneNames = modelParts->boneNames;
	model->parentList = modelParts->parentList;
	model->quats = modelParts->quats;
	model->trans = modelParts->trans;
	model->partClassification = modelParts->partClassification;
	model->baseMat = modelParts->baseMat;
}
/*
=============
XModelLoadFile
=============
*/
static XModel *XModelLoadFile(const char *name, void *(*alloc)(int), void *(*allocColl)(int))
{
	int i;
	char path[MAX_QPATH];
	char materialName[256];
	void *buf;
	XModelConfig config;
	XModelSurfs loadedSurfs;
	float diff[3];
	float axis[3][3];

	if (Com_IsLegacyXModelName(name))
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: Remove xmodel prefix from model name '%s'\n", name);
		return 0;
	}
	if (Com_sprintf(path, sizeof(path), "xmodel/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", path);
		return 0;
	}

	const int length = FS_ReadFile(path, &buf);
	if (length < 0)
	{
#line 478
		iassert(!buf);
		if (strstr(name, "shadow"))
			return 0;
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' not found\n", name);
		return 0;
	}
	if (!length)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodel '%s' has 0 length\n", name);
		FS_FreeFile(buf);
		return 0;
	}
	const byte *pos = (unsigned char *)buf;
	if (!XModelLoadConfigFile(name, &pos, &config))
	{
		FS_FreeFile(buf);
		return 0;
	}

	XModel *model = (XModel *)alloc(sizeof(XModel));
	model->memUsage = sizeof(XModel);
	XModelLoadCollData(&pos, model, allocColl, name);
	model->numLods = 0;
	const byte *surfaceNames = pos;
	int numsurfs = 0;
	for (i = 0; i < MAX_LODS; ++i)
	{
		XModelLodInfo *info = &model->lodInfo[i];
		if (config.entries[i].filename[0])
		{
#line 518
			iassert(i == model->numLods);
			++model->numLods;
			info->numsurfs = (unsigned short)ConsumeShort(&pos);
			numsurfs += info->numsurfs;
			for (int surface = 0; surface < info->numsurfs; ++surface)
			{
				const char *surfaceName = (const char *)pos;
				pos += strlen(surfaceName) + 1;
			}
		}
		info->dist = config.entries[i].dist != 0.0f ? config.entries[i].dist : 1000000.0f;
	}
#line 533
	iassert(model->numLods);
	XModelPartsLoad *parts = XModelPartsPrecache(model, config.entries[0].filename, alloc);
	if (!parts)
	{
		FS_FreeFile(buf);
		return 0;
	}
	XModelCopyXModelParts(parts, model);
	const int numBones = model->numBones;
	XBoneInfo *boneInfos = (XBoneInfo *)alloc(sizeof(XBoneInfo) * numBones);
	model->memUsage += sizeof(XBoneInfo) * numBones;
	for (int bone = 0; bone < numBones; ++bone)
	{
		XBoneInfo *info = &boneInfos[bone];
		float *mins = info->bounds[0];
		mins[0] = ConsumeFloat(&pos);
		mins[1] = ConsumeFloat(&pos);
		mins[2] = ConsumeFloat(&pos);
		float *maxs = info->bounds[1];
		maxs[0] = ConsumeFloat(&pos);
		maxs[1] = ConsumeFloat(&pos);
		maxs[2] = ConsumeFloat(&pos);
		float *offset = info->offset;
		offset[0] = (mins[0] + maxs[0]) * 0.5;
		offset[1] = (mins[1] + maxs[1]) * 0.5;
		offset[2] = (mins[2] + maxs[2]) * 0.5;
		Vec3Sub(maxs, offset, diff);
		info->radiusSquared = Vec3LengthSq(diff);
	}
	model->boneInfo = boneInfos;
	model->lodRampType = XMODEL_LOD_RAMP_RIGID;
	pos = surfaceNames;
	if (XModelAllowLoadMesh())
	{
#line 579
		iassert(config.entries[0].filename[0]);
		model->numsurfs = (unsigned char)numsurfs;
#line 582
		iassert(model->numsurfs == numsurfs);
		model->surfs = (XSurface *)alloc(sizeof(XSurface) * numsurfs);
		model->materialHandles = (Material **)alloc(sizeof(Material *) * numsurfs);
		int surfIndex = 0;
		for (i = 0; i < MAX_LODS; ++i)
		{
			XModelLodInfo *modelLodInfo = &model->lodInfo[i];
			if (!config.entries[i].filename[0])
				continue;
			pos += sizeof(unsigned short);
			if (!XModelSurfsPrecache(model, config.entries[i].filename, alloc,
			                         modelLodInfo->numsurfs, name, &loadedSurfs))
			{
				FS_FreeFile(buf);
				return 0;
			}
			memcpy(modelLodInfo->partBits, loadedSurfs.partBits, sizeof(modelLodInfo->partBits));
			modelLodInfo->surfIndex = (unsigned short)surfIndex;
#line 611
			iassert(modelLodInfo->surfIndex == surfIndex);
			modelLodInfo->lod = truncate_cast<unsigned char>(i);
			modelLodInfo->smcIndexPlusOne = 0;
			for (int surface = 0; surface < modelLodInfo->numsurfs; ++surface)
			{
				const char *material = (const char *)pos;
				pos += strlen(material) + 1;
				if (!strcmp(material, "$default"))
					material = "$default3d";
				Com_sprintf(materialName, sizeof(materialName), "%s%s", "mc/", material);
				model->materialHandles[surfIndex] = Material_RegisterHandle(materialName, 8);
				if (loadedSurfs.surfs[surface].deformed)
					model->lodRampType = XMODEL_LOD_RAMP_SKINNED;
				memcpy(&model->surfs[surfIndex], &loadedSurfs.surfs[surface], sizeof(XSurface));
				++surfIndex;
			}
		}
#line 667
		iassert(surfIndex == numsurfs);
		Vec3Set(axis[0], 1.0f, 0.0f, 0.0f);
		Vec3Set(axis[1], 0.0f, 1.0f, 0.0f);
		Vec3Set(axis[2], 0.0f, 0.0f, 1.0f);
		R_GetXModelBounds(model, axis, model->mins, model->maxs);
	}
	FS_FreeFile(buf);
#line 684
	iassert(config.maxs[0] >= 0.0f);
	model->radius = config.maxs[0];
	model->collLod = (short)config.collLod;
#line 689
	iassert(model->collLod < model->numLods);
	model->flags = config.flags;
	if (config.physicsPresetFilename[0])
		model->physPreset = PhysPresetPrecache(config.physicsPresetFilename, alloc);
	model->physGeoms = XModel_LoadPhysicsCollMap(name, alloc);
	return model;
}
/*
=============
XModelAllowLoadMesh
=============
*/
static bool XModelAllowLoadMesh()
{
	return true;
}
void XModelReadSurface(XModel *, const unsigned char **, void *(*)(int), XSurface *);

/*
=============
XModelReadSurfaces
=============
*/
static void XModelReadSurfaces(XModel *model, const char *name, XModelSurfs *surfaces, int modelPartBits[4], int surfCount, const byte **pos, void *(*alloc)(int))
{
	XSurface *surfs = surfaces->surfs;
#line 720
	iassert(surfs);
	iassert(modelPartBits);
	iassert(surfCount > 0);
	iassert(pos);
	iassert(*pos);
	int baseTriIndex = 0;
	int baseVertIndex = 0;
	for (int i = 0; i < surfCount; ++i)
	{
		XSurface *surface = &surfs[i];
		XModelReadSurface(model, pos, alloc, surface);
		modelPartBits[0] |= surface->partBits[0];
		modelPartBits[1] |= surface->partBits[1];
		modelPartBits[2] |= surface->partBits[2];
		modelPartBits[3] |= surface->partBits[3];
		surface->baseTriIndex = truncate_cast<unsigned short>(baseTriIndex);
		surface->baseVertIndex = truncate_cast<unsigned short>(baseVertIndex);
		baseTriIndex += surface->triCount;
		baseVertIndex += surface->vertCount;
	}
}
/*
=============
R_XModelSurfsLoadFile
=============
*/
static XModelSurfs *R_XModelSurfsLoadFile(
	XModel *model, const char *name, void *(*alloc)(int),
	short modelNumSurfs, const char *modelName)
{
	const byte *pos;
	char filename[MAX_QPATH];
	unsigned char *buf;
	if (Com_sprintf(filename, sizeof(filename), "xmodelsurfs/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename);
		return 0;
	}
	const int fileSize = FS_ReadFile(filename, (void **)(&buf));
	if (fileSize < 0)
	{
#line 835
		assert(!buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelsurf '%s' not found\n", name);
		return 0;
	}
	if (!fileSize)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelsurf '%s' has 0 length\n", name);
		FS_FreeFile(buf);
		return 0;
	}
#line 847
	assert(buf);
	pos = buf;
	const short version = ConsumeShort(&pos);
	if (version != XMODEL_VERSION)
	{
		FS_FreeFile(buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelsurfs '%s' out of date (version %d, expecting %d).\n", name, version, XMODEL_VERSION);
		return 0;
	}
	const short numSurfs = ConsumeShort(&pos);
	if (numSurfs != modelNumSurfs)
	{
		FS_FreeFile(buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: File conflict (between non-iwd and iwd file) on xmodelsurfs '%s' for xmodel '%s'.\n"
		               "Rename the export file to fix.\n",
		               name, modelName);
		return 0;
	}
	const int size = sizeof(XSurface) * modelNumSurfs + sizeof(XModelSurfs);
	XModelSurfs *modelSurfs = (XModelSurfs *)alloc(size);
	model->memUsage += size;
	modelSurfs->surfs = (XSurface *)(modelSurfs + 1);
	XModelReadSurfaces(model, name, modelSurfs, modelSurfs->partBits, modelNumSurfs, &pos, alloc);
	FS_FreeFile(buf);
	return modelSurfs;
}
/*
=============
XModelSurfsPrecache
=============
*/
static int XModelSurfsPrecache(
	XModel *model, const char *name, void *(*alloc)(int),
	short numSurfs, const char *modelName, XModelSurfs *outSurfs)
{
	XModelSurfs *modelSurfs = XModelSurfsFindData(name);
	if (modelSurfs)
	{
#line 890
		iassert(modelSurfs);
		memcpy(outSurfs, modelSurfs, sizeof(*outSurfs));
		return 1;
	}
	modelSurfs = R_XModelSurfsLoadFile(model, name, alloc, numSurfs, modelName);
	if (!modelSurfs)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: Cannot find 'xmodelsurfs '%s'.\n", name);
		return 0;
	}
	XModelSurfsSetData(name, modelSurfs, alloc);
	memcpy(outSurfs, modelSurfs, sizeof(*outSurfs));
	return 1;
}
/*
=============
R_GetXModelBounds
=============
*/
void R_GetXModelBounds( XModel *model, const float axis[3][3], float mins[3], float maxs[3] )
{
	Vec3Set( mins, FLT_MAX, FLT_MAX, FLT_MAX );
	Vec3Set( maxs, -FLT_MAX, -FLT_MAX, -FLT_MAX );
	XSurface *surfaces;
	int surfaceCount = XModelGetSurfaces( model, &surfaces, 0 );
#line 922
	assert( surfaces );
	float (*verts)[3] = (float (*)[3])Hunk_AllocateTempMemoryInternal( 32768 * 3 * sizeof( float ) );
#line 926
	assert( surfaceCount > 0 );

	for ( int surfIndex = 0; surfIndex < surfaceCount; ++surfIndex )
	{
		XSurface *surface = &surfaces[surfIndex];
		int vertCount = XSurfaceGetNumVerts( surface );
		XSurfaceGetVerts( surface, verts[0], NULL, NULL );
#line 933
		assert( vertCount > 0 );
		for ( int vertIndex = 0; vertIndex < vertCount; ++vertIndex )
			for ( int component = 0; component < 3; ++component )
			{
				float coordinate = verts[vertIndex][0] * axis[0][component] + verts[vertIndex][1] * axis[1][component] + verts[vertIndex][2] * axis[2][component];
				if ( mins[component] > coordinate )
					mins[component] = coordinate;
				if ( maxs[component] < coordinate )
					maxs[component] = coordinate;
			}
	}
	Hunk_FreeTempMemory( verts );
}

/* Dead-code reconstruction (not original source) */
unsigned char XModelGetFlags(const XModel *model)
{
	return model->flags;
}
/*
=============
XModelLoadPiecesFile
=============
*/
/* Dead-code reconstruction (not original source) */
XModelPieces *XModelLoadPiecesFile(const char *name, void *(*alloc)(int))
{
	char filename[MAX_QPATH];
	char pieceName[MAX_QPATH];
	if (Com_sprintf(filename, sizeof(filename), "xmodelpieces/%s", name) < 0)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: filename '%s' too long\n", filename);
		return 0;
	}
	unsigned char *buf;
	const int length = FS_ReadFile(filename, (void **)(&buf));
	if (length < 0)
	{
#line 1106
		iassert(!buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelpieces '%s' not found\n", name);
		return 0;
	}
	if (!length)
	{
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelpieces '%s' has 0 length\n", name);
		FS_FreeFile(buf);
		return 0;
	}
#line 1118
	iassert(buf);
	const unsigned char *readCursor = buf;
	const int version = ConsumeShort(&readCursor);
	if (version != 1)
	{
		FS_FreeFile(buf);
		Com_PrintError(CON_CHANNEL_ANIM, "ERROR: xmodelpieces '%s' out of date (version %d, expecting %d).\n", name, version, 1);
		return 0;
	}
	XModelPieces *xmodelPieces = (XModelPieces *)alloc(sizeof(XModelPieces));
#line 1130
	iassert(xmodelPieces);
	xmodelPieces->numpieces = ConsumeShort(&readCursor);
	xmodelPieces->pieces = (XModelPiece *)alloc(sizeof(XModelPiece) * xmodelPieces->numpieces);
	for (int i = 0; i < xmodelPieces->numpieces; ++i)
	{
		XModelPiece *piece = &xmodelPieces->pieces[i];
		const int nameLength = strlen((const char *)readCursor) + 1;
		if (nameLength > (int)sizeof(pieceName))
		{
			Com_PrintError(CON_CHANNEL_ANIM, "ERROR: piecename '%s' too long\n", readCursor);
			FS_FreeFile(buf);
			return 0;
		}
		strcpy(pieceName, (const char *)readCursor);
		readCursor += nameLength;
		piece->model = R_RegisterModel(pieceName);
		if (!piece->model)
		{
			Com_PrintError(CON_CHANNEL_ERROR, "ERROR: xmodel piece '%s' missing from pieces model 's%'\n", pieceName, filename);
			FS_FreeFile(buf);
			return 0;
		}
		piece->offset[0] = ConsumeFloat(&readCursor);
		piece->offset[1] = ConsumeFloat(&readCursor);
		piece->offset[2] = ConsumeFloat(&readCursor);
	}
	FS_FreeFile(buf);
	return xmodelPieces;
}
/* Dead-code reconstruction (not original source) */
XModelPieces *XModelPiecesPrecache(const char *name, void *(*alloc)(int))
{
#line 1177
	assert(name);
	assert(name[0]);
	XModelPieces *pieces = (XModelPieces *)Hunk_FindDataForFile(8, name);
	if (pieces)
		return pieces;
	pieces = XModelLoadPiecesFile(name, alloc);
	if (pieces)
	{
		pieces->name = Hunk_SetDataForFile(8, name, pieces, alloc);
		return pieces;
	}
	return NULL;
}
/* Dead-code reconstruction (not original source) */
int XModelCalcBaseBounds(const XModel *model, const float axis[3][3], float mins[3], float maxs[3])
{
	if (!model->numCollSurfs)
	{
#line 1218
		assert(!model->contents);
		return 0;
	}
	mins[0] = FLT_MAX;
	mins[1] = FLT_MAX;
	mins[2] = FLT_MAX;
	maxs[0] = -FLT_MAX;
	maxs[1] = -FLT_MAX;
	maxs[2] = -FLT_MAX;
	for (int i = 0; i < model->numCollSurfs; ++i)
	{
		const XModelCollSurf_s *surf = &model->collSurfs[i];
		for (int corner = 0; corner < 8; ++corner)
		{
			float localPt[3], worldPt[3];
			localPt[0] = (corner & 1) ? surf->mins[0] : surf->maxs[0];
			localPt[1] = (corner & 2) ? surf->mins[1] : surf->maxs[1];
			localPt[2] = (corner & 4) ? surf->mins[2] : surf->maxs[2];
			MatrixTransformVector(localPt, axis, worldPt);
			for (int j = 0; j < 3; ++j)
			{
				if (mins[j] > worldPt[j])
					mins[j] = worldPt[j];
				if (maxs[j] < worldPt[j])
					maxs[j] = worldPt[j];
			}
		}
	}
	return 1;
}
/*
=============
XModelLoad
=============
*/
XModel *XModelLoad(const char *name, void *(*alloc)(int), void *(*allocColl)(int))
{
	return XModelLoadFile(name, alloc, allocColl);
}

extern PhysPreset *PhysPresetPrecache( const char *name, void *(*alloc)(int) );

int marker_xmodel_load_obj;
