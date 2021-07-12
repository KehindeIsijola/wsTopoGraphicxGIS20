#include "FunClass.h"

namespace MapWindow
{
	namespace Forms
	{

		FunClass::FunClass()
		{
			_idx = 0;
			_functon = L"";
			_value = 0.0;
		}

		FunClass::FunClass(const std::wstring &function, int index)
		{
			_idx = index;
			_functon = function;
			_value = 0.0;
		}

		FunClass::FunClass(const std::wstring &function, int index, int posInExp)
		{
			_idx = index;
			_functon = function;
			_value = 0.0;
			_posInExpr = posInExp;
		}

		FunClass::FunClass(const std::wstring &function, int index, int posInExp, int tokVal)
		{
			_idx = index;
			_functon = function;
			_value = 0.0;
			_posInExpr = posInExp;
			_funTok = tokVal;
		}

		void FunClass::setFunctionName(const std::wstring &value)
		{
			_functon = value;
		}

		std::wstring FunClass::getFunctionName() const
		{
			return _functon;
		}

		void FunClass::setIndex(int value)
		{
			_idx = value;
		}

		int FunClass::getIndex() const
		{
			return _idx;
		}

		void FunClass::setPriorityLevel(int value)
		{
			_priorityLevel = value;
		}

		int FunClass::getPriorityLevel() const
		{
			return _priorityLevel;
		}

		void FunClass::setPreviousArgument(const std::wstring &value)
		{
			_preArg = value;
		}

		std::wstring FunClass::getPreviousArgument() const
		{
			return _preArg;
		}

		void FunClass::setNextArgument(const std::wstring &value)
		{
			_nextArg = value;
		}

		std::wstring FunClass::getNextArgument() const
		{
			return _nextArg;
		}

		void FunClass::setValue(double value)
		{
			_value = value;
		}

		double FunClass::getValue() const
		{
			return _value;
		}

		void FunClass::setPositionInExpression(int value)
		{
			_posInExpr = value;
		}

		int FunClass::getPositionInExpression() const
		{
			return _posInExpr;
		}

		void FunClass::setTokenVal(int value)
		{
			_funTok = value;
		}

		int FunClass::getTokenVal() const
		{
			return _funTok;
		}

		void FunClass::setNoOfArg(int value)
		{
			_noOfArg = value;
		}

		int FunClass::getNoOfArg() const
		{
			return _noOfArg;
		}
	}
}
