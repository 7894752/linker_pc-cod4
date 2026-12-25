/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef UI_EXPRESSIONS_H
#define UI_EXPRESSIONS_H

enum expDataType
{
	VAL_INT = 0,
	VAL_FLOAT = 1,
	VAL_STRING = 2
};

union operandInternalDataUnion
{
	int intVal;
	float floatVal;
	const char *string;
};

struct Operand
{
	expDataType dataType;
	operandInternalDataUnion internals;
};

enum operationEnum
{
	OP_NOOP = 0,
	OP_RIGHTPAREN = 1,
	OP_MULTIPLY = 2,
	OP_DIVIDE = 3,
	OP_MODULUS = 4,
	OP_ADD = 5,
	OP_SUBTRACT = 6,
	OP_NOT = 7,
	OP_LESSTHAN = 8,
	OP_LESSTHANEQUALTO = 9,
	OP_GREATERTHAN = 10,
	OP_GREATERTHANEQUALTO = 11,
	OP_EQUALS = 12,
	OP_NOTEQUAL = 13,
	OP_AND = 14,
	OP_OR = 15,
	OP_LEFTPAREN = 16,
	OP_COMMA = 17,
	OP_BITWISEAND = 18,
	OP_BITWISEOR = 19,
	OP_BITWISENOT = 20,
	OP_BITSHIFTLEFT = 21,
	OP_BITSHIFTRIGHT = 22,
	OP_SIN = 23,
	OP_FIRSTFUNCTIONCALL = 23,
	OP_COS = 24,
	OP_MIN = 25,
	OP_MAX = 26,
	OP_MILLISECONDS = 27,
	OP_DVARINT = 28,
	OP_DVARBOOL = 29,
	OP_DVARFLOAT = 30,
	OP_DVARSTRING = 31,
	OP_STAT = 32,
	OP_UIACTIVE = 33,
	OP_FLASHBANGED = 34,
	OP_SCOPED = 35,
	OP_SCOREBOARDVISIBLE = 36,
	OP_INKILLCAM = 37,
	OP_PLAYERFIELD = 38,
	OP_SELECTINGLOCATION = 39,
	OP_TEAMFIELD = 40,
	OP_OTHERTEAMFIELD = 41,
	OP_MARINESFIELD = 42,
	OP_OPFORFIELD = 43,
	OP_MENUISOPEN = 44,
	OP_WRITINGDATA = 45,
	OP_INLOBBY = 46,
	OP_INPRIVATEPARTY = 47,
	OP_PRIVATEPARTYHOST = 48,
	OP_PRIVATEPARTYHOSTINLOBBY = 49,
	OP_ALONEINPARTY = 50,
	OP_ADSJAVELIN = 51,
	OP_WEAPLOCKBLINK = 52,
	OP_WEAPATTACKTOP = 53,
	OP_WEAPATTACKDIRECT = 54,
	OP_SECONDSASTIME = 55,
	OP_TABLELOOKUP = 56,
	OP_LOCALIZESTRING = 57,
	OP_LOCALVARINT = 58,
	OP_LOCALVARBOOL = 59,
	OP_LOCALVARFLOAT = 60,
	OP_LOCALVARSTRING = 61,
	OP_TIMELEFT = 62,
	OP_SECONDSASCOUNTDOWN = 63,
	OP_GAMEMSGWNDACTIVE = 64,
	OP_TOINT = 65,
	OP_TOSTRING = 66,
	OP_TOFLOAT = 67,
	OP_GAMETYPENAME = 68,
	OP_GAMETYPE = 69,
	OP_GAMETYPEDESCRIPTION = 70,
	OP_SCORE = 71,
	OP_FRIENDSONLINE = 72,
	OP_FOLLOWING = 73,
	OP_STATRANGEBITSSET = 74,
	OP_KEYBINDING = 75,
	OP_ACTIONSLOTUSABLE = 76,
	OP_HUDFADE = 77,
	OP_MAXPLAYERS = 78,
	OP_ACCEPTINGINVITE = 79,
	OP_ISINTERMISSION = 80,
	NUM_OPERATORS = 81
};

enum entryType_e
{
	EET_OPERATOR = 0,
	EET_OPERAND = 1
};

union entryInternalData
{
	int op;
	Operand operand;
};

struct expressionEntry
{
	int type;
	entryInternalData data;
};

struct statement_s
{
	int numEntries;
	expressionEntry **entries;
};

void Expression_Free( statement_s *statement );
bool Expression_Read( int handle, statement_s *statement, int maxTokens );

#endif
