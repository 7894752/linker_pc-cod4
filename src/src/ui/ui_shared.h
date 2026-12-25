/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef UI_SHARED_H
#define UI_SHARED_H

#include "ui_utils.h"

#define MAX_LB_COLUMNS 16
#define MAX_MULTI_DVARS 32
#define MAX_MENUITEMS 256
#define MAX_MENUDEFS 512

#define WINDOW_VISIBLE              0x00000004
#define WINDOW_FORECOLORSET         0x00010000
#define WINDOW_DECORATION           0x00100000
#define WINDOW_HORIZONTALSCROLL     0x00200000
#define WINDOW_AUTOWRAPPED          0x00800000
#define WINDOW_POPUP                0x01000000
#define WINDOW_OUTOFBOUNDSCLICK     0x02000000
#define WINDOW_LEGACYSPLITSCREENSCALE 0x04000000
#define WINDOW_HIDDENDURINGFLASHBANG  0x10000000
#define WINDOW_HIDDENDURINGSCOPE      0x20000000
#define WINDOW_HIDDENDURINGUI         0x40000000

#define ITEM_TYPE_TEXT              0
#define ITEM_TYPE_BUTTON            1
#define ITEM_TYPE_RADIOBUTTON       2
#define ITEM_TYPE_CHECKBOX          3
#define ITEM_TYPE_EDITFIELD         4
#define ITEM_TYPE_COMBO             5
#define ITEM_TYPE_LISTBOX           6
#define ITEM_TYPE_MODEL             7
#define ITEM_TYPE_OWNERDRAW         8
#define ITEM_TYPE_NUMERICFIELD      9
#define ITEM_TYPE_SLIDER            10
#define ITEM_TYPE_YESNO             11
#define ITEM_TYPE_MULTI             12
#define ITEM_TYPE_DVARENUM          13
#define ITEM_TYPE_BIND              14
#define ITEM_TYPE_MENUMODEL         15
#define ITEM_TYPE_VALIDFILEFIELD    16
#define ITEM_TYPE_DECIMALFIELD      17
#define ITEM_TYPE_UPREDITFIELD      18

#define ITEM_DVAR_ENABLE            0x01
#define ITEM_DVAR_DISABLE           0x02
#define ITEM_DVAR_SHOW              0x04
#define ITEM_DVAR_HIDE              0x08
#define ITEM_DVAR_FOCUS             0x10

struct columnInfo_s
{
	int pos;
	int width;
	int maxChars;
	int alignment;
};

struct listBoxDef_s
{
	int mousePos;
	int startPos[MAX_POSSIBLE_LOCAL_CLIENTS];
	int endPos[MAX_POSSIBLE_LOCAL_CLIENTS];
	int drawPadding;
	float elementWidth;
	float elementHeight;
	int elementStyle;
	int numColumns;
	columnInfo_s columnInfo[MAX_LB_COLUMNS];
	const char *doubleClick;
	int notselectable;
	int noScrollBars;
	int usePaging;
	vec4_t selectBorder;
	vec4_t disableColor;
	Material *selectIcon;
};

struct editFieldDef_s
{
	float minVal;
	float maxVal;
	float defVal;
	float range;
	int maxChars;
	int maxCharsGotoNext;
	int maxPaintChars;
	int paintOffset;
};

struct multiDef_s
{
	const char *dvarList[MAX_MULTI_DVARS];
	const char *dvarStr[MAX_MULTI_DVARS];
	float dvarValue[MAX_MULTI_DVARS];
	int count;
	int strDef;
};

struct ItemKeyHandler
{
	int key;
	const char *action;
	ItemKeyHandler *next;
};

struct MenuList
{
	const char *name;
	int menuCount;
	menuDef_t **menus;
};

void UI_MapLoadInfo( const char *filename );
void Menu_SetupKeywordHash( void );
void Item_SetupKeywordHash( void );
MenuList *UI_LoadMenu( const char *menuFile, int imageTrack );
MenuList *UI_LoadMenus( const char *menuFile, int imageTrack );

#endif
