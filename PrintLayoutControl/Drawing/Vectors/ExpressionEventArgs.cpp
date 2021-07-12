#include "ExpressionEventArgs.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		ExpressionEventArgs::ExpressionEventArgs(String ^expression)
		{
			_expression = expression;
		}

		String ^ExpressionEventArgs::Expression::get()
		{
			return _expression;
		}

		void ExpressionEventArgs::Expression::set(String ^value)
		{
			_expression = value;
		}
	}
}
