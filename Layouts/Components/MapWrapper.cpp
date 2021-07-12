#include "MapWrapper.h"

namespace TopoGraphicxGIS
{
	namespace CDMapper
	{
		// contruvtor
		MapWrapper::MapWrapper()
		{
			WrappedMap = nullptr;
		}
		// Wrapper Methods
		LPDISPATCH MapWrapper::GetExtents()
		{
			LPDISPATCH extents = WrappedMap->get_Extents();
			IExtents ^box = nullptr;
			extents->QueryInterface(IID_IExtents, (void**)&box);
			if (box == nullptr)
			{
			}
			double left, right, bottom, top, nv;
			box->GetBounds(left, bottom, nv, right, top, nv);
		//	box->Rrelease;
		}

	}

}
