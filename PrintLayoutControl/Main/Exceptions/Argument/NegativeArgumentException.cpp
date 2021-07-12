#include "NegativeArgumentException.h"

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Main
	{

		NegativeArgumentException::NegativeArgumentException(String ^parameterName) : ArgumentException(MessageStrings::ArgumentCannotBeNegative_S->Replace("%S", parameterName))
		{

		}
	}
}
