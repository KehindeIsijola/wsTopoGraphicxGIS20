#include "FloatRasterEnumerator.h"
#include "../../FloatRaster.h"
#include "../../IRaster.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		FloatRasterEnumerator::FloatRasterEnumerator(List<FloatRaster^> ^list)
		{
			_enumrator = list->GetEnumerator();

		}

		FloatRaster ^FloatRasterEnumerator::Current::get()
		{
			return _enumrator->Current;
		}

		FloatRasterEnumerator::~FloatRasterEnumerator()
		{
			delete _enumrator;
		}

		Object ^FloatRasterEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_enumrator->Current);
		}

		bool FloatRasterEnumerator::MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void FloatRasterEnumerator::Reset()
		{
			_enumrator->Reset();
		}

		IRaster ^FloatRasterEnumerator::IEnumerator_Current::get()
		{
			return dynamic_cast<IRaster^>(_enumrator->Current);
		}

		FloatRasterEnumerator::~FloatRasterEnumerator()
		{
			delete _enumrator;
		}

		bool FloatRasterEnumerator::System_Collections_IEnumerator_MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void FloatRasterEnumerator::System_Collections_IEnumerator_Reset()
		{
			_enumrator->Reset();
		}
	}
}
