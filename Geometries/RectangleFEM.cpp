#include "RectangleFEM.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Rectangle ^RectangleFEM::ToRectangle(RectangleF ^rect)
		{
			int x = safe_cast<int>(Math::Round(rect->X));
			int y = safe_cast<int>(Math::Round(rect->Y));
			int dx = safe_cast<int>(Math::Round(rect->Width));
			int dy = safe_cast<int>(Math::Round(rect->Height));
			return gcnew Rectangle(x, y, dx, dy);
		}
	}
}
