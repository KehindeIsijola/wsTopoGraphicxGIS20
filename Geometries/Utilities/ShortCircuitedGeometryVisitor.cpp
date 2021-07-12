using namespace System;

#include "ShortCircuitedGeometryVisitor.h"
#include "../IGeometry.h"
#include "../GeometryCollection.h"

namespace TopoGraphicxGIS
{
	namespace Geometries
	{
		namespace Utilities
		{

			void ShortCircuitedGeometryVisitor::ApplyTo(IGeometry ^geom)
			{
				for (int i = 0; i < geom->NumGeometries && !_isDone; i++)
				{
					IGeometry ^element = geom->GetGeometryN(i);
					if (!(dynamic_cast<GeometryCollection^>(element) != nullptr))
					{
						Visit(element);
						if (IsDone())
						{
							_isDone = true;
							return;
						}
					}
					else
					{
						ApplyTo(element);
					}
				}
			}
		}
	}
}
