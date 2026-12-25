/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "ui_utils.h"

bool Sys_IsMainThread( void );

#define STR_HASH_SIZE 2048

static stringDef_s *g_strHandle[STR_HASH_SIZE];

/*
=================
linker_pc (Call of Duty 4) - source reconstruction
=================
*/
void Window_SetDynamicFlags( int localClientNum, windowDef_t *w, const int flags )
{
#line 43
	bcassert( localClientNum, MAX_POSSIBLE_LOCAL_CLIENTS );
	assertWithInt( flags == 0 || flags & 0x000FFFFF, flags );
	assert( !(flags & WINDOWSTATIC_CHECKMASK) );
	w->dynamicFlags[0] = flags;
}

/*
=================
Window_SetStaticFlags
=================
*/
void Window_SetStaticFlags( windowDef_t *w, const int flags )
{
#line 82
	assertWithInt( flags == 0 || flags & 0xFFF00000, flags );
	assert( !(flags & WINDOWDYNAMIC_CHECKMASK) );
	w->staticFlags = flags;
}

/*
=================
Menu_SetCursorItem
=================
*/
void Menu_SetCursorItem( int localClientNum, menuDef_t *menu, int cursorItem )
{
#line 90
	bcassert( localClientNum, MAX_POSSIBLE_LOCAL_CLIENTS );
	assert( menu );
	menu->cursorItem[0] = cursorItem;
}

/*
=================
Item_SetTextRect
=================
*/
void Item_SetTextRect( int localClientNum, itemDef_s *item, const rectDef_s *textRect )
{
#line 234
	bcassert( localClientNum, MAX_POSSIBLE_LOCAL_CLIENTS );
	assert( item );
	assert( textRect );
	assertWithInt( textRect->horzAlign >= 0 && textRect->horzAlign <= 7, textRect->horzAlign );
	assertWithInt( textRect->vertAlign >= 0 && textRect->vertAlign <= 7, textRect->vertAlign );
	item->textRect[0] = *textRect;
}

/*
=================
Item_SetScreenCoords
=================
*/
static void Item_SetScreenCoords( int localClientNum, itemDef_s *item, float x, float y, int horzAlign, int vertAlign )
{
	rectDef_s newRect;

	if ( !item )
	{
#line 310
		assert( item );
		return;
	}

	if ( item->window.border != 0 )
	{
		x += item->window.borderSize;
		y += item->window.borderSize;
	}

	item->window.rect = item->window.rectClient;
	item->window.rect.x += x;
	item->window.rect.y += y;
	if ( !item->window.rect.horzAlign && !item->window.rect.vertAlign )
	{
		item->window.rect.horzAlign = horzAlign;
		item->window.rect.vertAlign = vertAlign;
	}

	newRect = *Item_GetTextRect( localClientNum, item );
	newRect.w = 0.0f;
	newRect.h = 0.0f;
	Item_SetTextRect( localClientNum, item, &newRect );
}

/*
=================
Menu_UpdatePosition
=================
*/
void Menu_UpdatePosition( int localClientNum, menuDef_t *menu )
{
	int i;
	float x;
	float y;

	if ( !menu )
		return;

	x = menu->window.rect.x;
	y = menu->window.rect.y;
	if ( menu->window.border != 0 )
	{
		x += menu->window.borderSize;
		y += menu->window.borderSize;
	}

	for ( i = 0; i < menu->itemCount; ++i )
		Item_SetScreenCoords( localClientNum, menu->items[i], x, y, menu->window.rect.horzAlign, menu->window.rect.vertAlign );
}

/*
=================
Item_IsEditFieldDef
=================
*/
int Item_IsEditFieldDef( itemDef_s *item )
{
	switch ( item->dataType )
	{
	case 0:
	case 4:
	case 9:
	case 10:
	case 11:
	case 14:
	case 16:
	case 17:
	case 18:
		return 1;
	default:
		return 0;
	}
}

/*
=================
Item_GetListBoxDef
=================
*/
listBoxDef_s *Item_GetListBoxDef( itemDef_s *item )
{
	if ( item->dataType == 6 )
		return item->typeData.listBox;

	Com_PrintError( 13, "Menu Error: Expecting type: ITEM_TYPE_LISTBOX\n" );
	return NULL;
}

/*
=================
Item_GetEditFieldDef
=================
*/
editFieldDef_s *Item_GetEditFieldDef( itemDef_s *item )
{
	if ( Item_IsEditFieldDef( item ) )
		return item->typeData.editField;

	Com_PrintError( 13, "Menu Error: Expecting type: ITEM_TYPE_EDITFIELD, ITEM_TYPE_NUMERICFIELD, ITEM_TYPE_DECIMALFIELD, ITEM_TYPE_VALIDFILEFIELD, ITEM_TYPE_UPREDITFIELD, ITEM_TYPE_YESNO, ITEM_TYPE_BIND, ITEM_TYPE_SLIDER, or ITEM_TYPE_TEXT\n" );
	return NULL;
}

/*
=================
Item_GetMultiDef
=================
*/
multiDef_s *Item_GetMultiDef( itemDef_s *item )
{
#line 408
	assert( item );
	assertWithInt( item->dataType == 12, item->dataType );
	return item->typeData.multi;
}

/*
=================
hashForString
=================
*/
static long hashForString( const char *str )
{
	int i;
	long hash;
	int letter;

	hash = 0;
	i = 0;
	while ( str[i] != '\0' )
	{
		letter = tolower( str[i] );
		hash += (long)(letter) * ( i + 119 );
		++i;
	}
	hash &= ( STR_HASH_SIZE - 1 );
	return hash;
}

/*
=================
UI_Alloc
=================
*/
void *UI_Alloc( int size, int alignment )
{
	return Hunk_AllocAlignInternal( size, alignment );
}

/*
=================
String_Init
=================
*/
void String_Init( void )
{
	memset( g_strHandle, 0, sizeof( g_strHandle ) );
}

/*
=================
String_Alloc
=================
*/
const char *String_Alloc( const char *p )
{
	static const char *staticNULL = "";
	int hash;
	stringDef_s *str;
	stringDef_s *last;
	char *out;

#line 458
	assert( Sys_IsMainThread() );

	if ( !p )
		return NULL;

	if ( *p == 0 )
		return staticNULL;

	hash = hashForString( p );
	str = g_strHandle[hash];
	while ( str )
	{
#line 475
		assert( str->str );
		if ( !strcmp( p, str->str ) )
			return str->str;
		str = str->next;
	}

	out = (char *)UI_Alloc( strlen( p ) + 1, 1 );
	strcpy( out, p );

	str = g_strHandle[hash];
	last = str;
	while ( str && str->next )
	{
		last = str;
		str = str->next;
	}

	str = (stringDef_s *)UI_Alloc( sizeof( stringDef_s ), 4 );
	str->next = NULL;
	str->str = out;
	if ( last )
		last->next = str;
	else
		g_strHandle[hash] = str;

	return out;
}
