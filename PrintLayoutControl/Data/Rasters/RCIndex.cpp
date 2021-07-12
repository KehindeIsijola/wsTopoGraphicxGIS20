using namespace System;

#include "RCIndex.h"

namespace TopoGraphicxGIS
{
	namespace Data
	{

		RcIndex::RcIndex(int row, int column)
		{
			Row = row;
			Column = column;
		}

		bool RcIndex::IsEmpty()
		{
			return (Row == int::MinValue && Column == int::MinValue);
		}

		RcIndex RcIndex::Empty::get()
		{
			return RcIndex(int::MinValue, int::MinValue);
		}
	}
}
