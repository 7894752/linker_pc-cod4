/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef UI_UTILS_H
#define UI_UTILS_H

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "ui_expressions.h"

#define MAX_POSSIBLE_LOCAL_CLIENTS 1

#define WINDOWDYNAMIC_CHECKMASK 0x000FFFFF
#define WINDOWSTATIC_CHECKMASK  0xFFF00000

struct Material;
struct snd_alias_list_t;
struct menuDef_t;
struct listBoxDef_s;
struct editFieldDef_s;
struct multiDef_s;
struct ItemKeyHandler;

struct rectDef_s
{
	float x;
	float y;
	float w;
	float h;
	int horzAlign;
	int vertAlign;
};

struct windowDef_t
{
	const char *name;
	rectDef_s rect;
	rectDef_s rectClient;
	const char *group;
	int style;
	int border;
	int ownerDraw;
	int ownerDrawFlags;
	float borderSize;
	int staticFlags;
	int dynamicFlags[MAX_POSSIBLE_LOCAL_CLIENTS];
	int nextTime;
	vec4_t foreColor;
	vec4_t backColor;
	vec4_t borderColor;
	vec4_t outlineColor;
	Material *background;
};

union itemDefData_t
{
	listBoxDef_s *listBox;
	editFieldDef_s *editField;
	multiDef_s *multi;
	const char *enumDvarName;
	void *data;
};

struct itemDef_s
{
	windowDef_t window;
	rectDef_s textRect[MAX_POSSIBLE_LOCAL_CLIENTS];
	int type;
	int dataType;
	int alignment;
	int fontEnum;
	int textAlignMode;
	float textalignx;
	float textaligny;
	float textscale;
	int textStyle;
	int gameMsgWindowIndex;
	int gameMsgWindowMode;
	const char *text;
	int itemFlags;
	menuDef_t *parent;
	const char *mouseEnterText;
	const char *mouseExitText;
	const char *mouseEnter;
	const char *mouseExit;
	const char *action;
	const char *onAccept;
	const char *onFocus;
	const char *leaveFocus;
	const char *dvar;
	const char *dvarTest;
	ItemKeyHandler *onKey;
	const char *enableDvar;
	int dvarFlags;
	snd_alias_list_t *focusSound;
	float special;
	int cursorPos[MAX_POSSIBLE_LOCAL_CLIENTS];
	itemDefData_t typeData;
	int imageTrack;
	statement_s visibleExp;
	statement_s textExp;
	statement_s materialExp;
	statement_s rectXExp;
	statement_s rectYExp;
	statement_s rectWExp;
	statement_s rectHExp;
	statement_s forecolorAExp;
};

struct menuDef_t
{
	windowDef_t window;
	const char *font;
	int fullScreen;
	int itemCount;
	int fontIndex;
	int cursorItem[MAX_POSSIBLE_LOCAL_CLIENTS];
	int fadeCycle;
	float fadeClamp;
	float fadeAmount;
	float fadeInAmount;
	float blurRadius;
	const char *onOpen;
	const char *onClose;
	const char *onESC;
	ItemKeyHandler *onKey;
	statement_s visibleExp;
	const char *allowedBinding;
	const char *soundName;
	int imageTrack;
	vec4_t focusColor;
	vec4_t disableColor;
	statement_s rectXExp;
	statement_s rectYExp;
	itemDef_s **items;
};

struct stringDef_s
{
	stringDef_s *next;
	const char *str;
};

inline const rectDef_s *Item_GetTextRect( int localClientNum, const itemDef_s *item )
{
#line 43
	bcassert( localClientNum, MAX_POSSIBLE_LOCAL_CLIENTS );
	assert( item );
	return &item->textRect[localClientNum];
}

// Dead-code reconstruction (not original source)
inline bool UI_IsValidLocalClient( int localClientNum )
{
	bcassert( localClientNum, MAX_POSSIBLE_LOCAL_CLIENTS );
	return localClientNum == 0;
}

void Window_SetDynamicFlags( int localClientNum, windowDef_t *w, const int flags );
void Window_SetStaticFlags( windowDef_t *w, const int flags );
void Menu_SetCursorItem( int localClientNum, menuDef_t *menu, int cursorItem );
void Item_SetTextRect( int localClientNum, itemDef_s *item, const rectDef_s *textRect );
void Menu_UpdatePosition( int localClientNum, menuDef_t *menu );
int Item_IsEditFieldDef( itemDef_s *item );
listBoxDef_s *Item_GetListBoxDef( itemDef_s *item );
editFieldDef_s *Item_GetEditFieldDef( itemDef_s *item );
multiDef_s *Item_GetMultiDef( itemDef_s *item );
void *UI_Alloc( int size, int alignment );
void String_Init( void );
const char *String_Alloc( const char *p );

#endif
