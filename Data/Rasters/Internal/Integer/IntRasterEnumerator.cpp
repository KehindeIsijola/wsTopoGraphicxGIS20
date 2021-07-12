#include "IntRasterEnumerator.h"
#include "../../IntRaster.h"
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

		IntRasterEnumerator::IntRasterEnumerator(List<IntRaster^> ^list)
		{
			_enumrator = list->GetEnumerator();

		}

		IntRaster ^IntRasterEnumerator::Current::get()
		{
			return _enumrator->Current;
		}

		IntRasterEnumerator::~IntRasterEnumerator()
		{
			delete _enumrator;
		}

		Object ^IntRasterEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_enumrator->Current);
		}

		bool IntRasterEnumerator::MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void IntRasterEnumerator::Reset()
		{
			_enumrator->Reset();
		}

		IRaster ^IntRasterEnumerator::IEnumerator_Current::get()
		{
			return dynamic_cast<IRaster^>(_enumrator->Current);
		}

		IntRasterEnumerator::~IntRasterEnumerator()
		{
			delete _enumrator;
		}

		bool IntRasterEnumerator::System_Collections_IEnumerator_MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void IntRasterEnumerator::System_Collections_IEnumerator_Reset()
		{
			_enumrator->Reset();
		}
	}
}
