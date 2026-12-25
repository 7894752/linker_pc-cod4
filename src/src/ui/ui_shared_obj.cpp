/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../universal/q_parse.h"
#include "../universal/eval.h"
#include "../botlib/l_precomp.h"
#include "ui_shared.h"

extern char *I_strlwr( char *s );
extern "C" int FS_ReadFile( const char *qpath, void **buffer );
extern "C" void FS_FreeFile( void *buffer );
extern int FS_FOpenFileByMode( const char *qpath, int *f, fsMode_t mode );
extern int FS_Read( void *buffer, int len, int h );
extern void FS_FCloseFile( int h );
extern Material *Material_RegisterHandle( const char *name, int imageTrack );
extern Material *Material_RegisterAlias( Material *mat, const char *alias );
extern snd_alias_list_t *Com_FindSoundAlias( const char *name );
extern menuDef_t *UI_RegisterMenu( menuDef_t *menu, const char *filename, int line );

#define MENU_KEYWORD_HASH_SIZE 128
#define MENU_KEYWORD_HASH_SEED 128
#define ITEM_KEYWORD_HASH_SIZE 256
#define ITEM_KEYWORD_HASH_SEED 3855

#define MAX_EXPRESSION_TOKENS 200
#define UI_CON_CHANNEL_UI 13
#define UI_CON_CHANNEL_SYSTEM 16
#define UI_IMAGE_TRACK_UI 3
#define UI_MAX_EXPR_PAREN_DEPTH 16
#define UI_DEFAULT_MAX_PAINT_CHARS 256
#define UI_ITEM_FLAG_SAVEGAME 1
#define UI_ITEM_FLAG_CINEMATICSUBTITLE 2
#define UI_TEXT_ALIGN_COUNT 16
#define UI_TEXT_ALIGN_SUBMASK 3

struct LoadMenusGlob
{
	float fadeClamp;
	int fadeCycle;
	float fadeAmount;
	float fadeInAmount;
	MenuList menuList;
	itemDef_s *items[MAX_MENUITEMS];
};

template< typename T, int HASH_SIZE, int HASH_SEED >
struct KeywordHashEntry
{
	const char *keyword;
	int ( *func )( T *, int );
};

typedef KeywordHashEntry< menuDef_t, MENU_KEYWORD_HASH_SIZE, MENU_KEYWORD_HASH_SEED > MenuKeywordHashEntry;
typedef KeywordHashEntry< itemDef_s, ITEM_KEYWORD_HASH_SIZE, ITEM_KEYWORD_HASH_SEED > ItemKeywordHashEntry;

// Dead-code reconstruction (not original source)
bool UI_ValidateLocalClient( int localClientNum )
{
	return UI_IsValidLocalClient( localClientNum );
}

static void Menu_FreeItemMemory( itemDef_s *item )
{
#line 106
	assert( item );
	Expression_Free( &item->visibleExp );
	Expression_Free( &item->materialExp );
	Expression_Free( &item->textExp );
	Expression_Free( &item->rectXExp );
	Expression_Free( &item->rectYExp );
	Expression_Free( &item->rectWExp );
	Expression_Free( &item->rectHExp );
	Expression_Free( &item->forecolorAExp );
}

static void Menu_FreeMemory( menuDef_t *menu )
{
	int i;

	for ( i = 0; i < menu->itemCount; i++ )
	{
		Menu_FreeItemMemory( menu->items[i] );
	}
	Expression_Free( &menu->visibleExp );
	Expression_Free( &menu->rectXExp );
	Expression_Free( &menu->rectYExp );
}

// Dead-code reconstruction (not original source)
void UI_FormatDollarName( char *out, int outSize, const char *key )
{
	Com_sprintf( out, outSize, "$%s", key );
}

/*
=============
UI_MapLoadInfo
=============
*/
void UI_MapLoadInfo( const char *filename )
{
	char *buf;
	const char *p;
	const char *token;
	char key[256];
	char name[MAX_QPATH];
	Material *mat;

	if ( !filename[0] )
		return;

	if ( FS_ReadFile( filename, (void **)&buf ) < 0 )
	{
		Com_PrintWarning( UI_CON_CHANNEL_UI, "WARNING: Could not find '%s'.\n", filename );
		return;
	}

	p = buf;
	Com_BeginParseSession( filename );
	Com_SetCSV( 1 );

	while ( 1 )
	{
		size_t len;

		token = Com_Parse( &p );
		if ( !token[0] )
			break;
		len = strlen( token ) + 1;
		if ( len >= sizeof( key ) )
		{
			Com_EndParseSession();
			Com_Error( ERR_DROP, "key '%s' is %i > %i characters long", key, len - 1, sizeof( key ) - 1 );
		}
		memcpy( key, token, len );
		token = Com_ParseOnLine( &p );
		if ( !token[0] )
		{
			Com_EndParseSession();
			Com_Error( ERR_DROP, "key '%s' missing value in '%s'\n", key, filename );
			break;
		}
		mat = Material_RegisterHandle( token, UI_IMAGE_TRACK_UI );
		Com_sprintf( name, sizeof( name ), "$%s", key );
		I_strlwr( name );
		Material_RegisterAlias( mat, name );
	}

	Com_EndParseSession();
	FS_FreeFile( buf );
}

static void PC_SourceError( int handle, const char *format, ... )
{
	static char string[4096];
	char filename[128];
	int line;
	va_list argptr;

	va_start( argptr, format );
	_vsnprintf( string, sizeof( string ), format, argptr );
	va_end( argptr );

	filename[0] = '\0';
	line = 0;
	PC_SourceFileAndLine( handle, filename, &line );
	Com_PrintError( UI_CON_CHANNEL_UI, "Menu load error: %s, line %d: %s\n", filename, line, string );
}

static const ItemKeywordHashEntry *itemParseKeywordHash[ITEM_KEYWORD_HASH_SIZE];
static char menuBuf[32768];
static const MenuKeywordHashEntry *menuParseKeywordHash[MENU_KEYWORD_HASH_SIZE];
static char g_itemTextFileBuffer[4096];
static LoadMenusGlob loadMenusGlob;

static int PC_Float_Expression_Parse( int handle, float *f );
static int PC_Int_ParseOnLine( int handle, int *i );
static int PC_Int_Expression_Parse( int handle, int *i );

static int PC_Float_Parse( int handle, float *f )
{
	pc_token_t token;
	int negative;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] == '(' )
		return PC_Float_Expression_Parse( handle, f );
	negative = 0;
	if ( token.string[0] == '-' )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
			return 0;
		negative = 1;
	}
	if ( token.type != TT_NUMBER )
	{
		PC_SourceError( handle, "expected float but found %s\n", token.string );
		return 0;
	}
	if ( negative )
		*f = -token.floatvalue;
	else
		*f = token.floatvalue;
	return 1;
}

static int PC_Color_Parse( int handle, vec4_t *c )
{
	int i;
	float f;

	for ( i = 0; i < 4; i++ )
	{
		if ( !PC_Float_Parse( handle, &f ) )
			return 0;
		( *c )[i] = f;
	}
	return 1;
}

static int PC_Int_Parse( int handle, int *i )
{
	pc_token_t token;
	int negative;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] == '(' )
		return PC_Int_Expression_Parse( handle, i );
	negative = 0;
	if ( token.string[0] == '-' )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
			return 0;
		negative = 1;
	}
	if ( token.type != TT_NUMBER )
	{
		PC_SourceError( handle, "expected integer but found %s\n", token.string );
		return 0;
	}
	*i = token.intvalue;
	if ( negative )
		*i = -*i;
	return 1;
}

static int PC_Rect_Parse( int handle, rectDef_s *r )
{
	if ( PC_Float_Parse( handle, &r->x ) )
	{
		if ( PC_Float_Parse( handle, &r->y ) )
		{
			if ( PC_Float_Parse( handle, &r->w ) )
			{
				if ( PC_Float_Parse( handle, &r->h ) )
				{
					if ( !PC_Int_ParseOnLine( handle, &r->horzAlign ) )
						r->horzAlign = 0;
					if ( !PC_Int_ParseOnLine( handle, &r->vertAlign ) )
						r->vertAlign = 0;
					return 1;
				}
			}
		}
	}
	return 0;
}

/*
=============
PC_Float_Expression_Parse
=============
*/
static int PC_Float_Expression_Parse( int handle, float *f )
{
	Eval eval;
	EvalOperatorType op;
	EvalValue result;
	pc_token_t token;
	int parenDepth;

	eval.opStackPos = 0;
	eval.valStackPos = 0;
	eval.parenCount = 0;
	eval.pushedOp = false;
	parenDepth = 0;

	while ( PC_ReadTokenHandle( handle, &token ) )
	{
		if ( token.type == TT_NUMBER )
		{
			if ( !Eval_PushNumber( &eval, token.floatvalue ) )
			{
				PC_SourceError( handle, "error evaluating expression\n" );
				return 0;
			}
		}
		else
		{
			if ( !Eval_OperatorForToken( token.string, &op ) )
			{
				PC_SourceError( handle, "expected operator but found %s\n", token.string );
				return 0;
			}
			if ( op == EVAL_OP_RPAREN )
			{
				if ( !parenDepth )
				{
					if ( Eval_AnyMissingOperands( &eval ) )
					{
						PC_SourceError( handle, "error evaluating expression\n" );
						return 0;
					}
					result = Eval_Solve( &eval );
#line 313
					assert( result.type == EVAL_VALUE_DOUBLE );
					*f = (float)result.u.d;
					return 1;
				}
				parenDepth--;
			}
			else if ( op == EVAL_OP_LPAREN )
			{
				parenDepth++;
				if ( parenDepth > UI_MAX_EXPR_PAREN_DEPTH )
				{
					PC_SourceError( handle, "too much recursive macro expansion\n" );
					return 0;
				}
			}
			Eval_PushOperator( &eval, op );
		}
	}
	return 0;
}

static int PC_Int_ParseOnLine( int handle, int *i )
{
	pc_token_t token;
	int negative;

	if ( !PC_ReadLineHandle( handle, &token ) )
		return 0;
	negative = 0;
	if ( token.string[0] == '-' )
	{
		if ( !PC_ReadLineHandle( handle, &token ) )
			return 0;
		negative = 1;
	}
	if ( token.type != TT_NUMBER )
	{
		PC_SourceError( handle, "expected integer but found %s\n", token.string );
		return 0;
	}
	*i = token.intvalue;
	if ( negative )
		*i = -*i;
	return 1;
}

/*
=============
PC_Int_Expression_Parse
=============
*/
static int PC_Int_Expression_Parse( int handle, int *i )
{
	Eval eval;
	EvalOperatorType op;
	EvalValue result;
	pc_token_t token;
	int parenDepth;

	eval.opStackPos = 0;
	eval.valStackPos = 0;
	eval.parenCount = 0;
	eval.pushedOp = false;
	parenDepth = 0;

	while ( PC_ReadTokenHandle( handle, &token ) )
	{
		if ( token.type == TT_NUMBER )
		{
			if ( !Eval_PushInteger( &eval, token.intvalue ) )
			{
				PC_SourceError( handle, "error evaluating expression\n" );
				return 0;
			}
		}
		else
		{
			if ( !Eval_OperatorForToken( token.string, &op ) )
			{
				PC_SourceError( handle, "expected operator but found %s\n", token.string );
				return 0;
			}
			if ( op == EVAL_OP_RPAREN )
			{
				if ( !parenDepth )
				{
					if ( Eval_AnyMissingOperands( &eval ) )
					{
						PC_SourceError( handle, "error evaluating expression\n" );
						return 0;
					}
					result = Eval_Solve( &eval );
#line 464
					assert( result.type == EVAL_VALUE_INT );
					*i = result.u.i;
					return 1;
				}
				parenDepth--;
			}
			else if ( op == EVAL_OP_LPAREN )
			{
				parenDepth++;
				if ( parenDepth > UI_MAX_EXPR_PAREN_DEPTH )
				{
					PC_SourceError( handle, "too much recursive macro expansion\n" );
					return 0;
				}
			}
			Eval_PushOperator( &eval, op );
		}
	}
	return 0;
}

static int PC_String_Parse( int handle, const char **out )
{
	pc_token_t token;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;

	*out = String_Alloc( token.string );
	return 1;
}

/*
=============
PC_Script_Parse
=============
*/
static int PC_Script_Parse( int handle, const char **out )
{
	char script[5120];
	pc_token_t token;

	memset( script, 0, sizeof( script ) );

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( I_stricmp( token.string, "{" ) != 0 )
		return 0;

	while ( 1 )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
			return 0;

		if ( I_stricmp( token.string, "}" ) == 0 )
		{
			*out = String_Alloc( script );
			return 1;
		}

		if ( strlen( script ) + strlen( token.string ) > sizeof( script ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "action block too long that starts with: %s\n", script );
			return 0;
		}

		if ( token.string[0] != '\0' && token.string[1] == '\0' )
			I_strncat( script, sizeof( script ), token.string );
		else
			I_strncat( script, sizeof( script ), va( "\"%s\"", token.string ) );

		if ( strlen( script ) + 1 > sizeof( script ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "action block too long that starts with: %s\n", script );
			return 0;
		}
		I_strncat( script, sizeof( script ), " " );
	}
}

static inline int KeywordHash_KeySeed( const char *str, int hashSize, int hashSeed )
{
	int hash;
	int i;

	hash = 0;
	for ( i = 0; str[i]; i++ )
		hash += tolower( str[i] ) * ( i + hashSeed );
	return ( hash + ( hash >> 8 ) ) & ( hashSize - 1 );
}

template< int HASH_SIZE, int HASH_SEED >
static int KeywordHash_Key( const char *str )
{
	int hash;
	int i;

	hash = 0;
	for ( i = 0; str[i]; i++ )
		hash += tolower( str[i] ) * ( i + HASH_SEED );
	return ( hash + ( hash >> 8 ) ) & ( HASH_SIZE - 1 );
}

template< typename T, int HASH_SIZE, int HASH_SEED >
static bool KeywordHash_IsValidSeed( const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *array, int count, int seed )
{
	bool used[HASH_SIZE];
	int i;
	int hash;

	memset( used, 0, sizeof( used ) );
	for ( i = 0; i < count; i++ )
	{
		hash = KeywordHash_KeySeed( array[i].keyword, HASH_SIZE, seed );
		if ( used[hash] )
			return false;
		used[hash] = true;
	}
	return true;
}

template< typename T, int HASH_SIZE, int HASH_SEED >
static int KeywordHash_PickSeed( const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *array, int count )
{
	int seed;

	for ( seed = 0; !KeywordHash_IsValidSeed( array, count, seed ); seed++ )
	{
#line 673
		assertMsg( seed != 65536, "%i, %i", seed, 65536 );
	}
	return seed;
}

template< typename T, int HASH_SIZE, int HASH_SEED >
static void KeywordHash_Validate( const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *array, int count )
{
#line 685
	assertWithInt( KeywordHash_IsValidSeed( array, count, HASH_SEED ), KeywordHash_PickSeed( array, count ) );
}

template< typename T, int HASH_SIZE, int HASH_SEED >
static void KeywordHash_Add( const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > **table, const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *entry )
{
	int hash = KeywordHash_Key< HASH_SIZE, HASH_SEED >( entry->keyword );
#line 695
	assert( table[hash] == NULL );
	table[hash] = entry;
}

template< typename T, int HASH_SIZE, int HASH_SEED >
static const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *KeywordHash_Find( const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *const *table, const char *keyword )
{
	const KeywordHashEntry< T, HASH_SIZE, HASH_SEED > *entry;

	entry = table[KeywordHash_Key< HASH_SIZE, HASH_SEED >( keyword )];
	if ( entry && !I_stricmp( entry->keyword, keyword ) )
		return entry;
	return NULL;
}

static void Window_Init( windowDef_t *w )
{
	memset( w, 0, sizeof( windowDef_t ) );
	w->borderSize = 1.0f;
	w->foreColor[0] = w->foreColor[1] = w->foreColor[2] = w->foreColor[3] = 1.0f;
}

static void Menu_Init( menuDef_t *menu, int imageTrack )
{
	memset( menu, 0, sizeof( menuDef_t ) );
	Menu_SetCursorItem( 0, menu, -1 );
	menu->fadeAmount = loadMenusGlob.fadeAmount;
	menu->fadeInAmount = loadMenusGlob.fadeInAmount;
	menu->fadeClamp = loadMenusGlob.fadeClamp;
	menu->fadeCycle = loadMenusGlob.fadeCycle;
	menu->imageTrack = imageTrack;
	menu->items = loadMenusGlob.items;
	Window_Init( &menu->window );
}

static int MenuParse_name( menuDef_t *menu, int handle )
{
	if ( !PC_String_Parse( handle, &menu->window.name ) )
		return 0;
	I_strlwr( (char *)menu->window.name );
	return 1;
}

static int MenuParse_fullscreen( menuDef_t *menu, int handle )
{
	return PC_Int_Parse( handle, &menu->fullScreen );
}

static int MenuParse_rect( menuDef_t *menu, int handle )
{
	return PC_Rect_Parse( handle, &menu->window.rect );
}

static int MenuParse_style( menuDef_t *menu, int handle )
{
	return PC_Int_Parse( handle, &menu->window.style );
}

// Dead-code reconstruction (not original source)
float UI_GetDefaultTextScale( void )
{
	return 0.55f;
}

static int MenuParse_visible( menuDef_t *menu, int handle )
{
	const char *tempStr;

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	if ( !I_stricmp( tempStr, "when" ) || !I_stricmp( tempStr, "if" ) )
	{
		Window_SetDynamicFlags( 0, &menu->window, menu->window.dynamicFlags[0] | WINDOW_VISIBLE );
		menu->visibleExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
		if ( Expression_Read( handle, &menu->visibleExp, MAX_EXPRESSION_TOKENS ) )
			return 1;
	}
	if ( atoi( tempStr ) )
		Window_SetDynamicFlags( 0, &menu->window, menu->window.dynamicFlags[0] | WINDOW_VISIBLE );
	return 1;
}

static int MenuParse_onOpen( menuDef_t *menu, int handle )
{
	return PC_Script_Parse( handle, &menu->onOpen );
}

static int MenuParse_onClose( menuDef_t *menu, int handle )
{
	return PC_Script_Parse( handle, &menu->onClose );
}

static int MenuParse_onESC( menuDef_t *menu, int handle )
{
	return PC_Script_Parse( handle, &menu->onESC );
}

/*
=============
MenuParse_exp
=============
*/
static int MenuParse_exp( menuDef_t *menu, int handle )
{
	const char *tempStr;
	pc_token_t token;

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	if ( !I_stricmp( tempStr, "visible" ) )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: line ended early after \"visible\"\n" );
			return 0;
		}
		if ( I_stricmp( token.string, "when" ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: Expected 'when' after \"visible\" but found \"%s\"\n", token.string );
		}
		else
		{
			Window_SetDynamicFlags( 0, &menu->window, menu->window.dynamicFlags[0] | WINDOW_VISIBLE );
			menu->visibleExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &menu->visibleExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
	}
	else if ( !I_stricmp( tempStr, "rect" ) )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: line ended early after \"exp rect\"\n" );
			return 0;
		}
		if ( !I_stricmp( token.string, "X" ) )
		{
			menu->rectXExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &menu->rectXExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		else if ( !I_stricmp( token.string, "Y" ) )
		{
			menu->rectYExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &menu->rectYExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		else
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: Expected 'X' or 'Y' after \"exp rect\" but found \"%s\"\n", token.string );
		}
	}
	return 0;
}

static int MenuParse_border( menuDef_t *menu, int handle )
{
	return PC_Int_Parse( handle, &menu->window.border );
}

static int MenuParse_borderSize( menuDef_t *menu, int handle )
{
	return PC_Float_Parse( handle, &menu->window.borderSize );
}

static int MenuParse_backcolor( menuDef_t *menu, int handle )
{
	return PC_Color_Parse( handle, &menu->window.backColor );
}

static int MenuParse_forecolor( menuDef_t *menu, int handle )
{
	if ( !PC_Color_Parse( handle, &menu->window.foreColor ) )
		return 0;
	Window_SetDynamicFlags( 0, &menu->window, menu->window.dynamicFlags[0] | WINDOW_FORECOLORSET );
	return 1;
}

static int MenuParse_bordercolor( menuDef_t *menu, int handle )
{
	return PC_Color_Parse( handle, &menu->window.borderColor );
}

static int MenuParse_focuscolor( menuDef_t *menu, int handle )
{
	return PC_Color_Parse( handle, &menu->focusColor );
}

static int MenuParse_disablecolor( menuDef_t *menu, int handle )
{
	return PC_Color_Parse( handle, &menu->disableColor );
}

static int MenuParse_outlinecolor( menuDef_t *menu, int handle )
{
	return PC_Color_Parse( handle, &menu->window.outlineColor );
}

static int MenuParse_background( menuDef_t *menu, int handle )
{
	const char *tempStr;
	char name[MAX_QPATH];

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	I_strncpyz( name, tempStr, sizeof( name ) );
	I_strlwr( name );
	menu->window.background = Material_RegisterHandle( name, menu->imageTrack );
	return 1;
}

static int MenuParse_ownerdrawFlag( menuDef_t *menu, int handle )
{
	int flag;

	if ( !PC_Int_Parse( handle, &flag ) )
		return 0;
	menu->window.ownerDrawFlags |= flag;
	return 1;
}

static int MenuParse_ownerdraw( menuDef_t *menu, int handle )
{
	return PC_Int_Parse( handle, &menu->window.ownerDraw );
}

static int MenuParse_popup( menuDef_t *menu, int handle )
{
	Window_SetStaticFlags( &menu->window, menu->window.staticFlags | WINDOW_POPUP );
	return 1;
}

static int MenuParse_outOfBounds( menuDef_t *menu, int handle )
{
	Window_SetStaticFlags( &menu->window, menu->window.staticFlags | WINDOW_OUTOFBOUNDSCLICK );
	return 1;
}

static int MenuParse_soundLoop( menuDef_t *menu, int handle )
{
	pc_token_t token;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] )
		menu->soundName = String_Alloc( token.string );
	return 1;
}

static int MenuParse_fadeClamp( menuDef_t *menu, int handle )
{
	return PC_Float_Parse( handle, &menu->fadeClamp );
}

static int MenuParse_fadeAmount( menuDef_t *menu, int handle )
{
	return PC_Float_Parse( handle, &menu->fadeAmount );
}

static int MenuParse_fadeInAmount( menuDef_t *menu, int handle )
{
	return PC_Float_Parse( handle, &menu->fadeInAmount );
}

static int MenuParse_fadeCycle( menuDef_t *menu, int handle )
{
	return PC_Int_Parse( handle, &menu->fadeCycle );
}

static int MenuParse_execKey( menuDef_t *menu, int handle )
{
	pc_token_t token;
	const char *action;
	ItemKeyHandler *handler;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( !PC_Script_Parse( handle, &action ) )
		return 0;
	handler = (ItemKeyHandler *)UI_Alloc( sizeof( ItemKeyHandler ), 4 );
	handler->key = (unsigned char)token.string[0];
	handler->action = action;
	handler->next = menu->onKey;
	menu->onKey = handler;
	return 1;
}

static int MenuParse_execKeyInt( menuDef_t *menu, int handle )
{
	int key;
	const char *action;
	ItemKeyHandler *handler;

	if ( !PC_Int_Parse( handle, &key ) )
		return 0;
	if ( !PC_Script_Parse( handle, &action ) )
		return 0;
	handler = (ItemKeyHandler *)UI_Alloc( sizeof( ItemKeyHandler ), 4 );
	handler->key = key;
	handler->action = action;
	handler->next = menu->onKey;
	menu->onKey = handler;
	return 1;
}

static int MenuParse_blurWorld( menuDef_t *menu, int handle )
{
#line 1134
	assert( menu );
	if ( !PC_Float_Parse( handle, &menu->blurRadius ) )
		return 0;
	if ( menu->blurRadius < 0.0f )
	{
		PC_SourceError( handle, "blur must be >= 0; %g is invalid", menu->blurRadius );
		return 0;
	}
	return 1;
}

static int MenuParse_StaticFlag( menuDef_t *menu, int flag )
{
#line 1150
	assert( menu );
	Window_SetStaticFlags( &menu->window, menu->window.staticFlags | flag );
	return 1;
}

static int MenuParse_legacySplitScreenScale( menuDef_t *menu, int handle )
{
	return MenuParse_StaticFlag( menu, WINDOW_LEGACYSPLITSCREENSCALE );
}

static int MenuParse_hiddenDuringScope( menuDef_t *menu, int handle )
{
	return MenuParse_StaticFlag( menu, WINDOW_HIDDENDURINGSCOPE );
}

static int MenuParse_hiddenDuringFlashbang( menuDef_t *menu, int handle )
{
	return MenuParse_StaticFlag( menu, WINDOW_HIDDENDURINGFLASHBANG );
}

static int MenuParse_hiddenDuringUI( menuDef_t *menu, int handle )
{
	return MenuParse_StaticFlag( menu, WINDOW_HIDDENDURINGUI );
}

static int MenuParse_allowedBinding( menuDef_t *menu, int handle )
{
	if ( menu->allowedBinding )
		PC_SourceError( handle, "Only one 'allowedBinding' is supported" );
	return PC_String_Parse( handle, &menu->allowedBinding );
}

static const char *Item_ReadTextFile( const char *filename )
{
	int f;
	int len;

	len = FS_FOpenFileByMode( filename, &f, FS_READ );
	if ( !f )
		return NULL;
	if ( len >= sizeof( g_itemTextFileBuffer ) )
	{
		FS_FCloseFile( f );
		Com_PrintError( UI_CON_CHANNEL_SYSTEM, "Menu file %s is larger than the %i byte buffer used to parse menu files\n", filename, sizeof( g_itemTextFileBuffer ) );
		return NULL;
	}
	FS_Read( g_itemTextFileBuffer, len < (int)sizeof( g_itemTextFileBuffer ) ? len : (int)sizeof( g_itemTextFileBuffer ), f );
	g_itemTextFileBuffer[len] = '\0';
	FS_FCloseFile( f );
	return g_itemTextFileBuffer;
}

/*
=============
Item_InitTypeData
=============
*/
static void Item_InitTypeData( itemDef_s *item, int handle )
{
	if ( item->typeData.data )
	{
		if ( item->dataType != item->type )
			PC_SourceError( handle, "Attempting to change type from %d to %d.\nMove the type definition higher up in the itemDef.\n", item->dataType, item->type );
		return;
	}

	item->dataType = item->type;
	if ( item->type == ITEM_TYPE_LISTBOX )
	{
		item->typeData.listBox = (listBoxDef_s *)UI_Alloc( sizeof( listBoxDef_s ), 4 );
	}
	else if ( item->type == ITEM_TYPE_EDITFIELD ||
		item->type == ITEM_TYPE_NUMERICFIELD ||
		item->type == ITEM_TYPE_VALIDFILEFIELD ||
		item->type == ITEM_TYPE_UPREDITFIELD ||
		item->type == ITEM_TYPE_YESNO ||
		item->type == ITEM_TYPE_BIND ||
		item->type == ITEM_TYPE_SLIDER ||
		item->type == ITEM_TYPE_TEXT ||
		item->type == ITEM_TYPE_DECIMALFIELD )
	{
		item->typeData.editField = (editFieldDef_s *)UI_Alloc( sizeof( editFieldDef_s ), 4 );
		if ( item->type == ITEM_TYPE_EDITFIELD ||
			item->type == ITEM_TYPE_VALIDFILEFIELD ||
			item->type == ITEM_TYPE_NUMERICFIELD ||
			item->type == ITEM_TYPE_UPREDITFIELD ||
			item->type == ITEM_TYPE_DECIMALFIELD )
		{
			editFieldDef_s *editDef = Item_GetEditFieldDef( item );
#line 1293
			assert( editDef );
			if ( !editDef->maxPaintChars )
				editDef->maxPaintChars = UI_DEFAULT_MAX_PAINT_CHARS;
		}
	}
	else if ( item->type == ITEM_TYPE_MULTI )
	{
		item->typeData.multi = (multiDef_s *)UI_Alloc( sizeof( multiDef_s ), 4 );
	}
}

static int ItemParse_name( itemDef_s *item, int handle )
{
	return PC_String_Parse( handle, &item->window.name );
}

static int ItemParse_focusSound( itemDef_s *item, int handle )
{
	const char *tempStr;

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	item->focusSound = Com_FindSoundAlias( tempStr );
	return 1;
}

static int ItemParse_text( itemDef_s *item, int handle )
{
	return PC_String_Parse( handle, &item->text );
}

static int ItemParse_textfile( itemDef_s *item, int handle )
{
	pc_token_t token;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	item->text = String_Alloc( Item_ReadTextFile( token.string ) );
	return 1;
}

static int ItemParse_textsavegame( itemDef_s *item, int handle )
{
	item->itemFlags |= UI_ITEM_FLAG_SAVEGAME;
	item->text = "savegameinfo";
	return 1;
}

static int ItemParse_textcinematicsubtitle( itemDef_s *item, int handle )
{
	item->itemFlags |= UI_ITEM_FLAG_CINEMATICSUBTITLE;
	item->text = "cinematicsubtitle";
	return 1;
}

static int ItemParse_group( itemDef_s *item, int handle )
{
	return PC_String_Parse( handle, &item->window.group );
}

static int ItemParse_rect( itemDef_s *item, int handle )
{
	return PC_Rect_Parse( handle, &item->window.rectClient );
}

static int ItemParse_origin( itemDef_s *item, int handle )
{
	int x, y;

	if ( !PC_Int_Parse( handle, &x ) )
		return 0;
	if ( !PC_Int_Parse( handle, &y ) )
		return 0;
	item->window.rectClient.x += x;
	item->window.rectClient.y += y;
	return 1;
}

static int ItemParse_style( itemDef_s *item, int handle )
{
	return PC_Int_Parse( handle, &item->window.style );
}

static int ItemParse_decoration( itemDef_s *item, int handle )
{
	Window_SetStaticFlags( &item->window, item->window.staticFlags | WINDOW_DECORATION );
	return 1;
}

static int ItemParse_notselectable( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( item->type == ITEM_TYPE_LISTBOX )
		listPtr->notselectable = 1;
	return 1;
}

static int ItemParse_noscrollbars( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( item->type == ITEM_TYPE_LISTBOX )
		listPtr->noScrollBars = 1;
	return 1;
}

static int ItemParse_usepaging( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( item->type == ITEM_TYPE_LISTBOX )
		listPtr->usePaging = 1;
	return 1;
}

static int ItemParse_autowrapped( itemDef_s *item, int handle )
{
	Window_SetStaticFlags( &item->window, item->window.staticFlags | WINDOW_AUTOWRAPPED );
	return 1;
}

static int ItemParse_horizontalscroll( itemDef_s *item, int handle )
{
	Window_SetStaticFlags( &item->window, item->window.staticFlags | WINDOW_HORIZONTALSCROLL );
	return 1;
}

static int ItemParse_type( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->type ) )
		return 0;
	Item_InitTypeData( item, handle );
	return 1;
}

static int ItemParse_elementwidth( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( !PC_Float_Parse( handle, &listPtr->elementWidth ) )
		return 0;
	return 1;
}

static int ItemParse_elementheight( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( !PC_Float_Parse( handle, &listPtr->elementHeight ) )
		return 0;
	return 1;
}

static int ItemParse_feeder( itemDef_s *item, int handle )
{
	if ( !PC_Float_Parse( handle, &item->special ) )
		return 0;
	return 1;
}

static int ItemParse_elementtype( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( !PC_Int_Parse( handle, &listPtr->elementStyle ) )
		return 0;
	return 1;
}

/*
=============
ItemParse_columns
=============
*/
static int ItemParse_columns( itemDef_s *item, int handle )
{
	int num;
	int i;
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( PC_Int_Parse( handle, &num ) )
	{
		if ( num > MAX_LB_COLUMNS )
			num = MAX_LB_COLUMNS;
		listPtr->numColumns = num;
		for ( i = 0; i < num; i++ )
		{
			int pos, width, maxChars, alignment;
			if ( PC_Int_Parse( handle, &pos ) && PC_Int_Parse( handle, &width ) && PC_Int_Parse( handle, &maxChars ) )
			{
				listPtr->columnInfo[i].pos = pos;
				listPtr->columnInfo[i].width = width;
				listPtr->columnInfo[i].maxChars = maxChars;
				if ( PC_Int_ParseOnLine( handle, &alignment ) )
					listPtr->columnInfo[i].alignment = alignment;
				else
					listPtr->columnInfo[i].alignment = 0;
			}
			else
			{
				return 0;
			}
		}
		return 1;
	}
	return 0;
}

static int ItemParse_border( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->window.border ) )
		return 0;
	return 1;
}

static int ItemParse_bordersize( itemDef_s *item, int handle )
{
	if ( !PC_Float_Parse( handle, &item->window.borderSize ) )
		return 0;
	return 1;
}

static int ItemParse_visible( itemDef_s *item, int handle )
{
	const char *tempStr;

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	if ( !I_stricmp( tempStr, "when" ) || !I_stricmp( tempStr, "if" ) )
	{
		Window_SetDynamicFlags( 0, &item->window, item->window.dynamicFlags[0] | WINDOW_VISIBLE );
		item->visibleExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
		if ( Expression_Read( handle, &item->visibleExp, MAX_EXPRESSION_TOKENS ) )
			return 1;
	}
	if ( atoi( tempStr ) )
		Window_SetDynamicFlags( 0, &item->window, item->window.dynamicFlags[0] | WINDOW_VISIBLE );
	return 1;
}

static int ItemParse_ownerdraw( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->window.ownerDraw ) )
		return 0;
	item->type = ITEM_TYPE_OWNERDRAW;
	return 1;
}

static int ItemParse_align( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->alignment ) )
		return 0;
	return 1;
}

static bool Item_IsValidTextAlign( int align )
{
	return align >= 0 && align < UI_TEXT_ALIGN_COUNT && ( align & UI_TEXT_ALIGN_SUBMASK ) != UI_TEXT_ALIGN_SUBMASK;
}

static int ItemParse_textalign( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->textAlignMode ) )
		return 0;
	if ( !Item_IsValidTextAlign( item->textAlignMode ) )
	{
		PC_SourceError( handle, "expected ITEM_ALIGN_* value\n" );
		return 0;
	}
	return 1;
}

static int ItemParse_textalignx( itemDef_s *item, int handle )
{
	if ( !PC_Float_Parse( handle, &item->textalignx ) )
		return 0;
	return 1;
}

static int ItemParse_textaligny( itemDef_s *item, int handle )
{
	if ( !PC_Float_Parse( handle, &item->textaligny ) )
		return 0;
	return 1;
}

static int ItemParse_textscale( itemDef_s *item, int handle )
{
	if ( !PC_Float_Parse( handle, &item->textscale ) )
		return 0;
	return 1;
}

static int ItemParse_textstyle( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->textStyle ) )
		return 0;
	return 1;
}

static int ItemParse_textfont( itemDef_s *item, int handle )
{
	if ( !PC_Int_Parse( handle, &item->fontEnum ) )
		return 0;
	return 1;
}

static int ItemParse_backcolor( itemDef_s *item, int handle )
{
	int i;
	float f;

	for ( i = 0; i < 4; i++ )
	{
		if ( !PC_Float_Parse( handle, &f ) )
			return 0;
		item->window.backColor[i] = f;
	}
	return 1;
}

static int ItemParse_forecolor( itemDef_s *item, int handle )
{
	int i;
	float f;

	for ( i = 0; i < 4; i++ )
	{
		if ( !PC_Float_Parse( handle, &f ) )
			return 0;
		item->window.foreColor[i] = f;
		Window_SetDynamicFlags( 0, &item->window, item->window.dynamicFlags[0] | WINDOW_FORECOLORSET );
	}
	return 1;
}

static int ItemParse_bordercolor( itemDef_s *item, int handle )
{
	int i;
	float f;

	for ( i = 0; i < 4; i++ )
	{
		if ( !PC_Float_Parse( handle, &f ) )
			return 0;
		item->window.borderColor[i] = f;
	}
	return 1;
}

static int ItemParse_outlinecolor( itemDef_s *item, int handle )
{
	if ( !PC_Color_Parse( handle, &item->window.outlineColor ) )
		return 0;
	return 1;
}

static int ItemParse_background( itemDef_s *item, int handle )
{
	const char *tempStr;
	char name[MAX_QPATH];

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	I_strncpyz( name, tempStr, sizeof( name ) );
	I_strlwr( name );
	item->window.background = Material_RegisterHandle( name, item->imageTrack );
	return 1;
}

static int ItemParse_doubleclick( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( !PC_Script_Parse( handle, &listPtr->doubleClick ) )
		return 0;
	return 1;
}

static int ItemParse_onFocus( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->onFocus ) )
		return 0;
	return 1;
}

static int ItemParse_leaveFocus( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->leaveFocus ) )
		return 0;
	return 1;
}

static int ItemParse_mouseEnter( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->mouseEnter ) )
		return 0;
	return 1;
}

static int ItemParse_mouseExit( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->mouseExit ) )
		return 0;
	return 1;
}

static int ItemParse_mouseEnterText( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->mouseEnterText ) )
		return 0;
	return 1;
}

static int ItemParse_mouseExitText( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->mouseExitText ) )
		return 0;
	return 1;
}

static int ItemParse_action( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->action ) )
		return 0;
	return 1;
}

static int ItemParse_accept( itemDef_s *item, int handle )
{
	if ( !PC_Script_Parse( handle, &item->onAccept ) )
		return 0;
	return 1;
}

static int ItemParse_special( itemDef_s *item, int handle )
{
	if ( !PC_Float_Parse( handle, &item->special ) )
		return 0;
	return 1;
}

static int ItemParse_dvarTest( itemDef_s *item, int handle )
{
	if ( !PC_String_Parse( handle, &item->dvarTest ) )
		return 0;
	return 1;
}

static int ItemParse_dvar( itemDef_s *item, int handle )
{
	editFieldDef_s *editPtr;

	Item_InitTypeData( item, handle );
	if ( !PC_String_Parse( handle, &item->dvar ) )
		return 0;
	if ( item->typeData.data && Item_IsEditFieldDef( item ) )
	{
		editPtr = Item_GetEditFieldDef( item );
#line 1984
		assert( editPtr );
		editPtr->minVal = -1.0f;
		editPtr->maxVal = -1.0f;
		editPtr->defVal = -1.0f;
	}
	return 1;
}

static int ItemParse_maxChars( itemDef_s *item, int handle )
{
	int maxChars;
	editFieldDef_s *editPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	if ( !PC_Int_Parse( handle, &maxChars ) )
		return 0;
	editPtr = Item_GetEditFieldDef( item );
	if ( !editPtr )
		return 0;
	editPtr->maxChars = maxChars;
	return 1;
}

static int ItemParse_maxCharsGotoNext( itemDef_s *item, int handle )
{
	editFieldDef_s *editPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	editPtr = Item_GetEditFieldDef( item );
	if ( !editPtr )
		return 0;
	editPtr->maxCharsGotoNext = 1;
	return 1;
}

static int ItemParse_maxPaintChars( itemDef_s *item, int handle )
{
	int maxChars;
	editFieldDef_s *editPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	if ( !PC_Int_Parse( handle, &maxChars ) )
		return 0;
	editPtr = Item_GetEditFieldDef( item );
	if ( !editPtr )
		return 0;
	editPtr->maxPaintChars = maxChars;
	return 1;
}

static int ItemParse_dvarFloat( itemDef_s *item, int handle )
{
	editFieldDef_s *editPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	editPtr = Item_GetEditFieldDef( item );
	if ( !editPtr )
		return 0;
	if ( !PC_String_Parse( handle, &item->dvar ) ||
		!PC_Float_Parse( handle, &editPtr->defVal ) ||
		!PC_Float_Parse( handle, &editPtr->minVal ) ||
		!PC_Float_Parse( handle, &editPtr->maxVal ) )
		return 0;
	return 1;
}

/*
=============
ItemParse_dvarStrList
=============
*/
static int ItemParse_dvarStrList( itemDef_s *item, int handle )
{
	pc_token_t token;
	multiDef_s *multiPtr;
	int pass;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data || item->type != ITEM_TYPE_MULTI )
		return 0;
	multiPtr = Item_GetMultiDef( item );
#line 2082
	sanityCheck( multiPtr );
	multiPtr->count = 0;
	multiPtr->strDef = 1;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] != '{' )
		return 0;

	pass = 0;
	while ( 1 )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
		{
			PC_SourceError( handle, "end of file inside menu item\n" );
			return 0;
		}
		if ( token.string[0] == '}' )
			return 1;
		if ( token.string[0] == ',' || token.string[0] == ';' )
			continue;
		if ( pass == 0 )
		{
			multiPtr->dvarList[multiPtr->count] = String_Alloc( token.string );
			pass = 1;
		}
		else
		{
			multiPtr->dvarStr[multiPtr->count] = String_Alloc( token.string );
			pass = 0;
			multiPtr->count++;
			if ( multiPtr->count >= MAX_MULTI_DVARS )
				return 0;
		}
	}
}

/*
=============
ItemParse_dvarFloatList
=============
*/
static int ItemParse_dvarFloatList( itemDef_s *item, int handle )
{
	pc_token_t token;
	multiDef_s *multiPtr;

	Item_InitTypeData( item, handle );
	if ( !item->typeData.data )
		return 0;
	if ( item->type != ITEM_TYPE_MULTI )
		return 0;
	multiPtr = Item_GetMultiDef( item );
#line 2143
	sanityCheck( multiPtr );
	multiPtr->count = 0;
	multiPtr->strDef = 0;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] != '{' )
		return 0;

	while ( 1 )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
		{
			PC_SourceError( handle, "end of file inside menu item\n" );
			return 0;
		}
		if ( token.string[0] == '}' )
			return 1;
		if ( token.string[0] == ',' || token.string[0] == ';' )
			continue;
		multiPtr->dvarList[multiPtr->count] = String_Alloc( token.string );
		if ( !PC_Float_Parse( handle, &multiPtr->dvarValue[multiPtr->count] ) )
			return 0;
		multiPtr->count++;
		if ( multiPtr->count >= MAX_MULTI_DVARS )
			return 0;
	}
}

static int ItemParse_dvarEnumList( itemDef_s *item, int handle )
{
	Item_InitTypeData( item, handle );
	if ( item->type != ITEM_TYPE_DVARENUM )
		return 0;
	if ( item->typeData.enumDvarName )
	{
		PC_SourceError( handle, "enumDvarList already given" );
		return 0;
	}
	return PC_String_Parse( handle, &item->typeData.enumDvarName );
}

static int ItemParse_ownerdrawFlag( itemDef_s *item, int handle )
{
	int flag;

	if ( !PC_Int_Parse( handle, &flag ) )
		return 0;
	item->window.ownerDrawFlags |= flag;
	return 1;
}

static int ItemParse_enableDvar( itemDef_s *item, int handle )
{
	if ( PC_Script_Parse( handle, &item->enableDvar ) )
	{
		item->dvarFlags |= ITEM_DVAR_ENABLE;
		return 1;
	}
	return 0;
}

static int ItemParse_disableDvar( itemDef_s *item, int handle )
{
	if ( PC_Script_Parse( handle, &item->enableDvar ) )
	{
		item->dvarFlags |= ITEM_DVAR_DISABLE;
		return 1;
	}
	return 0;
}

static int ItemParse_showDvar( itemDef_s *item, int handle )
{
	if ( PC_Script_Parse( handle, &item->enableDvar ) )
	{
		item->dvarFlags |= ITEM_DVAR_SHOW;
		return 1;
	}
	return 0;
}

static int ItemParse_hideDvar( itemDef_s *item, int handle )
{
	if ( PC_Script_Parse( handle, &item->enableDvar ) )
	{
		item->dvarFlags |= ITEM_DVAR_HIDE;
		return 1;
	}
	return 0;
}

static int ItemParse_focusDvar( itemDef_s *item, int handle )
{
	if ( PC_Script_Parse( handle, &item->enableDvar ) )
	{
		item->dvarFlags |= ITEM_DVAR_FOCUS;
		return 1;
	}
	return 0;
}

static int ItemParse_execKey( itemDef_s *item, int handle )
{
	pc_token_t token;
	const char *action;
	ItemKeyHandler *handler;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( !PC_Script_Parse( handle, &action ) )
		return 0;
	handler = (ItemKeyHandler *)UI_Alloc( sizeof( ItemKeyHandler ), 4 );
	handler->key = (unsigned char)token.string[0];
	handler->action = action;
	handler->next = item->onKey;
	item->onKey = handler;
	return 1;
}

static int ItemParse_execKeyInt( itemDef_s *item, int handle )
{
	int key;
	const char *action;
	ItemKeyHandler *handler;

	if ( !PC_Int_Parse( handle, &key ) )
		return 0;
	if ( !PC_Script_Parse( handle, &action ) )
		return 0;
	handler = (ItemKeyHandler *)UI_Alloc( sizeof( ItemKeyHandler ), 4 );
	handler->key = key;
	handler->action = action;
	handler->next = item->onKey;
	item->onKey = handler;
	return 1;
}

/*
=============
ItemParse_exp
=============
*/
static int ItemParse_exp( itemDef_s *item, int handle )
{
	const char *tempStr;

	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	if ( !I_stricmp( tempStr, "visible" ) )
	{
		Window_SetDynamicFlags( 0, &item->window, item->window.dynamicFlags[0] | WINDOW_VISIBLE );
		item->visibleExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
		if ( Expression_Read( handle, &item->visibleExp, MAX_EXPRESSION_TOKENS ) )
			return 1;
	}
	else if ( !I_stricmp( tempStr, "text" ) )
	{
		item->textExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
		if ( Expression_Read( handle, &item->textExp, MAX_EXPRESSION_TOKENS ) )
			return 1;
	}
	else if ( !I_stricmp( tempStr, "material" ) )
	{
		item->materialExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
		if ( Expression_Read( handle, &item->materialExp, MAX_EXPRESSION_TOKENS ) )
			return 1;
	}
	else if ( !I_stricmp( tempStr, "rect" ) )
	{
		if ( !PC_String_Parse( handle, &tempStr ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: line ended early after \"exp rect\"\n" );
			return 0;
		}
		if ( !I_stricmp( tempStr, "X" ) )
		{
			item->rectXExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &item->rectXExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		else if ( !I_stricmp( tempStr, "Y" ) )
		{
			item->rectYExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &item->rectYExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		if ( !I_stricmp( tempStr, "W" ) )
		{
			item->rectWExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &item->rectWExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		else if ( !I_stricmp( tempStr, "H" ) )
		{
			item->rectHExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &item->rectHExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		else
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: Expected 'X', 'Y', 'W', or 'H' after \"exp rect\" but found \"%s\"\n", tempStr );
		}
	}
	else if ( !I_stricmp( tempStr, "forecolor" ) )
	{
		if ( !PC_String_Parse( handle, &tempStr ) )
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: line ended early after \"exp forecolor\"\n" );
			return 0;
		}
		if ( !I_stricmp( tempStr, "A" ) )
		{
			item->forecolorAExp.entries = (expressionEntry **)Z_MallocInternal( MAX_EXPRESSION_TOKENS * sizeof( expressionEntry ) );
			if ( Expression_Read( handle, &item->forecolorAExp, MAX_EXPRESSION_TOKENS ) )
				return 1;
		}
		else
		{
			Com_PrintError( UI_CON_CHANNEL_SYSTEM, "ERROR: Expected 'A' after \"exp forecolor\" but found \"%s\"\n", tempStr );
		}
	}
	return 0;
}

static int ItemParse_gameMsgWindowIndex( itemDef_s *item, int handle )
{
#line 2406
	assert( item );
	return PC_Int_Parse( handle, &item->gameMsgWindowIndex );
}

static int ItemParse_gameMsgWindowMode( itemDef_s *item, int handle )
{
#line 2413
	assert( item );
	return PC_Int_Parse( handle, &item->gameMsgWindowMode );
}

static int ItemParse_selectBorder( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	return PC_Color_Parse( handle, &listPtr->selectBorder );
}

static int ItemParse_disableColor( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	return PC_Color_Parse( handle, &listPtr->disableColor );
}

static int ItemParse_selectIcon( itemDef_s *item, int handle )
{
	listBoxDef_s *listPtr;
	const char *tempStr;
	char name[MAX_QPATH];

	Item_InitTypeData( item, handle );
	listPtr = Item_GetListBoxDef( item );
	if ( !listPtr )
		return 0;
	if ( !PC_String_Parse( handle, &tempStr ) )
		return 0;
	I_strncpyz( name, tempStr, sizeof( name ) );
	I_strlwr( name );
	listPtr->selectIcon = Material_RegisterHandle( name, item->imageTrack );
	return 1;
}

static int MenuParse_itemDef( menuDef_t *menu, int handle );

static const MenuKeywordHashEntry menuParseKeywords[] =
{
	{ "name", MenuParse_name },
	{ "fullscreen", MenuParse_fullscreen },
	{ "rect", MenuParse_rect },
	{ "style", MenuParse_style },
	{ "visible", MenuParse_visible },
	{ "onOpen", MenuParse_onOpen },
	{ "onClose", MenuParse_onClose },
	{ "onESC", MenuParse_onESC },
	{ "border", MenuParse_border },
	{ "borderSize", MenuParse_borderSize },
	{ "backcolor", MenuParse_backcolor },
	{ "forecolor", MenuParse_forecolor },
	{ "bordercolor", MenuParse_bordercolor },
	{ "focuscolor", MenuParse_focuscolor },
	{ "disablecolor", MenuParse_disablecolor },
	{ "outlinecolor", MenuParse_outlinecolor },
	{ "background", MenuParse_background },
	{ "ownerdraw", MenuParse_ownerdraw },
	{ "ownerdrawFlag", MenuParse_ownerdrawFlag },
	{ "outOfBoundsClick", MenuParse_outOfBounds },
	{ "soundLoop", MenuParse_soundLoop },
	{ "itemDef", MenuParse_itemDef },
	{ "exp", MenuParse_exp },
	{ "popup", MenuParse_popup },
	{ "fadeClamp", MenuParse_fadeClamp },
	{ "fadeCycle", MenuParse_fadeCycle },
	{ "fadeAmount", MenuParse_fadeAmount },
	{ "fadeInAmount", MenuParse_fadeInAmount },
	{ "execKey", MenuParse_execKey },
	{ "execKeyInt", MenuParse_execKeyInt },
	{ "blurWorld", MenuParse_blurWorld },
	{ "legacySplitScreenScale", MenuParse_legacySplitScreenScale },
	{ "hiddenDuringScope", MenuParse_hiddenDuringScope },
	{ "hiddenDuringFlashbang", MenuParse_hiddenDuringFlashbang },
	{ "hiddenDuringUI", MenuParse_hiddenDuringUI },
	{ "allowedBinding", MenuParse_allowedBinding }
};

static const ItemKeywordHashEntry itemParseKeywords[] =
{
	{ "name", ItemParse_name },
	{ "text", ItemParse_text },
	{ "textfile", ItemParse_textfile },
	{ "textsavegame", ItemParse_textsavegame },
	{ "textcinematicsubtitle", ItemParse_textcinematicsubtitle },
	{ "group", ItemParse_group },
	{ "rect", ItemParse_rect },
	{ "origin", ItemParse_origin },
	{ "style", ItemParse_style },
	{ "decoration", ItemParse_decoration },
	{ "notselectable", ItemParse_notselectable },
	{ "noscrollbars", ItemParse_noscrollbars },
	{ "usepaging", ItemParse_usepaging },
	{ "autowrapped", ItemParse_autowrapped },
	{ "horizontalscroll", ItemParse_horizontalscroll },
	{ "type", ItemParse_type },
	{ "elementwidth", ItemParse_elementwidth },
	{ "elementheight", ItemParse_elementheight },
	{ "feeder", ItemParse_feeder },
	{ "elementtype", ItemParse_elementtype },
	{ "columns", ItemParse_columns },
	{ "border", ItemParse_border },
	{ "bordersize", ItemParse_bordersize },
	{ "visible", ItemParse_visible },
	{ "ownerdraw", ItemParse_ownerdraw },
	{ "align", ItemParse_align },
	{ "textalign", ItemParse_textalign },
	{ "textalignx", ItemParse_textalignx },
	{ "textaligny", ItemParse_textaligny },
	{ "textscale", ItemParse_textscale },
	{ "textstyle", ItemParse_textstyle },
	{ "textfont", ItemParse_textfont },
	{ "backcolor", ItemParse_backcolor },
	{ "forecolor", ItemParse_forecolor },
	{ "bordercolor", ItemParse_bordercolor },
	{ "outlinecolor", ItemParse_outlinecolor },
	{ "background", ItemParse_background },
	{ "onFocus", ItemParse_onFocus },
	{ "leaveFocus", ItemParse_leaveFocus },
	{ "mouseEnter", ItemParse_mouseEnter },
	{ "mouseExit", ItemParse_mouseExit },
	{ "mouseEnterText", ItemParse_mouseEnterText },
	{ "mouseExitText", ItemParse_mouseExitText },
	{ "action", ItemParse_action },
	{ "accept", ItemParse_accept },
	{ "special", ItemParse_special },
	{ "dvar", ItemParse_dvar },
	{ "maxChars", ItemParse_maxChars },
	{ "maxCharsGotoNext", ItemParse_maxCharsGotoNext },
	{ "maxPaintChars", ItemParse_maxPaintChars },
	{ "focusSound", ItemParse_focusSound },
	{ "dvarFloat", ItemParse_dvarFloat },
	{ "dvarStrList", ItemParse_dvarStrList },
	{ "dvarFloatList", ItemParse_dvarFloatList },
	{ "dvarEnumList", ItemParse_dvarEnumList },
	{ "ownerdrawFlag", ItemParse_ownerdrawFlag },
	{ "enableDvar", ItemParse_enableDvar },
	{ "dvarTest", ItemParse_dvarTest },
	{ "disableDvar", ItemParse_disableDvar },
	{ "showDvar", ItemParse_showDvar },
	{ "hideDvar", ItemParse_hideDvar },
	{ "focusDvar", ItemParse_focusDvar },
	{ "doubleclick", ItemParse_doubleclick },
	{ "execKey", ItemParse_execKey },
	{ "execKeyInt", ItemParse_execKeyInt },
	{ "exp", ItemParse_exp },
	{ "gamemsgwindowindex", ItemParse_gameMsgWindowIndex },
	{ "gamemsgwindowmode", ItemParse_gameMsgWindowMode },
	{ "selectBorder", ItemParse_selectBorder },
	{ "disablecolor", ItemParse_disableColor },
	{ "selectIcon", ItemParse_selectIcon }
};

/*
=============
Asset_Parse
=============
*/
static int Asset_Parse( int handle )
{
	pc_token_t token;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( I_stricmp( token.string, "{" ) != 0 )
		return 0;

	while ( 1 )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
			return 0;

		if ( I_stricmp( token.string, ";" ) == 0 )
			continue;

		if ( I_stricmp( token.string, "}" ) == 0 )
			return 1;

		if ( I_stricmp( token.string, "fadeClamp" ) == 0 )
		{
			if ( !PC_Float_Parse( handle, &loadMenusGlob.fadeClamp ) )
				return 0;
		}
		else if ( I_stricmp( token.string, "fadeCycle" ) == 0 )
		{
			if ( !PC_Int_Parse( handle, &loadMenusGlob.fadeCycle ) )
				return 0;
		}
		else if ( I_stricmp( token.string, "fadeAmount" ) == 0 )
		{
			if ( !PC_Float_Parse( handle, &loadMenusGlob.fadeAmount ) )
				return 0;
		}
		else if ( I_stricmp( token.string, "fadeInAmount" ) == 0 )
		{
			if ( !PC_Float_Parse( handle, &loadMenusGlob.fadeInAmount ) )
				return 0;
		}
		else
		{
			PC_SourceError( handle, "Unknown token %s in assetGlobalDef.  Valid commands are 'fadeClamp', 'fadeCycle', 'fadeAmount', and 'fadeInAmount'\n", token.string );
		}
	}
}

/*
=============
Item_Parse
=============
*/
static int Item_Parse( int handle, itemDef_s *item )
{
	pc_token_t token;
	const ItemKeywordHashEntry *h;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] != '{' )
		return 0;

	while ( 1 )
	{
		if ( !PC_ReadTokenHandle( handle, &token ) )
		{
			PC_SourceError( handle, "end of file inside menu item\n" );
			return 0;
		}
		if ( token.string[0] == '}' )
			return 1;
		if ( token.string[0] == ';' )
			continue;

		h = KeywordHash_Find( itemParseKeywordHash, token.string );
		if ( !h )
		{
			PC_SourceError( handle, "unknown menu item keyword %s", token.string );
			continue;
		}
		if ( !h->func( item, handle ) )
		{
			PC_SourceError( handle, "couldn't parse menu item keyword %s", token.string );
			return 0;
		}
	}
}

static void Item_Init( itemDef_s *item, int imageTrack )
{
	memset( item, 0, sizeof( itemDef_s ) );
	item->textscale = 0.55f;
	item->imageTrack = imageTrack;
	Window_Init( &item->window );
}

/*
=============
MenuParse_itemDef
=============
*/
static int MenuParse_itemDef( menuDef_t *menu, int handle )
{
	if ( menu->itemCount < MAX_MENUITEMS )
	{
		itemDef_s *item = (itemDef_s *)UI_Alloc( sizeof( itemDef_s ), 4 );
		Item_Init( item, menu->imageTrack );

		if ( !Item_Parse( handle, item ) )
		{
			Menu_FreeItemMemory( item );
			return 0;
		}

		if ( item->type == ITEM_TYPE_LISTBOX )
		{
			item->cursorPos[0] = 0;
			listBoxDef_s *listPtr = Item_GetListBoxDef( item );
			if ( listPtr )
			{
				listPtr->startPos[0] = 0;
				listPtr->endPos[0] = 0;
			}
		}

		item->parent = menu;
		menu->items[menu->itemCount] = item;
		menu->itemCount++;
	}
	return 1;
}

void Menu_SetupKeywordHash( void )
{
	int i;

	KeywordHash_Validate( menuParseKeywords, ARRAY_COUNT( menuParseKeywords ) );
	memset( menuParseKeywordHash, 0, sizeof( menuParseKeywordHash ) );
	for ( i = 0; i < ARRAY_COUNT( menuParseKeywords ); i++ )
		KeywordHash_Add( menuParseKeywordHash, &menuParseKeywords[i] );
}

void Item_SetupKeywordHash( void )
{
	int i;

	KeywordHash_Validate( itemParseKeywords, ARRAY_COUNT( itemParseKeywords ) );
	memset( itemParseKeywordHash, 0, sizeof( itemParseKeywordHash ) );
	for ( i = 0; i < ARRAY_COUNT( itemParseKeywords ); i++ )
		KeywordHash_Add( itemParseKeywordHash, &itemParseKeywords[i] );
}

/*
=============
Menu_Parse
=============
*/
static int Menu_Parse( int handle, menuDef_t *menu )
{
	pc_token_t token;
	const MenuKeywordHashEntry *h;

	if ( !PC_ReadTokenHandle( handle, &token ) )
		return 0;
	if ( token.string[0] != '{' )
		return 0;

	while ( 1 )
	{
		memset( &token, 0, sizeof( token ) );
		if ( !PC_ReadTokenHandle( handle, &token ) )
		{
			PC_SourceError( handle, "end of file inside menu\n" );
			return 0;
		}
		if ( token.string[0] == '}' )
			return 1;
		if ( token.string[0] == ';' )
			continue;

		h = KeywordHash_Find( menuParseKeywordHash, token.string );
		if ( !h )
		{
			PC_SourceError( handle, "unknown menu keyword %s", token.string );
			continue;
		}
		if ( !h->func( menu, handle ) )
		{
			PC_SourceError( handle, "couldn't parse menu keyword %s", token.string );
			return 0;
		}
	}
}

/*
=============
Menu_PostParse
=============
*/
static void Menu_PostParse( menuDef_t *menu )
{
#line 2653
	assert( menu );
	int size = menu->itemCount * sizeof( itemDef_s * );
	menu->items = (itemDef_s **)UI_Alloc( size, 4 );
	memcpy( menu->items, loadMenusGlob.items, size );
	if ( menu->fullScreen )
	{
		menu->window.rect.x = 0.0f;
		menu->window.rect.y = 0.0f;
		menu->window.rect.w = 640.0f;
		menu->window.rect.h = 480.0f;
	}
	Menu_UpdatePosition( 0, menu );
}

/*
=============
Menu_New
=============
*/
static bool Menu_New( int handle, int imageTrack )
{
	menuDef_t *menu;
	char filename[1024];
	int line;

	menu = (menuDef_t *)UI_Alloc( sizeof( menuDef_t ), 4 );
	Menu_Init( menu, imageTrack );
	if ( !Menu_Parse( handle, menu ) )
	{
		Menu_FreeMemory( menu );
		return false;
	}
	if ( !menu->window.name )
	{
		PC_SourceError( handle, "menu has no name" );
		Menu_FreeMemory( menu );
		return false;
	}
	Menu_PostParse( menu );
	if ( !PC_SourceFileAndLine( handle, filename, &line ) )
	{
		filename[0] = '\0';
		line = 0;
	}
	menu = UI_RegisterMenu( menu, filename, line );
	if ( loadMenusGlob.menuList.menuCount >= MAX_MENUDEFS )
		Com_Error( ERR_DROP, "Menu_New: EXE_ERR_OUT_OF_MEMORY" );
	loadMenusGlob.menuList.menus[loadMenusGlob.menuList.menuCount++] = menu;
	return true;
}

/*
=============
UI_ParseMenuInternal
=============
*/
static bool UI_ParseMenuInternal( const char *menuFile, int imageTrack )
{
	pc_token_t token;
	int handle;
	const char *builtinDefines[2] = { "PC", NULL };

	Com_Printf( UI_CON_CHANNEL_UI, "\tLoading '%s'...\n", menuFile );
	handle = PC_LoadSourceHandle( menuFile, builtinDefines );
	if ( !handle )
	{
		Com_PrintError( UI_CON_CHANNEL_UI, "Couldn't find menu file '%s'\n", menuFile );
		return false;
	}

	while ( PC_ReadTokenHandle( handle, &token ) )
	{
		if ( !I_stricmp( token.string, "}" ) || !I_stricmp( token.string, "{" ) )
			continue;
		if ( !I_stricmp( token.string, "assetGlobalDef" ) )
		{
			if ( !Asset_Parse( handle ) )
				break;
		}
		else if ( !I_stricmp( token.string, "menudef" ) )
		{
			if ( !Menu_New( handle, imageTrack ) )
				break;
		}
		else
		{
			PC_SourceError( handle, "Unknown token %s in menu file.  Expected \"menudef\" or \"assetglobaldef\".\n", token.string );
		}
	}

	PC_FreeSourceHandle( handle );
	return true;
}

/*
=============
UI_LoadMenu_LoadObj
=============
*/
static MenuList *UI_LoadMenu_LoadObj( const char *menuFile, int imageTrack )
{
	memset( &loadMenusGlob, 0, sizeof( loadMenusGlob ) );
	loadMenusGlob.menuList.menus = (menuDef_t **)UI_Alloc( MAX_MENUDEFS * sizeof( menuDef_t * ), 4 );

	if ( !UI_ParseMenuInternal( menuFile, imageTrack ) )
	{
		Com_PrintWarning( UI_CON_CHANNEL_UI, "WARNING: menu file not found: %s\n", menuFile );
		if ( !UI_ParseMenuInternal( "ui/default.menu", imageTrack ) )
			Com_Error( ERR_DROP, "default.menu file not found. This is a default menu that you should have.\n" );
	}

	loadMenusGlob.menuList.name = (char *)UI_Alloc( strlen( menuFile ) + 1, 1 );
	strcpy( (char *)loadMenusGlob.menuList.name, menuFile );
	I_strlwr( (char *)loadMenusGlob.menuList.name );
	return &loadMenusGlob.menuList;
}

MenuList *UI_LoadMenu( const char *menuFile, int imageTrack )
{
	return UI_LoadMenu_LoadObj( menuFile, imageTrack );
}

static int Load_Menu( const char **p, int imageTrack )
{
	const char *token;

	token = Com_Parse( p );
	if ( token[0] != '{' )
		return 0;

	while ( 1 )
	{
		token = Com_Parse( p );
		if ( I_stricmp( token, "}" ) == 0 )
			return 1;
		if ( !token || token[0] == '\0' )
			return 0;
		UI_ParseMenuInternal( token, imageTrack );
	}
}

/*
=============
UI_LoadMenus_LoadObj
=============
*/
static MenuList *UI_LoadMenus_LoadObj( const char *menuFile, int imageTrack )
{
	const char *token;
	const char *p;
	int len;
	int f;

	memset( &loadMenusGlob, 0, sizeof( loadMenusGlob ) );
	loadMenusGlob.menuList.menus = (menuDef_t **)UI_Alloc( MAX_MENUDEFS * sizeof( menuDef_t * ), 4 );

	len = FS_FOpenFileByMode( menuFile, &f, FS_READ );
	if ( !f )
	{
		Com_Printf( UI_CON_CHANNEL_UI, "^3WARNING: menu file not found: %s\n", menuFile );
		len = FS_FOpenFileByMode( "ui/default.menu", &f, FS_READ );
		if ( !f )
			Com_Error( ERR_DROP, "default.menu file not found. This is a default menu that you should have.\n" );
	}

	if ( len >= (int)sizeof( menuBuf ) )
	{
		FS_FCloseFile( f );
		Com_Error( ERR_DROP, "^1menu file too large: %s is %i, max allowed is %i", menuFile, len, sizeof( menuBuf ) );
	}

	FS_Read( menuBuf, len, f );
	menuBuf[len] = '\0';
	FS_FCloseFile( f );

	Com_Compress( menuBuf );
	p = menuBuf;

	Com_BeginParseSession( menuFile );
	while ( 1 )
	{
		token = Com_Parse( &p );
		if ( !token || token[0] == '\0' || token[0] == '}' )
			break;
		if ( I_stricmp( token, "}" ) == 0 )
			break;
		if ( I_stricmp( token, "loadmenu" ) == 0 )
		{
			if ( !Load_Menu( &p, imageTrack ) )
				break;
		}
	}
	Com_EndParseSession();

	loadMenusGlob.menuList.name = (char *)UI_Alloc( strlen( menuFile ) + 1, 1 );
	strcpy( (char *)loadMenusGlob.menuList.name, menuFile );
	I_strlwr( (char *)loadMenusGlob.menuList.name );
	return &loadMenusGlob.menuList;
}

MenuList *UI_LoadMenus( const char *menuFile, int imageTrack )
{
	return UI_LoadMenus_LoadObj( menuFile, imageTrack );
}
