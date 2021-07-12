#include "MultiPoint.h"
#include "IGeometryFactory.h"
#include "IBasicGeometry.h"
#include "ICoordinate.h"
#include "IGeometry.h"
#include "IPoint.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Analysis::Topology::Operation;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		MultiPoint::MultiPoint(IEnumerable<Coordinate^> ^points, IGeometryFactory ^factory) : GeometryCollection(CastPoints(points), factory)
		{
		}

		MultiPoint::MultiPoint(IBasicGeometry ^inBasicGeometry) : GeometryCollection(inBasicGeometry, DefaultFactory)
		{
		}

		MultiPoint::MultiPoint(IEnumerable<Coordinate^> ^points) : GeometryCollection(CastPoints(points), DefaultFactory)
		{
		}

		MultiPoint::MultiPoint(IEnumerable<ICoordinate^> ^points) : GeometryCollection(CastPoints(points), DefaultFactory)
		{
		}

		IEnumerable<IBasicGeometry^> ^MultiPoint::CastPoints(IEnumerable<Coordinate^> ^rawPoints)
		{
			List<IBasicGeometry^> ^result = gcnew List<IBasicGeometry^>();
			for each (Coordinate ^rawPoint in rawPoints)
			{
				result->Add(gcnew Point(rawPoint));
			}
			return result;
		}

		IEnumerable<IBasicGeometry^> ^MultiPoint::CastPoints(IEnumerable<ICoordinate^> ^rawPoints)
		{
			List<IBasicGeometry^> ^result = gcnew List<IBasicGeometry^>();
			for each (Coordinate ^rawPoint in rawPoints)
			{
				result->Add(gcnew Point(rawPoint));
			}
			return result;
		}

		Dimensions MultiPoint::Dimension::get()
		{
			return Dimensions::Point;
		}

		Dimensions MultiPoint::BoundaryDimension::get()
		{
			return Dimensions::False;
		}

		String ^MultiPoint::GeometryType::get()
		{
			return "MultiPoint";
		}

		IGeometry ^MultiPoint::Boundary::get()
		{
			return Factory->CreateGeometryCollection(nullptr);
		}

		bool MultiPoint::IsSimple::get()
		{
			return (gcnew IsSimpleOp())->IsSimple(this);
		}

		bool MultiPoint::IsValid::get()
		{
			return true;
		}

		bool MultiPoint::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}
			return GeometryCollection::EqualsExact(other, tolerance);
		}

		Coordinate ^MultiPoint::GetCoordinate(int n)
		{
			return (safe_cast<Point^>(Geometries[n]))->Coordinate;
		}

		IPoint ^MultiPoint::default::get(int index)
		{
			return dynamic_cast<IPoint^>(GeometryCollection::default[index]);
		}

		void MultiPoint::default::set(int index, IPoint ^value)
		{
			GeometryCollection::default[index] = value;
		}
	}
}
