#pragma once
#include "/TopoGraphicxGIS20/stdafx.h"
#include "C:/TopoGraphicxGIS20/CDMap.h"
using namespace MapWinGIS;

namespace TopoGraphicxGIS {

	namespace CDMapper
	{
		public ref class MapWrapper
		{
		public:
			// contruvtor
			MapWrapper();
			// Wrapper Methods
			LPDISPATCH GetExtents();
		public:
			CDMap * WrappedMap;
		};

	}
}