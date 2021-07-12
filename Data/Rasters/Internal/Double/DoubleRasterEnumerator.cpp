#include "DoubleRasterEnumerator.h"
#include "../../DoubleRaster.h"
#include "../../IRaster.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		DoubleRasterEnumerator::DoubleRasterEnumerator(List<DoubleRaster^> ^list)
		{
			_enumrator = list->GetEnumerator();

		}

		DoubleRaster ^DoubleRasterEnumerator::Current::get()
		{
			return _enumrator->Current;
		}

		DoubleRasterEnumerator::~DoubleRasterEnumerator()
		{
			delete _enumrator;
		}

		Object ^DoubleRasterEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_enumrator->Current);
		}

		bool DoubleRasterEnumerator::MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void DoubleRasterEnumerator::Reset()
		{
			_enumrator->Reset();
		}

		IRaster ^DoubleRasterEnumerator::IEnumerator_Current::get()
		{
			return dynamic_cast<IRaster^>(_enumrator->Current);
		}

		DoubleRasterEnumerator::~DoubleRasterEnumerator()
		{
			delete _enumrator;
		}

		bool DoubleRasterEnumerator::System_Collections_IEnumerator_MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void DoubleRasterEnumerator::System_Collections_IEnumerator_Reset()
		{
			_enumrator->Reset();
		}
	}
}
