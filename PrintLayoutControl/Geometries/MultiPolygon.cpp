#include "MultiPolygon.h"
#include "Polygon.h"
#include "IBasicPolygon.h"
#include "IBasicGeometry.h"
#include "IGeometryFactory.h"
#include "IPolygon.h"
#include "IGeometry.h"
#include "Geometry.h"
#include "LineString.h"

using namespace System;
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		MultiPolygon::MultiPolygon(array<Polygon^> ^polygons) : MultiPolygon(polygons, DefaultFactory)
		{
		}

		MultiPolygon::MultiPolygon(array<IBasicPolygon^> ^polygons) : GeometryCollection(polygons, DefaultFactory)
		{
		}

		MultiPolygon::MultiPolygon(IBasicGeometry ^inBasicGeometry) : GeometryCollection(inBasicGeometry, DefaultFactory)
		{
		}

		MultiPolygon::MultiPolygon(IBasicGeometry ^inBasicGeometry, IGeometryFactory ^inFactory) : GeometryCollection(inBasicGeometry, inFactory)
		{

		}

		MultiPolygon::MultiPolygon(array<IPolygon^> ^polygons, IGeometryFactory ^factory) : GeometryCollection(polygons, factory)
		{
		}

		IMultiPolygon ^MultiPolygon::FromBasicGeometry(IBasicGeometry ^inGeometry)
		{
			// Multipolygons cast directly
			IMultiPolygon ^result = dynamic_cast<IMultiPolygon^>(inGeometry);
			if (result != nullptr)
			{
				return result;
			}

			// Polygons are just wrapped in a Multipolygon with the one polygon as an element
			IPolygon ^p = safe_cast<IPolygon^>(inGeometry);
			if (p != nullptr)
			{
			   return gcnew MultiPolygon(gcnew array<TopoGraphicxGIS::Geometries::IPolygon^> {p});
			}

			IBasicPolygon ^bp = safe_cast<IBasicPolygon^>(inGeometry);
			if (bp != nullptr)
			{
				return gcnew MultiPolygon(gcnew array<TopoGraphicxGIS::Geometries::IBasicPolygon^> {bp});
			}

			array<IPolygon^> ^polygonArray = gcnew array<IPolygon^>(inGeometry->NumGeometries);

			// assume that we have some kind of MultiGeometry of IBasicPolygon objects
			for (int i = 0; i < inGeometry->NumGeometries; i++)
			{
				IBasicPolygon ^ibp = safe_cast<IBasicPolygon^>(inGeometry->GetBasicGeometryN(i));
				polygonArray[i] = gcnew Polygon(ibp);
			}

			return gcnew MultiPolygon(polygonArray);
		}

		Dimensions MultiPolygon::Dimension::get()
		{
			return Dimensions::Surface;
		}

		Dimensions MultiPolygon::BoundaryDimension::get()
		{
			return Dimensions::Curve;
		}

		String ^MultiPolygon::GeometryType::get()
		{
			return "MultiPolygon";
		}

		FeatureTypes MultiPolygon::FeatureType::get()
		{
			return FeatureTypes::Polygon;
		}

		bool MultiPolygon::IsSimple::get()
		{
			return true;
		}

		IGeometry ^MultiPolygon::Boundary::get()
		{
			if (IsEmpty)
			{
				return Factory->CreateGeometryCollection(nullptr);
			}
			ArrayList ^allRings = gcnew ArrayList();
			for (int i = 0; i < Geometries->Length; i++)
			{
				Polygon ^polygon = safe_cast<Polygon^>(Geometries[i]);
				Geometry ^rings = safe_cast<Geometry^>(polygon->Boundary);
				for (int j = 0; j < rings->NumGeometries; j++)
				{
					allRings->Add(rings->GetGeometryN(j));
				}
			}
			return Factory->CreateMultiLineString(safe_cast<array<LineString^>^>(allRings->ToArray(LineString::typeid)));
		}

		bool MultiPolygon::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}
			return GeometryCollection::EqualsExact(other, tolerance);
		}
	}
}
