using namespace System;

#include "ShapeHeader.h"

namespace TopoGraphicxGIS
{
	namespace Data
	{

		int ShapeHeader::ByteOffset::get()
		{
			return Offset * 2;
		}

		int ShapeHeader::ByteLength::get()
		{
			return ContentLength * 2;
		}
	}
}
