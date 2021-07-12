using namespace System;

#include "FunClass.h"

namespace TopoGraphicxGIS
{
	namespace Forms
	{

		FunClass::FunClass()
		{
			_idx = 0;
			_functon = nullptr;
			_value = 0.0;
		}

		FunClass::FunClass(String ^function, int index)
		{
			_idx = index;
			_functon = function;
			_value = 0.0;
		}

		FunClass::FunClass(String ^function, int index, int posInExp)
		{
			_idx = index;
			_functon = function;
			_value = 0.0;
			_posInExpr = posInExp;
		}

		FunClass::FunClass(String ^function, int index, int posInExp, int tokVal)
		{
			_idx = index;
			_functon = function;
			_value = 0.0;
			_posInExpr = posInExp;
			_funTok = tokVal;
		}

		void FunClass::FunctionName::set(String ^value)
		{
			_functon = value;
		}

		String ^FunClass::FunctionName::get()
		{
			return _functon;
		}

		void FunClass::Index::set(int value)
		{
			_idx = value;
		}

		int FunClass::Index::get()
		{
			return _idx;
		}

		void FunClass::PriorityLevel::set(int value)
		{
			_priorityLevel = value;
		}

		int FunClass::PriorityLevel::get()
		{
			return _priorityLevel;
		}

		void FunClass::PreviousArgument::set(String ^value)
		{
			_preArg = value;
		}

		String ^FunClass::PreviousArgument::get()
		{
			return _preArg;
		}

		void FunClass::NextArgument::set(String ^value)
		{
			_nextArg = value;
		}

		String ^FunClass::NextArgument::get()
		{
			return _nextArg;
		}

		void FunClass::Value::set(double value)
		{
			_value = value;
		}

		double FunClass::Value::get()
		{
			return _value;
		}

		void FunClass::PositionInExpression::set(int value)
		{
			_posInExpr = value;
		}

		int FunClass::PositionInExpression::get()
		{
			return _posInExpr;
		}

		void FunClass::TokenVal::set(int value)
		{
			_funTok = value;
		}

		int FunClass::TokenVal::get()
		{
			return _funTok;
		}

		void FunClass::NoOfArg::set(int value)
		{
			_noOfArg = value;
		}

		int FunClass::NoOfArg::get()
		{
			return _noOfArg;
		}
	}
}
