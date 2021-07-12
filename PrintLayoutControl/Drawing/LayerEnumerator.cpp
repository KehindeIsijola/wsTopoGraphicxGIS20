using namespace System;

#include "LayerEnumerator.h"
#include "ILegendItem.h"
#include "ILayer.h"

using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LayerLegendEnumerator::LayerLegendEnumerator(IEnumerator<ILayer^> ^source)
		{
			_internalEnumerator = source;
		}

		ILegendItem ^LayerLegendEnumerator::Current::get()
		{
			return _internalEnumerator->Current;
		}

		LayerLegendEnumerator::~LayerLegendEnumerator()
		{
			delete _internalEnumerator;
		}

		Object ^LayerLegendEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return _internalEnumerator->Current;
		}

		bool LayerLegendEnumerator::MoveNext()
		{
			return _internalEnumerator->MoveNext();
		}

		void LayerLegendEnumerator::Reset()
		{
			_internalEnumerator->Reset();
		}
	}
}
