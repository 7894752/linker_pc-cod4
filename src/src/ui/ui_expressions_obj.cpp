/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#include "../universal/q_shared.h"
#include "../universal/assertive.h"
#include "../universal/com_memory.h"
#include "../botlib/l_script.h"
#include "../botlib/l_precomp.h"
#include "ui_expressions.h"

#define NUM_OPERAND_STRINGS 4

static int currentTempOperand;
static char tempOperandStrings[NUM_OPERAND_STRINGS][256];

const char *g_expOperatorNames[NUM_OPERATORS] =
{
	"NOOP",
	")",
	"*",
	"/",
	"%",
	"+",
	"-",
	"!",
	"<",
	"<=",
	">",
	">=",
	"==",
	"!=",
	"&&",
	"||",
	"(",
	",",
	"&",
	"|",
	"~",
	"<<",
	">>",
	"sin",
	"cos",
	"min",
	"max",
	"milliseconds",
	"dvarint",
	"dvarbool",
	"dvarfloat",
	"dvarstring",
	"stat",
	"ui_active",
	"flashbanged",
	"scoped",
	"scoreboard_visible",
	"inkillcam",
	"player",
	"selecting_location",
	"team",
	"otherteam",
	"marinesfield",
	"opforfield",
	"menuisopen",
	"writingdata",
	"inlobby",
	"inprivateparty",
	"privatepartyhost",
	"privatepartyhostinlobby",
	"aloneinparty",
	"adsjavelin",
	"weaplockblink",
	"weapattacktop",
	"weapattackdirect",
	"secondsastime",
	"tablelookup",
	"locstring",
	"localvarint",
	"localvarbool",
	"localvarfloat",
	"localvarstring",
	"timeleft",
	"secondsascountdown",
	"gamemsgwndactive",
	"int",
	"string",
	"float",
	"gametypename",
	"gametype",
	"gametypedescription",
	"scoreatrank",
	"friendsonline",
	"spectatingclient",
	"statrangeanybitsset",
	"keybinding",
	"actionslotusable",
	"hudfade",
	"maxrecommendedplayers",
	"acceptinginvite",
	"isintermission"
};

/*
=================
GetOperandAsString
=================
*/
const char *GetOperandAsString( Operand operand )
{
	char *buf;

#line 106
	bcassert( currentTempOperand, NUM_OPERAND_STRINGS );
	buf = tempOperandStrings[currentTempOperand];
	currentTempOperand = ( currentTempOperand + 1 ) % NUM_OPERAND_STRINGS;

	if ( operand.dataType == VAL_STRING )
	{
		Com_sprintf( buf, 256, "%s", operand.internals.string );
		return buf;
	}
	if ( operand.dataType == VAL_INT )
	{
		Com_sprintf( buf, 256, "%i", operand.internals.intVal );
		return buf;
	}
	if ( operand.dataType == VAL_FLOAT )
	{
		Com_sprintf( buf, 256, "%f", operand.internals.floatVal );
	}
	return buf;
}

/*
=================
AddIntToStatement
=================
*/
static inline void AddIntToStatement( statement_s *statement, int val )
{
	expressionEntry *entry;

	entry = (expressionEntry *)Z_MallocInternal( sizeof( expressionEntry ) );
	entry->type = EET_OPERAND;
	entry->data.operand.dataType = VAL_INT;
	entry->data.operand.internals.intVal = val;
	statement->entries[statement->numEntries++] = entry;
}

/*
=================
AddFloatToStatement
=================
*/
static inline void AddFloatToStatement( statement_s *statement, float val )
{
	expressionEntry *entry;

	entry = (expressionEntry *)Z_MallocInternal( sizeof( expressionEntry ) );
	entry->type = EET_OPERAND;
	entry->data.operand.dataType = VAL_FLOAT;
	entry->data.operand.internals.floatVal = val;
	statement->entries[statement->numEntries++] = entry;
}

/*
=================
AddOpToStatement
=================
*/
static inline void AddOpToStatement( statement_s *statement, operationEnum op )
{
	expressionEntry *entry;

	entry = (expressionEntry *)Z_MallocInternal( sizeof( expressionEntry ) );
	entry->type = EET_OPERATOR;
	entry->data.op = op;
	statement->entries[statement->numEntries++] = entry;
}

/*
=================
AddStringToStatement
=================
*/
static void AddStringToStatement( statement_s *statement, const char *str )
{
	expressionEntry *entry;
	char *copy;

	entry = (expressionEntry *)Z_MallocInternal( sizeof( expressionEntry ) );
	entry->type = EET_OPERAND;
	entry->data.operand.dataType = VAL_STRING;
	copy = (char *)Z_MallocInternal( strlen( str ) + 1 );
	entry->data.operand.internals.string = copy;
	I_strncpyz( copy, str, strlen( str ) + 1 );
	statement->entries[statement->numEntries++] = entry;
}

/*
=================
Expression_Free
=================
*/
void Expression_Free( statement_s *statement )
{
	int i;
	expressionEntry *entry;

	if ( !statement->numEntries )
		return;

	for ( i = 0; i < statement->numEntries; ++i )
	{
		entry = statement->entries[i];
		if ( entry->type == EET_OPERAND && entry->data.operand.dataType == VAL_STRING )
			Z_FreeInternal( (void *)entry->data.operand.internals.string );
		Z_FreeInternal( entry );
		statement->entries[i] = NULL;
	}

	Z_FreeInternal( statement->entries );
	statement->entries = NULL;
	statement->numEntries = 0;
}

/*
=================
Expression_ReadInternal
=================
*/
static bool Expression_ReadInternal( int handle, statement_s *statement, int maxTokens )
{
	pc_token_s token;
	int parenDepth;
	int i;
	operationEnum op;

	parenDepth = 0;
	while ( PC_ReadTokenHandle( handle, &token ) )
	{
		if ( !I_stricmp( token.string, ";" ) )
			return true;

		if ( statement->numEntries == maxTokens )
		{
			Com_PrintError( 16, "Need to increment MAX_TOKENS_PER_STATEMENT - this statement has more than %i tokens\n", maxTokens );
			Expression_Free( statement );
			return false;
		}

		op = OP_NOOP;
		if ( token.type != TT_STRING )
		{
			for ( i = 0; i < NUM_OPERATORS; ++i )
			{
				if ( !I_stricmp( g_expOperatorNames[i], token.string ) )
				{
					op = (operationEnum)i;
					break;
				}
			}
		}

		if ( op != OP_NOOP )
		{
			if ( op == OP_LEFTPAREN )
			{
				++parenDepth;
				if ( statement->numEntries )
				{
					expressionEntry *prev = statement->entries[statement->numEntries - 1];
					switch ( prev->type )
					{
					case EET_OPERATOR:
						if ( prev->data.op == OP_NOT || ( prev->data.op >= OP_FIRSTFUNCTIONCALL && prev->data.op < NUM_OPERATORS ) )
							continue;
						break;
					case EET_OPERAND:
						Com_PrintError( 16, "Probably UI Expression error: %s(...\n", GetOperandAsString( prev->data.operand ) );
						break;
					}
				}
			}
			else if ( op == OP_RIGHTPAREN )
			{
				--parenDepth;
				if ( parenDepth < 0 )
				{
					Com_PrintError( 16, "UI Expression error: Found a right parenthesis that doesn't match any left parenthesis\n" );
					return true;
				}
				if ( parenDepth == 0 )
					return true;
			}

			AddOpToStatement( statement, op );
		}
		else
		{
			switch ( token.type )
			{
			case TT_STRING:
			case TT_NAME:
				AddStringToStatement( statement, token.string );
				break;
			case TT_NUMBER:
				if ( (double)token.intvalue != token.floatvalue )
					AddFloatToStatement( statement, token.floatvalue );
				else
					AddIntToStatement( statement, token.intvalue );
				break;
			default:
				Com_PrintError( 16, "ERROR: Unknown token '%s'\n", token.string );
				Expression_Free( statement );
				return false;
			}
		}
	}

	return true;
}

/*
=================
Expression_Read
=================
*/
bool Expression_Read( int handle, statement_s *statement, int maxTokens )
{
	statement->numEntries = 0;
	return Expression_ReadInternal( handle, statement, maxTokens );
}
