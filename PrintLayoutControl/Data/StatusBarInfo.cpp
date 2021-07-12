#include "StatusBarInfo.h"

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

		StatusBarInfo::StatusBarInfo()
		{

		}

		String ^StatusBarInfo::Alternate::get()
		{
			return _alternate;
		}

		void StatusBarInfo::Alternate::set(String ^value)
		{
			_alternate = value;
		}

		bool StatusBarInfo::GetFromProjection::get()
		{
			return _getFromProjection;
		}

		void StatusBarInfo::GetFromProjection::set(bool value)
		{
			_getFromProjection = value;
		}
	}
}
