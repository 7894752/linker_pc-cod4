/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/
#line 1
#ifndef UI_SHARED_SAVE_XENON_DB_H
#define UI_SHARED_SAVE_XENON_DB_H

columnInfo_s *varcolumnInfo_t;
columnInfo_s *streamcolumnInfo_t;
columnInfo_s *outcolumnInfo_t;

rectDef_s *varrectDef_t;
rectDef_s *streamrectDef_t;
rectDef_s *outrectDef_t;

Rectangle *varUiRectangle;
Rectangle *streamUiRectangle;
Rectangle *outUiRectangle;

listBoxDef_s *varlistBoxDef_t;
listBoxDef_s *streamlistBoxDef_t;
listBoxDef_s *outlistBoxDef_t;

listBoxDef_s * *varlistBoxDef_ptr;
listBoxDef_s * *streamlistBoxDef_ptr;
listBoxDef_s * *outlistBoxDef_ptr;

editFieldDef_s *vareditFieldDef_t;
editFieldDef_s *streameditFieldDef_t;
editFieldDef_s *outeditFieldDef_t;

editFieldDef_s * *vareditFieldDef_ptr;
editFieldDef_s * *streameditFieldDef_ptr;
editFieldDef_s * *outeditFieldDef_ptr;

multiDef_s *varmultiDef_t;
multiDef_s *streammultiDef_t;
multiDef_s *outmultiDef_t;

multiDef_s * *varmultiDef_ptr;
multiDef_s * *streammultiDef_ptr;
multiDef_s * *outmultiDef_ptr;

windowDef_t *varwindowDef_t;
windowDef_t *streamwindowDef_t;
windowDef_t *outwindowDef_t;

Window *varWindow;
Window *streamWindow;
Window *outWindow;

extern ItemKeyHandler *varItemKeyHandler;
extern ItemKeyHandler *streamItemKeyHandler;
extern ItemKeyHandler *outItemKeyHandler;

ItemKeyHandlerNext *varItemKeyHandlerNext;
ItemKeyHandlerNext *streamItemKeyHandlerNext;
ItemKeyHandlerNext *outItemKeyHandlerNext;

ItemKeyHandler *varItemKeyHandler;
ItemKeyHandler *streamItemKeyHandler;
ItemKeyHandler *outItemKeyHandler;

extern itemDef_t *varitemDef_t;

itemDefData_t *varitemDefData_t;
itemDefData_t *streamitemDefData_t;
itemDefData_t *outitemDefData_t;

itemDef_t *varitemDef_t;
itemDef_t *streamitemDef_t;
itemDef_t *outitemDef_t;

itemDef_t * *varitemDef_ptr;
itemDef_t * *streamitemDef_ptr;
itemDef_t * *outitemDef_ptr;

menuDef_t *varmenuDef_t;
menuDef_t *streammenuDef_t;
menuDef_t *outmenuDef_t;

menuDef_t * *varmenuDef_ptr;
menuDef_t * *streammenuDef_ptr;
menuDef_t * *outmenuDef_ptr;

MenuList *varMenuList;
MenuList *streamMenuList;
MenuList *outMenuList;

MenuList * *varMenuListPtr;
MenuList * *streamMenuListPtr;
MenuList * *outMenuListPtr;

#endif

static listBoxDef_s *AllocSave_listBoxDef_t();
static editFieldDef_s *AllocSave_editFieldDef_t();
static multiDef_s *AllocSave_multiDef_t();
static ItemKeyHandlerNext *AllocSave_ItemKeyHandlerNext();
void Save_ItemKeyHandlerNext( bool atStreamStart );
static void Mark_ItemKeyHandlerNext( bool atStreamStart );
void Mark_editFieldDef_ptr( bool atStreamStart );
void Mark_multiDef_ptr( bool atStreamStart );

// Dead-code reconstruction (not original source)
void DB_ValidateUiSharedStreamStart( bool atStreamStart )
{
	assert( atStreamStart );
}

void Save_columnInfo_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varcolumnInfo_t, sizeof( columnInfo_s ), (void **)&outcolumnInfo_t );
	varint = &varcolumnInfo_t->pos;
	streamint = &streamcolumnInfo_t->pos;
	outint = &outcolumnInfo_t->pos;
	Save_int( false );
	varint = &varcolumnInfo_t->width;
	streamint = &streamcolumnInfo_t->width;
	outint = &outcolumnInfo_t->width;
	Save_int( false );
	varint = &varcolumnInfo_t->maxChars;
	streamint = &streamcolumnInfo_t->maxChars;
	outint = &outcolumnInfo_t->maxChars;
	Save_int( false );
	varint = &varcolumnInfo_t->alignment;
	streamint = &streamcolumnInfo_t->alignment;
	outint = &outcolumnInfo_t->alignment;
	Save_int( false );
}

void Save_columnInfo_tArray( bool atStreamStart, int count )
{
	columnInfo_s *var;
	columnInfo_s *stream;
	columnInfo_s *out;
	int i;

	Save_Stream( atStreamStart, varcolumnInfo_t, count * sizeof( columnInfo_s ), (void **)&outcolumnInfo_t );
	var = varcolumnInfo_t;
	stream = streamcolumnInfo_t;
	out = outcolumnInfo_t;
	for ( i = 0; i < count; ++i )
	{
		varcolumnInfo_t = var;
		streamcolumnInfo_t = stream;
		outcolumnInfo_t = out;
		Save_columnInfo_t( false );
		++var;
		++stream;
		++out;
	}
}

void Save_rectDef_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varrectDef_t, sizeof( rectDef_s ), (void **)&outrectDef_t );
	varfloat = &varrectDef_t->x;
	streamfloat = &streamrectDef_t->x;
	outfloat = &outrectDef_t->x;
	Save_float( false );
	varfloat = &varrectDef_t->y;
	streamfloat = &streamrectDef_t->y;
	outfloat = &outrectDef_t->y;
	Save_float( false );
	varfloat = &varrectDef_t->w;
	streamfloat = &streamrectDef_t->w;
	outfloat = &outrectDef_t->w;
	Save_float( false );
	varfloat = &varrectDef_t->h;
	streamfloat = &streamrectDef_t->h;
	outfloat = &outrectDef_t->h;
	Save_float( false );
	varint = &varrectDef_t->horzAlign;
	streamint = &streamrectDef_t->horzAlign;
	outint = &outrectDef_t->horzAlign;
	Save_int( false );
	varint = &varrectDef_t->vertAlign;
	streamint = &streamrectDef_t->vertAlign;
	outint = &outrectDef_t->vertAlign;
	Save_int( false );
}

static void Save_UiRectangle( bool atStreamStart )
{
	Save_Stream( atStreamStart, varUiRectangle, sizeof( Rectangle ), (void **)&outUiRectangle );
	varrectDef_t = varUiRectangle;
	streamrectDef_t = streamUiRectangle;
	outrectDef_t = outUiRectangle;
	Save_rectDef_t( false );
}

void Save_UiRectangleArray( bool atStreamStart, int count )
{
	Rectangle *var;
	Rectangle *stream;
	Rectangle *out;
	int i;

	Save_Stream( atStreamStart, varUiRectangle, count * sizeof( Rectangle ), (void **)&outUiRectangle );
	var = varUiRectangle;
	stream = streamUiRectangle;
	out = outUiRectangle;
	for ( i = 0; i < count; ++i )
	{
		varUiRectangle = var;
		streamUiRectangle = stream;
		outUiRectangle = out;
		Save_UiRectangle( false );
		++var;
		++stream;
		++out;
	}
}

static ItemKeyHandler *AllocSave_ItemKeyHandler()
{
	return reinterpret_cast< ItemKeyHandler * >( DB_AllocStreamPos( 3 ) );
}

void Save_listBoxDef_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varlistBoxDef_t, sizeof( listBoxDef_s ), (void **)&outlistBoxDef_t );
	varint = varlistBoxDef_t->startPos;
	streamint = streamlistBoxDef_t->startPos;
	outint = outlistBoxDef_t->startPos;
	Save_intArray( false, 1 );
	varint = varlistBoxDef_t->endPos;
	streamint = streamlistBoxDef_t->endPos;
	outint = outlistBoxDef_t->endPos;
	Save_intArray( false, 1 );
	varint = &varlistBoxDef_t->drawPadding;
	streamint = &streamlistBoxDef_t->drawPadding;
	outint = &outlistBoxDef_t->drawPadding;
	Save_int( false );
	varfloat = &varlistBoxDef_t->elementWidth;
	streamfloat = &streamlistBoxDef_t->elementWidth;
	outfloat = &outlistBoxDef_t->elementWidth;
	Save_float( false );
	varfloat = &varlistBoxDef_t->elementHeight;
	streamfloat = &streamlistBoxDef_t->elementHeight;
	outfloat = &outlistBoxDef_t->elementHeight;
	Save_float( false );
	varint = &varlistBoxDef_t->elementStyle;
	streamint = &streamlistBoxDef_t->elementStyle;
	outint = &outlistBoxDef_t->elementStyle;
	Save_int( false );
	varint = &varlistBoxDef_t->numColumns;
	streamint = &streamlistBoxDef_t->numColumns;
	outint = &outlistBoxDef_t->numColumns;
	Save_int( false );
	varcolumnInfo_t = varlistBoxDef_t->columnInfo;
	streamcolumnInfo_t = streamlistBoxDef_t->columnInfo;
	outcolumnInfo_t = outlistBoxDef_t->columnInfo;
	Save_columnInfo_tArray( false, 16 );
	varXString = &varlistBoxDef_t->doubleClick;
	streamXString = &streamlistBoxDef_t->doubleClick;
	outXString = &outlistBoxDef_t->doubleClick;
	Save_XString( false );
	varqboolean = &varlistBoxDef_t->notselectable;
	streamqboolean = &streamlistBoxDef_t->notselectable;
	outqboolean = &outlistBoxDef_t->notselectable;
	Save_qboolean( false );
	varqboolean = &varlistBoxDef_t->noScrollBars;
	streamqboolean = &streamlistBoxDef_t->noScrollBars;
	outqboolean = &outlistBoxDef_t->noScrollBars;
	Save_qboolean( false );
	varqboolean = &varlistBoxDef_t->usePaging;
	streamqboolean = &streamlistBoxDef_t->usePaging;
	outqboolean = &outlistBoxDef_t->usePaging;
	Save_qboolean( false );
	varvec4_t = &varlistBoxDef_t->selectBorder;
	streamvec4_t = &streamlistBoxDef_t->selectBorder;
	outvec4_t = &outlistBoxDef_t->selectBorder;
	Save_vec4_t( false );
	varvec4_t = &varlistBoxDef_t->disableColor;
	streamvec4_t = &streamlistBoxDef_t->disableColor;
	outvec4_t = &outlistBoxDef_t->disableColor;
	Save_vec4_t( false );
	varMaterialHandle = &varlistBoxDef_t->selectIcon;
	streamMaterialHandle = &streamlistBoxDef_t->selectIcon;
	outMaterialHandle = &outlistBoxDef_t->selectIcon;
	Save_MaterialHandle( false );
}

void Save_listBoxDef_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varlistBoxDef_ptr, sizeof( listBoxDef_s * ), (void **)&outlistBoxDef_ptr );
	if ( *varlistBoxDef_ptr )
	{
#line 2861
		assert( !DB_FindStreamData( *varlistBoxDef_ptr ) );
		*outlistBoxDef_ptr = AllocSave_listBoxDef_t();
		varlistBoxDef_t = *varlistBoxDef_ptr;
		streamlistBoxDef_t = *outlistBoxDef_ptr;
		DB_AddStreamPointer( *varlistBoxDef_ptr, *outlistBoxDef_ptr );
		*outlistBoxDef_ptr = reinterpret_cast< listBoxDef_s * >( 0xFFFFFFFF );
		Save_listBoxDef_t( true );
	}
}

void Save_editFieldDef_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, vareditFieldDef_t, sizeof( editFieldDef_s ), (void **)&outeditFieldDef_t );
	varfloat = &vareditFieldDef_t->minVal;
	streamfloat = &streameditFieldDef_t->minVal;
	outfloat = &outeditFieldDef_t->minVal;
	Save_float( false );
	varfloat = &vareditFieldDef_t->maxVal;
	streamfloat = &streameditFieldDef_t->maxVal;
	outfloat = &outeditFieldDef_t->maxVal;
	Save_float( false );
	varfloat = &vareditFieldDef_t->defVal;
	streamfloat = &streameditFieldDef_t->defVal;
	outfloat = &outeditFieldDef_t->defVal;
	Save_float( false );
	varfloat = &vareditFieldDef_t->range;
	streamfloat = &streameditFieldDef_t->range;
	outfloat = &outeditFieldDef_t->range;
	Save_float( false );
	varint = &vareditFieldDef_t->maxChars;
	streamint = &streameditFieldDef_t->maxChars;
	outint = &outeditFieldDef_t->maxChars;
	Save_int( false );
	varqboolean = &vareditFieldDef_t->maxCharsGotoNext;
	streamqboolean = &streameditFieldDef_t->maxCharsGotoNext;
	outqboolean = &outeditFieldDef_t->maxCharsGotoNext;
	Save_qboolean( false );
	varint = &vareditFieldDef_t->maxPaintChars;
	streamint = &streameditFieldDef_t->maxPaintChars;
	outint = &outeditFieldDef_t->maxPaintChars;
	Save_int( false );
	varint = &vareditFieldDef_t->paintOffset;
	streamint = &streameditFieldDef_t->paintOffset;
	outint = &outeditFieldDef_t->paintOffset;
	Save_int( false );
}

void Save_editFieldDef_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, vareditFieldDef_ptr, sizeof( editFieldDef_s * ), (void **)&outeditFieldDef_ptr );
	if ( *vareditFieldDef_ptr )
	{
#line 3048
		assert( !DB_FindStreamData( *vareditFieldDef_ptr ) );
		*outeditFieldDef_ptr = AllocSave_editFieldDef_t();
		vareditFieldDef_t = *vareditFieldDef_ptr;
		streameditFieldDef_t = *outeditFieldDef_ptr;
		DB_AddStreamPointer( *vareditFieldDef_ptr, *outeditFieldDef_ptr );
		*outeditFieldDef_ptr = reinterpret_cast< editFieldDef_s * >( 0xFFFFFFFF );
		Save_editFieldDef_t( true );
	}
}

void Save_multiDef_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varmultiDef_t, sizeof( multiDef_s ), (void **)&outmultiDef_t );
	varXString = varmultiDef_t->dvarList;
	streamXString = streammultiDef_t->dvarList;
	outXString = outmultiDef_t->dvarList;
	Save_XStringArray( false, 32 );
	varXString = varmultiDef_t->dvarStr;
	streamXString = streammultiDef_t->dvarStr;
	outXString = outmultiDef_t->dvarStr;
	Save_XStringArray( false, 32 );
	varfloat = varmultiDef_t->dvarValue;
	streamfloat = streammultiDef_t->dvarValue;
	outfloat = outmultiDef_t->dvarValue;
	Save_floatArray( false, 32 );
	varint = &varmultiDef_t->count;
	streamint = &streammultiDef_t->count;
	outint = &outmultiDef_t->count;
	Save_int( false );
	varqboolean = &varmultiDef_t->strDef;
	streamqboolean = &streammultiDef_t->strDef;
	outqboolean = &outmultiDef_t->strDef;
	Save_qboolean( false );
}

void Save_multiDef_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varmultiDef_ptr, sizeof( multiDef_s * ), (void **)&outmultiDef_ptr );
	if ( *varmultiDef_ptr )
	{
#line 3214
		assert( !DB_FindStreamData( *varmultiDef_ptr ) );
		*outmultiDef_ptr = AllocSave_multiDef_t();
		varmultiDef_t = *varmultiDef_ptr;
		streammultiDef_t = *outmultiDef_ptr;
		DB_AddStreamPointer( *varmultiDef_ptr, *outmultiDef_ptr );
		*outmultiDef_ptr = reinterpret_cast< multiDef_s * >( 0xFFFFFFFF );
		Save_multiDef_t( true );
	}
}

void Save_windowDef_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varwindowDef_t, sizeof( windowDef_t ), (void **)&outwindowDef_t );
	varXString = &varwindowDef_t->name;
	streamXString = &streamwindowDef_t->name;
	outXString = &outwindowDef_t->name;
	Save_XString( false );
	varUiRectangle = &varwindowDef_t->rect;
	streamUiRectangle = &streamwindowDef_t->rect;
	outUiRectangle = &outwindowDef_t->rect;
	Save_UiRectangle( false );
	varUiRectangle = &varwindowDef_t->rectClient;
	streamUiRectangle = &streamwindowDef_t->rectClient;
	outUiRectangle = &outwindowDef_t->rectClient;
	Save_UiRectangle( false );
	varXString = &varwindowDef_t->group;
	streamXString = &streamwindowDef_t->group;
	outXString = &outwindowDef_t->group;
	Save_XString( false );
	varint = &varwindowDef_t->style;
	streamint = &streamwindowDef_t->style;
	outint = &outwindowDef_t->style;
	Save_int( false );
	varint = &varwindowDef_t->border;
	streamint = &streamwindowDef_t->border;
	outint = &outwindowDef_t->border;
	Save_int( false );
	varint = &varwindowDef_t->ownerDraw;
	streamint = &streamwindowDef_t->ownerDraw;
	outint = &outwindowDef_t->ownerDraw;
	Save_int( false );
	varint = &varwindowDef_t->ownerDrawFlags;
	streamint = &streamwindowDef_t->ownerDrawFlags;
	outint = &outwindowDef_t->ownerDrawFlags;
	Save_int( false );
	varfloat = &varwindowDef_t->borderSize;
	streamfloat = &streamwindowDef_t->borderSize;
	outfloat = &outwindowDef_t->borderSize;
	Save_float( false );
	varint = &varwindowDef_t->staticFlags;
	streamint = &streamwindowDef_t->staticFlags;
	outint = &outwindowDef_t->staticFlags;
	Save_int( false );
	varint = varwindowDef_t->dynamicFlags;
	streamint = streamwindowDef_t->dynamicFlags;
	outint = outwindowDef_t->dynamicFlags;
	Save_intArray( false, 1 );
	varint = &varwindowDef_t->nextTime;
	streamint = &streamwindowDef_t->nextTime;
	outint = &outwindowDef_t->nextTime;
	Save_int( false );
	varvec4_t = &varwindowDef_t->foreColor;
	streamvec4_t = &streamwindowDef_t->foreColor;
	outvec4_t = &outwindowDef_t->foreColor;
	Save_vec4_t( false );
	varvec4_t = &varwindowDef_t->backColor;
	streamvec4_t = &streamwindowDef_t->backColor;
	outvec4_t = &outwindowDef_t->backColor;
	Save_vec4_t( false );
	varvec4_t = &varwindowDef_t->borderColor;
	streamvec4_t = &streamwindowDef_t->borderColor;
	outvec4_t = &outwindowDef_t->borderColor;
	Save_vec4_t( false );
	varvec4_t = &varwindowDef_t->outlineColor;
	streamvec4_t = &streamwindowDef_t->outlineColor;
	outvec4_t = &outwindowDef_t->outlineColor;
	Save_vec4_t( false );
	varMaterialHandle = &varwindowDef_t->background;
	streamMaterialHandle = &streamwindowDef_t->background;
	outMaterialHandle = &outwindowDef_t->background;
	Save_MaterialHandle( false );
}

void Save_ItemKeyHandler( bool atStreamStart )
{
	Save_Stream( atStreamStart, varItemKeyHandler, sizeof( ItemKeyHandler ), (void **)&outItemKeyHandler );
	varint = &varItemKeyHandler->key;
	streamint = &streamItemKeyHandler->key;
	outint = &outItemKeyHandler->key;
	Save_int( false );
	varXString = &varItemKeyHandler->action;
	streamXString = &streamItemKeyHandler->action;
	outXString = &outItemKeyHandler->action;
	Save_XString( false );
	if ( varItemKeyHandler->next )
	{
#line 3714
		assert( !DB_FindStreamData( varItemKeyHandler->next ) );
		outItemKeyHandler->next = AllocSave_ItemKeyHandlerNext();
		varItemKeyHandlerNext = varItemKeyHandler->next;
		streamItemKeyHandlerNext = outItemKeyHandler->next;
		DB_AddStreamPointer( varItemKeyHandler->next, outItemKeyHandler->next );
		outItemKeyHandler->next = reinterpret_cast< ItemKeyHandlerNext * >( 0xFFFFFFFF );
		Save_ItemKeyHandlerNext( true );
	}
}

void Save_ItemKeyHandlerNext( bool atStreamStart )
{
	Save_Stream( atStreamStart, varItemKeyHandlerNext, sizeof( ItemKeyHandlerNext ), (void **)&outItemKeyHandlerNext );
	varItemKeyHandler = varItemKeyHandlerNext;
	streamItemKeyHandler = streamItemKeyHandlerNext;
	outItemKeyHandler = outItemKeyHandlerNext;
	Save_ItemKeyHandler( false );
}

static listBoxDef_s *AllocSave_listBoxDef_t()
{
	return reinterpret_cast< listBoxDef_s * >( DB_AllocStreamPos( 3 ) );
}

static editFieldDef_s *AllocSave_editFieldDef_t()
{
	return reinterpret_cast< editFieldDef_s * >( DB_AllocStreamPos( 3 ) );
}

static multiDef_s *AllocSave_multiDef_t()
{
	return reinterpret_cast< multiDef_s * >( DB_AllocStreamPos( 3 ) );
}

static ItemKeyHandlerNext *AllocSave_ItemKeyHandlerNext()
{
	return reinterpret_cast< ItemKeyHandlerNext * >( DB_AllocStreamPos( 3 ) );
}

void Save_itemDefData_t( bool atStreamStart )
{
	if ( varitemDef_t->type == 6 )
	{
		varlistBoxDef_ptr = &varitemDefData_t->listBox;
		streamlistBoxDef_ptr = &streamitemDefData_t->listBox;
		outlistBoxDef_ptr = &outitemDefData_t->listBox;
		Save_listBoxDef_ptr( atStreamStart );
	}
	else if ( varitemDef_t->type == 4 || varitemDef_t->type == 9 || varitemDef_t->type == 16 || varitemDef_t->type == 18 || varitemDef_t->type == 11 || varitemDef_t->type == 14 || varitemDef_t->type == 10 || varitemDef_t->type == 0 || varitemDef_t->type == 17 )
	{
		vareditFieldDef_ptr = &varitemDefData_t->editField;
		streameditFieldDef_ptr = &streamitemDefData_t->editField;
		outeditFieldDef_ptr = &outitemDefData_t->editField;
		Save_editFieldDef_ptr( atStreamStart );
	}
	else if ( varitemDef_t->type == 12 )
	{
		varmultiDef_ptr = &varitemDefData_t->multi;
		streammultiDef_ptr = &streamitemDefData_t->multi;
		outmultiDef_ptr = &outitemDefData_t->multi;
		Save_multiDef_ptr( atStreamStart );
	}
	else if ( varitemDef_t->type == 13 )
	{
		varXString = &varitemDefData_t->enumDvarName;
		streamXString = &streamitemDefData_t->enumDvarName;
		outXString = &outitemDefData_t->enumDvarName;
		Save_XString( atStreamStart );
	}
}

static void Save_Window( bool atStreamStart )
{
	Save_Stream( atStreamStart, varWindow, sizeof( Window ), (void **)&outWindow );
	varwindowDef_t = varWindow;
	streamwindowDef_t = streamWindow;
	outwindowDef_t = outWindow;
	Save_windowDef_t( false );
}

void Save_itemDef_t( bool atStreamStart )
{
	Save_Stream( atStreamStart, varitemDef_t, sizeof( itemDef_t ), (void **)&outitemDef_t );
	varWindow = &varitemDef_t->window;
	streamWindow = &streamitemDef_t->window;
	outWindow = &outitemDef_t->window;
	Save_Window( false );
	varUiRectangle = varitemDef_t->textRect;
	streamUiRectangle = streamitemDef_t->textRect;
	outUiRectangle = outitemDef_t->textRect;
	Save_UiRectangleArray( false, 1 );
	varint = &varitemDef_t->type;
	streamint = &streamitemDef_t->type;
	outint = &outitemDef_t->type;
	Save_int( false );
	varint = &varitemDef_t->dataType;
	streamint = &streamitemDef_t->dataType;
	outint = &outitemDef_t->dataType;
	Save_int( false );
	varint = &varitemDef_t->alignment;
	streamint = &streamitemDef_t->alignment;
	outint = &outitemDef_t->alignment;
	Save_int( false );
	varint = &varitemDef_t->fontEnum;
	streamint = &streamitemDef_t->fontEnum;
	outint = &outitemDef_t->fontEnum;
	Save_int( false );
	varint = &varitemDef_t->textAlignMode;
	streamint = &streamitemDef_t->textAlignMode;
	outint = &outitemDef_t->textAlignMode;
	Save_int( false );
	varfloat = &varitemDef_t->textalignx;
	streamfloat = &streamitemDef_t->textalignx;
	outfloat = &outitemDef_t->textalignx;
	Save_float( false );
	varfloat = &varitemDef_t->textaligny;
	streamfloat = &streamitemDef_t->textaligny;
	outfloat = &outitemDef_t->textaligny;
	Save_float( false );
	varfloat = &varitemDef_t->textscale;
	streamfloat = &streamitemDef_t->textscale;
	outfloat = &outitemDef_t->textscale;
	Save_float( false );
	varint = &varitemDef_t->textStyle;
	streamint = &streamitemDef_t->textStyle;
	outint = &outitemDef_t->textStyle;
	Save_int( false );
	varint = &varitemDef_t->gameMsgWindowIndex;
	streamint = &streamitemDef_t->gameMsgWindowIndex;
	outint = &outitemDef_t->gameMsgWindowIndex;
	Save_int( false );
	varint = &varitemDef_t->gameMsgWindowMode;
	streamint = &streamitemDef_t->gameMsgWindowMode;
	outint = &outitemDef_t->gameMsgWindowMode;
	Save_int( false );
	varXString = &varitemDef_t->text;
	streamXString = &streamitemDef_t->text;
	outXString = &outitemDef_t->text;
	Save_XString( false );
	varint = &varitemDef_t->itemFlags;
	streamint = &streamitemDef_t->itemFlags;
	outint = &outitemDef_t->itemFlags;
	Save_int( false );
	varXString = &varitemDef_t->mouseEnterText;
	streamXString = &streamitemDef_t->mouseEnterText;
	outXString = &outitemDef_t->mouseEnterText;
	Save_XString( false );
	varXString = &varitemDef_t->mouseExitText;
	streamXString = &streamitemDef_t->mouseExitText;
	outXString = &outitemDef_t->mouseExitText;
	Save_XString( false );
	varXString = &varitemDef_t->mouseEnter;
	streamXString = &streamitemDef_t->mouseEnter;
	outXString = &outitemDef_t->mouseEnter;
	Save_XString( false );
	varXString = &varitemDef_t->mouseExit;
	streamXString = &streamitemDef_t->mouseExit;
	outXString = &outitemDef_t->mouseExit;
	Save_XString( false );
	varXString = &varitemDef_t->action;
	streamXString = &streamitemDef_t->action;
	outXString = &outitemDef_t->action;
	Save_XString( false );
	varXString = &varitemDef_t->onAccept;
	streamXString = &streamitemDef_t->onAccept;
	outXString = &outitemDef_t->onAccept;
	Save_XString( false );
	varXString = &varitemDef_t->onFocus;
	streamXString = &streamitemDef_t->onFocus;
	outXString = &outitemDef_t->onFocus;
	Save_XString( false );
	varXString = &varitemDef_t->leaveFocus;
	streamXString = &streamitemDef_t->leaveFocus;
	outXString = &outitemDef_t->leaveFocus;
	Save_XString( false );
	varXString = &varitemDef_t->dvar;
	streamXString = &streamitemDef_t->dvar;
	outXString = &outitemDef_t->dvar;
	Save_XString( false );
	varXString = &varitemDef_t->dvarTest;
	streamXString = &streamitemDef_t->dvarTest;
	outXString = &outitemDef_t->dvarTest;
	Save_XString( false );
	if ( varitemDef_t->onKey )
	{
#line 4141
		assert( !DB_FindStreamData( varitemDef_t->onKey ) );
		outitemDef_t->onKey = AllocSave_ItemKeyHandler();
		varItemKeyHandler = varitemDef_t->onKey;
		streamItemKeyHandler = outitemDef_t->onKey;
		DB_AddStreamPointer( varitemDef_t->onKey, outitemDef_t->onKey );
		outitemDef_t->onKey = reinterpret_cast< ItemKeyHandler * >( 0xFFFFFFFF );
		Save_ItemKeyHandler( true );
	}
	varXString = &varitemDef_t->enableDvar;
	streamXString = &streamitemDef_t->enableDvar;
	outXString = &outitemDef_t->enableDvar;
	Save_XString( false );
	varint = &varitemDef_t->dvarFlags;
	streamint = &streamitemDef_t->dvarFlags;
	outint = &outitemDef_t->dvarFlags;
	Save_int( false );
	varsnd_alias_list_ptr = &varitemDef_t->focusSound;
	streamsnd_alias_list_ptr = &streamitemDef_t->focusSound;
	outsnd_alias_list_ptr = &outitemDef_t->focusSound;
	Save_snd_alias_list_ptr( false );
	varfloat = &varitemDef_t->special;
	streamfloat = &streamitemDef_t->special;
	outfloat = &outitemDef_t->special;
	Save_float( false );
	varint = varitemDef_t->cursorPos;
	streamint = streamitemDef_t->cursorPos;
	outint = outitemDef_t->cursorPos;
	Save_intArray( false, 1 );
	varitemDefData_t = &varitemDef_t->typeData;
	streamitemDefData_t = &streamitemDef_t->typeData;
	outitemDefData_t = &outitemDef_t->typeData;
	Save_itemDefData_t( false );
	varint = &varitemDef_t->imageTrack;
	streamint = &streamitemDef_t->imageTrack;
	outint = &outitemDef_t->imageTrack;
	Save_int( false );
	varstatement = &varitemDef_t->visibleExp;
	streamstatement = &streamitemDef_t->visibleExp;
	outstatement = &outitemDef_t->visibleExp;
	Save_statement( false );
	varstatement = &varitemDef_t->textExp;
	streamstatement = &streamitemDef_t->textExp;
	outstatement = &outitemDef_t->textExp;
	Save_statement( false );
	varstatement = &varitemDef_t->materialExp;
	streamstatement = &streamitemDef_t->materialExp;
	outstatement = &outitemDef_t->materialExp;
	Save_statement( false );
	varstatement = &varitemDef_t->rectXExp;
	streamstatement = &streamitemDef_t->rectXExp;
	outstatement = &outitemDef_t->rectXExp;
	Save_statement( false );
	varstatement = &varitemDef_t->rectYExp;
	streamstatement = &streamitemDef_t->rectYExp;
	outstatement = &outitemDef_t->rectYExp;
	Save_statement( false );
	varstatement = &varitemDef_t->rectWExp;
	streamstatement = &streamitemDef_t->rectWExp;
	outstatement = &outitemDef_t->rectWExp;
	Save_statement( false );
	varstatement = &varitemDef_t->rectHExp;
	streamstatement = &streamitemDef_t->rectHExp;
	outstatement = &outitemDef_t->rectHExp;
	Save_statement( false );
	varstatement = &varitemDef_t->forecolorAExp;
	streamstatement = &streamitemDef_t->forecolorAExp;
	outstatement = &outitemDef_t->forecolorAExp;
	Save_statement( false );
}

static itemDef_t *AllocSave_itemDef_t()
{
	return reinterpret_cast< itemDef_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_itemDef_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varitemDef_ptr, sizeof( itemDef_t * ), (void **)&outitemDef_ptr );
	if ( *varitemDef_ptr )
	{
#line 4317
		assert( !DB_FindStreamData( *varitemDef_ptr ) );
		*outitemDef_ptr = AllocSave_itemDef_t();
		varitemDef_t = *varitemDef_ptr;
		streamitemDef_t = *outitemDef_ptr;
		DB_AddStreamPointer( *varitemDef_ptr, *outitemDef_ptr );
		*outitemDef_ptr = reinterpret_cast< itemDef_t * >( 0xFFFFFFFF );
		Save_itemDef_t( true );
	}
}

void Save_itemDef_ptrArray( bool atStreamStart, int count )
{
	itemDef_t * *var;
	itemDef_t * *stream;
	itemDef_t * *out;
	int i;

	Save_Stream( atStreamStart, varitemDef_ptr, count * sizeof( itemDef_t * ), (void **)&outitemDef_ptr );
	var = varitemDef_ptr;
	stream = streamitemDef_ptr;
	out = outitemDef_ptr;
	for ( i = 0; i < count; ++i )
	{
		varitemDef_ptr = var;
		streamitemDef_ptr = stream;
		outitemDef_ptr = out;
		Save_itemDef_ptr( false );
		++var;
		++stream;
		++out;
	}
}

static itemDef_t * *AllocSave_itemDef_ptr()
{
	return reinterpret_cast< itemDef_t * * >( DB_AllocStreamPos( 3 ) );
}

void Save_menuDef_t( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_MENU, varmenuDef_t );
	Save_Stream( atStreamStart, varmenuDef_t, sizeof( menuDef_t ), (void **)&outmenuDef_t );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varWindow = &varmenuDef_t->window;
	streamWindow = &streammenuDef_t->window;
	outWindow = &outmenuDef_t->window;
	Save_Window( false );
	varXString = &varmenuDef_t->font;
	streamXString = &streammenuDef_t->font;
	outXString = &outmenuDef_t->font;
	Save_XString( false );
	varqboolean = &varmenuDef_t->fullScreen;
	streamqboolean = &streammenuDef_t->fullScreen;
	outqboolean = &outmenuDef_t->fullScreen;
	Save_qboolean( false );
	varint = &varmenuDef_t->itemCount;
	streamint = &streammenuDef_t->itemCount;
	outint = &outmenuDef_t->itemCount;
	Save_int( false );
	varint = &varmenuDef_t->fontIndex;
	streamint = &streammenuDef_t->fontIndex;
	outint = &outmenuDef_t->fontIndex;
	Save_int( false );
	varint = varmenuDef_t->cursorItem;
	streamint = streammenuDef_t->cursorItem;
	outint = outmenuDef_t->cursorItem;
	Save_intArray( false, 1 );
	varint = &varmenuDef_t->fadeCycle;
	streamint = &streammenuDef_t->fadeCycle;
	outint = &outmenuDef_t->fadeCycle;
	Save_int( false );
	varfloat = &varmenuDef_t->fadeClamp;
	streamfloat = &streammenuDef_t->fadeClamp;
	outfloat = &outmenuDef_t->fadeClamp;
	Save_float( false );
	varfloat = &varmenuDef_t->fadeAmount;
	streamfloat = &streammenuDef_t->fadeAmount;
	outfloat = &outmenuDef_t->fadeAmount;
	Save_float( false );
	varfloat = &varmenuDef_t->fadeInAmount;
	streamfloat = &streammenuDef_t->fadeInAmount;
	outfloat = &outmenuDef_t->fadeInAmount;
	Save_float( false );
	varfloat = &varmenuDef_t->blurRadius;
	streamfloat = &streammenuDef_t->blurRadius;
	outfloat = &outmenuDef_t->blurRadius;
	Save_float( false );
	varXString = &varmenuDef_t->onOpen;
	streamXString = &streammenuDef_t->onOpen;
	outXString = &outmenuDef_t->onOpen;
	Save_XString( false );
	varXString = &varmenuDef_t->onClose;
	streamXString = &streammenuDef_t->onClose;
	outXString = &outmenuDef_t->onClose;
	Save_XString( false );
	varXString = &varmenuDef_t->onESC;
	streamXString = &streammenuDef_t->onESC;
	outXString = &outmenuDef_t->onESC;
	Save_XString( false );
	if ( varmenuDef_t->onKey )
	{
#line 4490
		assert( !DB_FindStreamData( varmenuDef_t->onKey ) );
		outmenuDef_t->onKey = AllocSave_ItemKeyHandler();
		varItemKeyHandler = varmenuDef_t->onKey;
		streamItemKeyHandler = outmenuDef_t->onKey;
		DB_AddStreamPointer( varmenuDef_t->onKey, outmenuDef_t->onKey );
		outmenuDef_t->onKey = reinterpret_cast< ItemKeyHandler * >( 0xFFFFFFFF );
		Save_ItemKeyHandler( true );
	}
	varstatement = &varmenuDef_t->visibleExp;
	streamstatement = &streammenuDef_t->visibleExp;
	outstatement = &outmenuDef_t->visibleExp;
	Save_statement( false );
	varXString = &varmenuDef_t->allowedBinding;
	streamXString = &streammenuDef_t->allowedBinding;
	outXString = &outmenuDef_t->allowedBinding;
	Save_XString( false );
	varXString = &varmenuDef_t->soundName;
	streamXString = &streammenuDef_t->soundName;
	outXString = &outmenuDef_t->soundName;
	Save_XString( false );
	varint = &varmenuDef_t->imageTrack;
	streamint = &streammenuDef_t->imageTrack;
	outint = &outmenuDef_t->imageTrack;
	Save_int( false );
	varvec4_t = &varmenuDef_t->focusColor;
	streamvec4_t = &streammenuDef_t->focusColor;
	outvec4_t = &outmenuDef_t->focusColor;
	Save_vec4_t( false );
	varvec4_t = &varmenuDef_t->disableColor;
	streamvec4_t = &streammenuDef_t->disableColor;
	outvec4_t = &outmenuDef_t->disableColor;
	Save_vec4_t( false );
	varstatement = &varmenuDef_t->rectXExp;
	streamstatement = &streammenuDef_t->rectXExp;
	outstatement = &outmenuDef_t->rectXExp;
	Save_statement( false );
	varstatement = &varmenuDef_t->rectYExp;
	streamstatement = &streammenuDef_t->rectYExp;
	outstatement = &outmenuDef_t->rectYExp;
	Save_statement( false );
	if ( varmenuDef_t->items )
	{
#line 4557
		assert( !DB_FindStreamData( varmenuDef_t->items ) );
		outmenuDef_t->items = AllocSave_itemDef_ptr();
		varitemDef_ptr = varmenuDef_t->items;
		streamitemDef_ptr = outmenuDef_t->items;
		DB_AddStreamPointer( varmenuDef_t->items, outmenuDef_t->items );
		outmenuDef_t->items = reinterpret_cast< itemDef_t * * >( 0xFFFFFFFF );
		Save_itemDef_ptrArray( true, varmenuDef_t->itemCount );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static menuDef_t *AllocSave_menuDef_t()
{
	return reinterpret_cast< menuDef_t * >( DB_AllocStreamPos( 3 ) );
}

void Save_menuDef_ptr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varmenuDef_ptr, sizeof( menuDef_t * ), (void **)&outmenuDef_ptr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varmenuDef_ptr )
	{
		*outmenuDef_ptr = reinterpret_cast< menuDef_t * >( DB_FindStreamData( *varmenuDef_ptr ) );
#line 4634
		assert( *outmenuDef_ptr != reinterpret_cast< menuDef_t * >( 0xFFFFFFFF ) );
		if ( !*outmenuDef_ptr )
		{
			*outmenuDef_ptr = AllocSave_menuDef_t();
			varmenuDef_t = *varmenuDef_ptr;
			streammenuDef_t = *outmenuDef_ptr;
			DB_AddStreamData( *varmenuDef_ptr, DB_ConvertPointerToAlias( streammenuDef_ptr, reinterpret_cast< unsigned int * >( outmenuDef_ptr ) ) );
			Save_menuDef_t( true );
		}
	}
	DB_PopStreamPos();
}

void Save_menuDef_ptrArray( bool atStreamStart, int count )
{
	menuDef_t * *var;
	menuDef_t * *stream;
	menuDef_t * *out;
	int i;

	Save_Stream( atStreamStart, varmenuDef_ptr, count * sizeof( menuDef_t * ), (void **)&outmenuDef_ptr );
	var = varmenuDef_ptr;
	stream = streammenuDef_ptr;
	out = outmenuDef_ptr;
	for ( i = 0; i < count; ++i )
	{
		varmenuDef_ptr = var;
		streammenuDef_ptr = stream;
		outmenuDef_ptr = out;
		Save_menuDef_ptr( false );
		++var;
		++stream;
		++out;
	}
}

static menuDef_t * *AllocSave_menuDef_ptr()
{
	return reinterpret_cast< menuDef_t * * >( DB_AllocStreamPos( 3 ) );
}

void Save_MenuList( bool atStreamStart )
{
	DB_PushAssetSize( ASSET_TYPE_MENULIST, varMenuList );
	Save_Stream( atStreamStart, varMenuList, sizeof( MenuList ), (void **)&outMenuList );
	DB_PushStreamPos( XFILE_BLOCK_VIRTUAL );
	varXString = &varMenuList->name;
	streamXString = &streamMenuList->name;
	outXString = &outMenuList->name;
	Save_XString( false );
	varint = &varMenuList->menuCount;
	streamint = &streamMenuList->menuCount;
	outint = &outMenuList->menuCount;
	Save_int( false );
	if ( varMenuList->menus )
	{
#line 4726
		assert( !DB_FindStreamData( varMenuList->menus ) );
		outMenuList->menus = AllocSave_menuDef_ptr();
		varmenuDef_ptr = varMenuList->menus;
		streammenuDef_ptr = outMenuList->menus;
		DB_AddStreamPointer( varMenuList->menus, outMenuList->menus );
		outMenuList->menus = reinterpret_cast< menuDef_t * * >( 0xFFFFFFFF );
		Save_menuDef_ptrArray( true, varMenuList->menuCount );
	}
	DB_PopStreamPos();
	DB_PopAssetSize();
}

static MenuList *AllocSave_MenuList()
{
	return reinterpret_cast< MenuList * >( DB_AllocStreamPos( 3 ) );
}

void Save_MenuListPtr( bool atStreamStart )
{
	Save_Stream( atStreamStart, varMenuListPtr, sizeof( MenuList * ), (void **)&outMenuListPtr );
	DB_PushStreamPos( XFILE_BLOCK_TEMP );
	if ( *varMenuListPtr )
	{
		*outMenuListPtr = reinterpret_cast< MenuList * >( DB_FindStreamData( *varMenuListPtr ) );
#line 4803
		assert( *outMenuListPtr != reinterpret_cast< MenuList * >( 0xFFFFFFFF ) );
		if ( !*outMenuListPtr )
		{
			*outMenuListPtr = AllocSave_MenuList();
			varMenuList = *varMenuListPtr;
			streamMenuList = *outMenuListPtr;
			DB_AddStreamData( *varMenuListPtr, DB_ConvertPointerToAlias( streamMenuListPtr, reinterpret_cast< unsigned int * >( outMenuListPtr ) ) );
			Save_MenuList( true );
		}
	}
	DB_PopStreamPos();
}

static columnInfo_s *AllocSave_columnInfo_t()
{
	return reinterpret_cast< columnInfo_s * >( DB_AllocStreamPos( 3 ) );
}

static rectDef_s *AllocSave_rectDef_t()
{
	return reinterpret_cast< rectDef_s * >( DB_AllocStreamPos( 3 ) );
}

static listBoxDef_s * *AllocSave_listBoxDef_ptr()
{
	return reinterpret_cast< listBoxDef_s * * >( DB_AllocStreamPos( 3 ) );
}

static editFieldDef_s * *AllocSave_editFieldDef_ptr()
{
	return reinterpret_cast< editFieldDef_s * * >( DB_AllocStreamPos( 3 ) );
}

static multiDef_s * *AllocSave_multiDef_ptr()
{
	return reinterpret_cast< multiDef_s * * >( DB_AllocStreamPos( 3 ) );
}

static windowDef_t *AllocSave_windowDef_t()
{
	return reinterpret_cast< windowDef_t * >( DB_AllocStreamPos( 3 ) );
}

static MenuList * *AllocSave_MenuListPtr()
{
	return reinterpret_cast< MenuList * * >( DB_AllocStreamPos( 3 ) );
}

static void Mark_editFieldDef_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, vareditFieldDef_t, sizeof( editFieldDef_s ) );
}

void Mark_listBoxDef_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varlistBoxDef_t, sizeof( listBoxDef_s ) );
	varXString = &varlistBoxDef_t->doubleClick;
	Mark_XString( false );
	varMaterialHandle = &varlistBoxDef_t->selectIcon;
	Mark_MaterialHandle( false );
}

static void Mark_listBoxDef_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varlistBoxDef_ptr, sizeof( listBoxDef_s * ) );
	if ( *varlistBoxDef_ptr )
	{
		varlistBoxDef_t = *varlistBoxDef_ptr;
		DB_AddStreamData( *varlistBoxDef_ptr, 0xFFFFFFFF );
		Mark_listBoxDef_t( true );
	}
}

void Mark_windowDef_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varwindowDef_t, sizeof( windowDef_t ) );
	varXString = &varwindowDef_t->name;
	Mark_XString( false );
	varXString = &varwindowDef_t->group;
	Mark_XString( false );
	varMaterialHandle = &varwindowDef_t->background;
	Mark_MaterialHandle( false );
}

void Mark_ItemKeyHandler( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varItemKeyHandler, sizeof( ItemKeyHandler ) );
	varXString = &varItemKeyHandler->action;
	Mark_XString( false );
	if ( varItemKeyHandler->next )
	{
		varItemKeyHandlerNext = varItemKeyHandler->next;
		DB_AddStreamData( varItemKeyHandler->next, 0xFFFFFFFF );
		Mark_ItemKeyHandlerNext( true );
	}
}

void Mark_itemDefData_t( bool atStreamStart )
{
	if ( varitemDef_t->type == 6 )
	{
		varlistBoxDef_ptr = &varitemDefData_t->listBox;
		Mark_listBoxDef_ptr( atStreamStart );
	}
	else if ( varitemDef_t->type == 4 || varitemDef_t->type == 9 || varitemDef_t->type == 16 || varitemDef_t->type == 18 || varitemDef_t->type == 11 || varitemDef_t->type == 14 || varitemDef_t->type == 10 || varitemDef_t->type == 0 || varitemDef_t->type == 17 )
	{
		vareditFieldDef_ptr = &varitemDefData_t->editField;
		Mark_editFieldDef_ptr( atStreamStart );
	}
	else if ( varitemDef_t->type == 12 )
	{
		varmultiDef_ptr = &varitemDefData_t->multi;
		Mark_multiDef_ptr( atStreamStart );
	}
	else if ( varitemDef_t->type == 13 )
	{
		varXString = &varitemDefData_t->enumDvarName;
		Mark_XString( atStreamStart );
	}
}

void Mark_editFieldDef_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, vareditFieldDef_ptr, sizeof( editFieldDef_s * ) );
	if ( *vareditFieldDef_ptr )
	{
		vareditFieldDef_t = *vareditFieldDef_ptr;
		DB_AddStreamData( *vareditFieldDef_ptr, 0xFFFFFFFF );
		Mark_editFieldDef_t( true );
	}
}

static void Mark_ItemKeyHandlerNext( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varItemKeyHandlerNext, sizeof( ItemKeyHandlerNext ) );
	varItemKeyHandler = varItemKeyHandlerNext;
	Mark_ItemKeyHandler( false );
}

void Mark_multiDef_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varmultiDef_t, sizeof( multiDef_s ) );
	varXString = varmultiDef_t->dvarList;
	Mark_XStringArray( false, 32 );
	varXString = varmultiDef_t->dvarStr;
	Mark_XStringArray( false, 32 );
}

void Mark_multiDef_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varmultiDef_ptr, sizeof( multiDef_s * ) );
	if ( *varmultiDef_ptr )
	{
		varmultiDef_t = *varmultiDef_ptr;
		DB_AddStreamData( *varmultiDef_ptr, 0xFFFFFFFF );
		Mark_multiDef_t( true );
	}
}

static void Mark_Window( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varWindow, sizeof( Window ) );
	varwindowDef_t = varWindow;
	Mark_windowDef_t( false );
}

void Mark_itemDef_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varitemDef_t, sizeof( itemDef_t ) );
	varWindow = &varitemDef_t->window;
	Mark_Window( false );
	varXString = &varitemDef_t->text;
	Mark_XString( false );
	varXString = &varitemDef_t->mouseEnterText;
	Mark_XString( false );
	varXString = &varitemDef_t->mouseExitText;
	Mark_XString( false );
	varXString = &varitemDef_t->mouseEnter;
	Mark_XString( false );
	varXString = &varitemDef_t->mouseExit;
	Mark_XString( false );
	varXString = &varitemDef_t->action;
	Mark_XString( false );
	varXString = &varitemDef_t->onAccept;
	Mark_XString( false );
	varXString = &varitemDef_t->onFocus;
	Mark_XString( false );
	varXString = &varitemDef_t->leaveFocus;
	Mark_XString( false );
	varXString = &varitemDef_t->dvar;
	Mark_XString( false );
	varXString = &varitemDef_t->dvarTest;
	Mark_XString( false );
	if ( varitemDef_t->onKey )
	{
		varItemKeyHandler = varitemDef_t->onKey;
		DB_AddStreamData( varitemDef_t->onKey, 0xFFFFFFFF );
		Mark_ItemKeyHandler( true );
	}
	varXString = &varitemDef_t->enableDvar;
	Mark_XString( false );
	varsnd_alias_list_ptr = &varitemDef_t->focusSound;
	Mark_snd_alias_list_ptr( false );
	varitemDefData_t = &varitemDef_t->typeData;
	Mark_itemDefData_t( false );
	varstatement = &varitemDef_t->visibleExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->textExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->materialExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->rectXExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->rectYExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->rectWExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->rectHExp;
	Mark_statement( false );
	varstatement = &varitemDef_t->forecolorAExp;
	Mark_statement( false );
}

static void Mark_itemDef_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varitemDef_ptr, sizeof( itemDef_t * ) );
	if ( *varitemDef_ptr )
	{
		varitemDef_t = *varitemDef_ptr;
		DB_AddStreamData( *varitemDef_ptr, 0xFFFFFFFF );
		Mark_itemDef_t( true );
	}
}

void Mark_itemDef_ptrArray( bool atStreamStart, int count )
{
	itemDef_t **var;
	int i;

	Mark_Stream( atStreamStart, varitemDef_ptr, count * sizeof( itemDef_t * ) );
	var = varitemDef_ptr;
	for ( i = 0; i < count; ++i )
	{
		varitemDef_ptr = var;
		Mark_itemDef_ptr( false );
		++var;
	}
}

void Mark_menuDef_t( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varmenuDef_t, sizeof( menuDef_t ) );
	varWindow = &varmenuDef_t->window;
	Mark_Window( false );
	varXString = &varmenuDef_t->font;
	Mark_XString( false );
	varXString = &varmenuDef_t->onOpen;
	Mark_XString( false );
	varXString = &varmenuDef_t->onClose;
	Mark_XString( false );
	varXString = &varmenuDef_t->onESC;
	Mark_XString( false );
	if ( varmenuDef_t->onKey )
	{
		varItemKeyHandler = varmenuDef_t->onKey;
		DB_AddStreamData( varmenuDef_t->onKey, 0xFFFFFFFF );
		Mark_ItemKeyHandler( true );
	}
	varstatement = &varmenuDef_t->visibleExp;
	Mark_statement( false );
	varXString = &varmenuDef_t->allowedBinding;
	Mark_XString( false );
	varXString = &varmenuDef_t->soundName;
	Mark_XString( false );
	varstatement = &varmenuDef_t->rectXExp;
	Mark_statement( false );
	varstatement = &varmenuDef_t->rectYExp;
	Mark_statement( false );
	if ( varmenuDef_t->items )
	{
		varitemDef_ptr = varmenuDef_t->items;
		DB_AddStreamData( varmenuDef_t->items, 0xFFFFFFFF );
		Mark_itemDef_ptrArray( true, varmenuDef_t->itemCount );
	}
}

void Mark_menuDef_ptr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varmenuDef_ptr, sizeof( menuDef_t * ) );
	if ( *varmenuDef_ptr )
	{
		if ( !DB_FindStreamData( *varmenuDef_ptr ) )
		{
			varmenuDef_t = *varmenuDef_ptr;
			DB_AddStreamData( *varmenuDef_ptr, 0xFFFFFFFF );
			Mark_menuDef_t( true );
		}
	}
}

void Mark_menuDef_ptrArray( bool atStreamStart, int count )
{
	menuDef_t **var;
	int i;

	Mark_Stream( atStreamStart, varmenuDef_ptr, count * sizeof( menuDef_t * ) );
	var = varmenuDef_ptr;
	for ( i = 0; i < count; ++i )
	{
		varmenuDef_ptr = var;
		Mark_menuDef_ptr( false );
		++var;
	}
}

void Mark_MenuList( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMenuList, sizeof( MenuList ) );
	varXString = &varMenuList->name;
	Mark_XString( false );
	if ( varMenuList->menus )
	{
		varmenuDef_ptr = varMenuList->menus;
		DB_AddStreamData( varMenuList->menus, 0xFFFFFFFF );
		Mark_menuDef_ptrArray( true, varMenuList->menuCount );
	}
}

void Mark_MenuListPtr( bool atStreamStart )
{
	Mark_Stream( atStreamStart, varMenuListPtr, sizeof( MenuList * ) );
	if ( *varMenuListPtr )
	{
		if ( !DB_FindStreamData( *varMenuListPtr ) )
		{
			varMenuList = *varMenuListPtr;
			DB_AddStreamData( *varMenuListPtr, 0xFFFFFFFF );
			Mark_MenuList( true );
		}
	}
}
