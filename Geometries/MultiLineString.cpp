using namespace System;

#include "MultiLineString.h"
#include "IBasicLineString.h"
#include "IGeometry.h"
#include "IGeometryFactory.h"
#include "IBasicGeometry.h"
#include "LineString.h"
#include "ILineString.h"

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Analysis::Topology::Operation;
using namespace TopoGraphicxGIS::GeometriesGraph;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		MultiLineString::MultiLineString(IEnumerable<IBasicLineString^> ^lineStrings)
		{
			int count = lineStrings->Count();
			array<IGeometry^> ^g = gcnew array<IGeometry^>(count);
			int index = 0;
			for each (IBasicLineString ^basicLineString in lineStrings)
			{
				g[index] = FromBasicGeometry(basicLineString);
				index = index + 1;
			}
			GeometryCollection::Geometries = g;
		}

		MultiLineString::MultiLineString(array<IBasicLineString^> ^lineStrings, IGeometryFactory ^factory) : GeometryCollection(lineStrings, factory)
		{
		}

		MultiLineString::MultiLineString(IBasicGeometry ^inBasicGeometry) : GeometryCollection(inBasicGeometry, DefaultFactory)
		{
		}

		MultiLineString::MultiLineString(IBasicGeometry ^inBasicGeometry, IGeometryFactory ^inFactory) : GeometryCollection(inBasicGeometry, inFactory)
		{

		}

		MultiLineString::MultiLineString(array<IBasicLineString^> ^lineStrings) : MultiLineString(lineStrings, DefaultFactory)
		{
		}

		MultiLineString::MultiLineString()
		{
		}

		Dimensions MultiLineString::Dimension::get()
		{
			return Dimensions::Curve;
		}

		Dimensions MultiLineString::BoundaryDimension::get()
		{
			if (IsClosed)
			{
				return Dimensions::False;
			}
			return Dimensions::Point;
		}

		String ^MultiLineString::GeometryType::get()
		{
			return "MultiLineString";
		}

		bool MultiLineString::IsClosed::get()
		{
			if (IsEmpty)
			{
				return false;
			}
			for (int i = 0; i < Geometries->Length; i++)
			{
				if (!(safe_cast<LineString^>(Geometries[i]))->IsClosed)
				{
					return false;
				}
			}
			return true;
		}

		bool MultiLineString::IsSimple::get()
		{
			return (gcnew IsSimpleOp())->IsSimple(this);
		}

		IGeometry ^MultiLineString::Boundary::get()
		{
			if (IsEmpty)
			{
				return Factory->CreateGeometryCollection(nullptr);
			}
			GeometryGraph ^g = gcnew GeometryGraph(0, this);
			array<Coordinate^> ^pts = g->GetBoundaryPoints();
			return Factory->CreateMultiPoint(pts);
		}

		IMultiLineString ^MultiLineString::Reverse()
		{
			int nLines = Geometries->Length;
			array<ILineString^> ^revLines = gcnew array<LineString^>(nLines);
			for (int i = 0; i < Geometries->Length; i++)
			{
				revLines[nLines - 1 - i] = gcnew LineString((safe_cast<ILineString^>(Geometries[i]))->Reverse());
			}
			return Factory->CreateMultiLineString(revLines);
		}

		bool MultiLineString::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}
			return GeometryCollection::EqualsExact(other, tolerance);
		}

		FeatureTypes MultiLineString::FeatureType::get()
		{
			return FeatureTypes::Line;
		}

		ILineString ^MultiLineString::default::get(int index)
		{
			return dynamic_cast<ILineString^>(GeometryCollection::default[index]);
		}

		void MultiLineString::default::set(int index, ILineString ^value)
		{
			GeometryCollection::default[index] = value;
		}
	}
}
