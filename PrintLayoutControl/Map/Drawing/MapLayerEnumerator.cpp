using namespace System;

#include "MapLayerEnumerator.h"
#include "IMapLayer.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Drawing;
namespace TopoGraphicxGIS
{
	namespace Map
	{

		GeoLayerEnumerator::GeoLayerEnumerator(IEnumerator<ILayer^> ^source)
		{
			_internalEnumerator = source;
		}

		IMapLayer ^GeoLayerEnumerator::Current::get()
		{
			return dynamic_cast<IMapLayer^>(_internalEnumerator->Current);
		}

		Object ^GeoLayerEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_internalEnumerator->Current);
		}

		GeoLayerEnumerator::~GeoLayerEnumerator()
		{
			delete _internalEnumerator;
		}

		bool GeoLayerEnumerator::MoveNext()
		{
			while (_internalEnumerator->MoveNext())
			{
				IMapLayer ^result = dynamic_cast<IMapLayer^>(_internalEnumerator->Current);
				if (result != nullptr)
				{
					return true;
				}
			}
			return false;
		}

		void GeoLayerEnumerator::Reset()
		{
			_internalEnumerator->Reset();
		}
	}
}
