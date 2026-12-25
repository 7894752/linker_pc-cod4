/*
===========================================================================
linker_pc (Call of Duty 4) - source reconstruction
===========================================================================
*/

#ifndef EVAL_H
#define EVAL_H

enum EvalOperatorType
{
	EVAL_OP_LPAREN = 0,
	EVAL_OP_RPAREN = 1,
	EVAL_OP_COLON = 2,
	EVAL_OP_QUESTION = 3,
	EVAL_OP_PLUS = 4,
	EVAL_OP_MINUS = 5,
	EVAL_OP_UNARY_PLUS = 6,
	EVAL_OP_UNARY_MINUS = 7,
	EVAL_OP_MULTIPLY = 8,
	EVAL_OP_DIVIDE = 9,
	EVAL_OP_MODULUS = 10,
	EVAL_OP_LSHIFT = 11,
	EVAL_OP_RSHIFT = 12,
	EVAL_OP_BITWISE_NOT = 13,
	EVAL_OP_BITWISE_AND = 14,
	EVAL_OP_BITWISE_OR = 15,
	EVAL_OP_BITWISE_XOR = 16,
	EVAL_OP_LOGICAL_NOT = 17,
	EVAL_OP_LOGICAL_AND = 18,
	EVAL_OP_LOGICAL_OR = 19,
	EVAL_OP_EQUALS = 20,
	EVAL_OP_NOT_EQUAL = 21,
	EVAL_OP_LESS = 22,
	EVAL_OP_LESS_EQUAL = 23,
	EVAL_OP_GREATER = 24,
	EVAL_OP_GREATER_EQUAL = 25,
	EVAL_OP_COUNT = 26
};

enum EvalValueType
{
	EVAL_VALUE_DOUBLE = 0,
	EVAL_VALUE_INT = 1,
	EVAL_VALUE_STRING = 2
};

struct EvalValue
{
	EvalValueType type;
	union
	{
		double d;
		int i;
		char *s;
	} u;
};

struct Eval
{
	EvalOperatorType opStack[1024];
	EvalValue valStack[1024];
	int opStackPos;
	int valStackPos;
	int parenCount;
	bool pushedOp;
};

bool Eval_AnyMissingOperands( const Eval *eval );
bool Eval_PushOperator( Eval *eval, EvalOperatorType op );
bool Eval_PushInteger( Eval *eval, int value );
bool Eval_PushNumber( Eval *eval, double value );
EvalValue Eval_Solve( Eval *eval );
bool Eval_OperatorForToken( const char *text, EvalOperatorType *op );

#endif
