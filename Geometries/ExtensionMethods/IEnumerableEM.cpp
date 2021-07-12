#include "IEnumerableEM.h"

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
	namespace Geometries
	{

generic<typename T> where T:ICloneable
		List<T> ^IEnumerableEM::CloneList(IEnumerable<T> ^original)
		{
			List<T> ^result = gcnew List<T>();
			for each (T item in original)
			{
				result->Add(Global::SafeCastTo<T>(item->Clone()));
			}
			return result;
		}
	}
}
