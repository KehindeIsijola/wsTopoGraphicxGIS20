using namespace System;

#include "LinearComponentExtracter.h"
#include "../IGeometry.h"
#include "../LineString.h"

using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{

			IList ^LinearComponentExtracter::GetLines(IGeometry ^geom)
			{
				IList ^lines = gcnew ArrayList();
				geom->Apply(gcnew LinearComponentExtracter(lines));
				return lines;
			}

			LinearComponentExtracter::LinearComponentExtracter(IList ^lines)
			{
				_lines = lines;
			}

			void LinearComponentExtracter::Filter(IGeometry ^geom)
			{
				if (dynamic_cast<LineString^>(geom) != nullptr)
				{
					_lines->Add(geom);
				}
			}
		}
	}
}
