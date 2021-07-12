#include "ShortRasterEnumerator.h"
#include "../../IRaster.h"
#include "../../ShortRaster.h"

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

		ShortRasterEnumerator::ShortRasterEnumerator(List<ShortRaster^> ^list)
		{
			_enumrator = list->GetEnumerator();

		}

		ShortRaster ^ShortRasterEnumerator::Current::get()
		{
			return _enumrator->Current;
		}

		ShortRasterEnumerator::~ShortRasterEnumerator()
		{
			delete _enumrator;
		}

		Object ^ShortRasterEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_enumrator->Current);
		}

		bool ShortRasterEnumerator::MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void ShortRasterEnumerator::Reset()
		{
			_enumrator->Reset();
		}

		IRaster ^ShortRasterEnumerator::IEnumerator_Current::get()
		{
			return dynamic_cast<IRaster^>(_enumrator->Current);
		}

		ShortRasterEnumerator::~ShortRasterEnumerator()
		{
			delete _enumrator;
		}

		bool ShortRasterEnumerator::System_Collections_IEnumerator_MoveNext()
		{
			return _enumrator->MoveNext();
		}

		void ShortRasterEnumerator::System_Collections_IEnumerator_Reset()
		{
			_enumrator->Reset();
		}
	}
}
