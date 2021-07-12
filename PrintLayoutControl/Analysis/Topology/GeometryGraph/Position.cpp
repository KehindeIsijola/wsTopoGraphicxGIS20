#include "Position.h"

using namespace System;
using namespace System::Collections;
using namespace System::Text;
namespace TopoGraphicxGIS
{
	namespace GeometriesGraph
	{

		Positions Position::Opposite(Positions position)
		{
			if (position == Positions::Left)
			{
				return Positions::Right;
			}
			if (position == Positions::Right)
			{
				return Positions::Left;
			}
			return position;
		}
	}
}
