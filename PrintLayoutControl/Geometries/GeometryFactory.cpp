#include "GeometryFactory.h"
#include "ICoordinateSequenceFactory.h"
#include "IGeometry.h"
#include "IPoint.h"
#include "Point.h"
#include "Geometry.h"
#include "ILinearRing.h"
#include "LinearRing.h"
#include "ILineString.h"
#include "LineString.h"
#include "IPolygon.h"
#include "Polygon.h"
#include "IMultiPolygon.h"
#include "MultiPolygon.h"
#include "IMultiLineString.h"
#include "MultiLineString.h"
#include "IMultiPoint.h"
#include "MultiPoint.h"
#include "IEnvelope.h"
#include "IBasicLineString.h"
#include "IGeometryCollection.h"
#include "GeometryCollection.h"
#include "ICoordinateSequence.h"
#include "ICoordinate.h"
#include "CoordinateArraySequenceFactory.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
//using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
using namespace TopoGraphicxGIS::Geometries::Utilities;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		GeometryFactory ^GeometryFactory::Default::get()
		{
			return _default;
		}

		void GeometryFactory::Default::set(GeometryFactory ^value)
		{
			_default = gcnew GeometryFactory(value);
		}

		GeometryFactory ^GeometryFactory::Floating::get()
		{
			return _floating;
		}

		void GeometryFactory::Floating::set(GeometryFactory ^value)
		{
			_floating = gcnew GeometryFactory(value);
		}

		GeometryFactory ^GeometryFactory::FloatingSingle::get()
		{
			return _floatingSingle;
		}

		void GeometryFactory::FloatingSingle::set(GeometryFactory ^value)
		{
			_floatingSingle = gcnew GeometryFactory(value);
		}

		GeometryFactory ^GeometryFactory::Fixed::get()
		{
			return _fixed;
		}

		void GeometryFactory::Fixed::set(GeometryFactory ^value)
		{
			_fixed = gcnew GeometryFactory(value);
		}

		PrecisionModels GeometryFactory::PrecisionModel::get()
		{
			return _precisionModel->GetPrecisionModelType();
		}

		ICoordinateSequenceFactory ^GeometryFactory::CoordinateSequenceFactory::get()
		{
			return _coordinateSequenceFactory;
		}

		int GeometryFactory::SRID::get()
		{
			return _srid;
		}

		Point ^GeometryFactory::CreatePointFromInternalCoord(Coordinate ^coord, Geometry ^exemplar)
		{
			(gcnew Geometries::PrecisionModel(exemplar->PrecisionModel))->MakePrecise(coord);
			return exemplar->Factory->CreatePoint(coord);
		}

		GeometryFactory::GeometryFactory(TopoGraphicxGIS::Geometries::PrecisionModel ^precisionModel, int srid, ICoordinateSequenceFactory ^coordinateSequenceFactory)
		{
			_precisionModel = precisionModel;
			_coordinateSequenceFactory = coordinateSequenceFactory;
			_srid = srid;
		}

		GeometryFactory::GeometryFactory(GeometryFactory ^gf)
		{
			_precisionModel = gcnew Geometries::PrecisionModel(gf->PrecisionModel);
			_coordinateSequenceFactory = GetDefaultCoordinateSequenceFactory();
			_srid = gf->SRID;
		}

		GeometryFactory::GeometryFactory(GeometryFactory ^gf, ICoordinateSequenceFactory ^coordinateSequenceFactory)
		{
			_precisionModel = gcnew Geometries::PrecisionModel(gf->PrecisionModel);
			_coordinateSequenceFactory = coordinateSequenceFactory;
			_srid = gf->SRID;

		}

		GeometryFactory::GeometryFactory(ICoordinateSequenceFactory ^coordinateSequenceFactory) : GeometryFactory(gcnew Geometries::PrecisionModel(), 0, coordinateSequenceFactory)
		{
		}

		GeometryFactory::GeometryFactory(TopoGraphicxGIS::Geometries::PrecisionModel ^precisionModel) : GeometryFactory(precisionModel, 0, GetDefaultCoordinateSequenceFactory())
		{
		}

		GeometryFactory::GeometryFactory(TopoGraphicxGIS::Geometries::PrecisionModel ^precisionModel, int srid) : GeometryFactory(precisionModel, srid, GetDefaultCoordinateSequenceFactory())
		{
		}

		GeometryFactory::GeometryFactory() : GeometryFactory(gcnew Geometries::PrecisionModel(), 0)
		{
		}

		array<Point^> ^GeometryFactory::ToPointArray(System::Collections::IList ^points)
		{
			return safe_cast<array<Point^>^>((gcnew ArrayList(points))->ToArray(Point::typeid));
		}

		array<Geometry^> ^GeometryFactory::ToGeometryArray(System::Collections::IList ^geometries)
		{
			if (geometries == nullptr)
			{
				return nullptr;
			}
			return safe_cast<array<Geometry^>^>((gcnew ArrayList(geometries))->ToArray(Geometry::typeid));
		}

		array<LinearRing^> ^GeometryFactory::ToLinearRingArray(System::Collections::IList ^linearRings)
		{
			return safe_cast<array<LinearRing^>^>((gcnew ArrayList(linearRings))->ToArray(LinearRing::typeid));
		}

		array<LineString^> ^GeometryFactory::ToLineStringArray(System::Collections::IList ^lineStrings)
		{
			return safe_cast<array<LineString^>^>((gcnew ArrayList(lineStrings))->ToArray(LineString::typeid));
		}

		array<Polygon^> ^GeometryFactory::ToPolygonArray(System::Collections::IList ^polygons)
		{
			return safe_cast<array<Polygon^>^>((gcnew ArrayList(polygons))->ToArray(Polygon::typeid));
		}

		array<MultiPolygon^> ^GeometryFactory::ToMultiPolygonArray(System::Collections::IList ^multiPolygons)
		{
			return safe_cast<array<MultiPolygon^>^>((gcnew ArrayList(multiPolygons))->ToArray(MultiPolygon::typeid));
		}

		array<MultiLineString^> ^GeometryFactory::ToMultiLineStringArray(System::Collections::IList ^multiLineStrings)
		{
			return safe_cast<array<MultiLineString^>^>((gcnew ArrayList(multiLineStrings))->ToArray(MultiLineString::typeid));
		}

		array<MultiPoint^> ^GeometryFactory::ToMultiPointArray(System::Collections::IList ^multiPoints)
		{
			return safe_cast<array<MultiPoint^>^>((gcnew ArrayList(multiPoints))->ToArray(MultiPoint::typeid));
		}

		Geometry ^GeometryFactory::ToGeometry(Envelope ^envelope)
		{
			if (envelope->IsNull)
			{
				return CreatePoint(nullptr);
			}

			if (envelope->Minimum->X == envelope->Maximum->X && envelope->Minimum->Y == envelope->Maximum->Y)
			{
				return CreatePoint(gcnew Coordinate(envelope->Minimum->X, envelope->Minimum->Y));
			}

			return CreatePolygon(CreateLinearRing(gcnew array<Coordinate^>
			{
				gcnew Coordinate(envelope->Minimum->X, envelope->Minimum->Y),
				gcnew Coordinate(envelope->Maximum->X, envelope->Minimum->Y),
				gcnew Coordinate(envelope->Maximum->X, envelope->Maximum->Y),
				gcnew Coordinate(envelope->Minimum->X, envelope->Maximum->Y),
				gcnew Coordinate(envelope->Minimum->X, envelope->Minimum->Y)
			}), nullptr);
		}

		Point ^GeometryFactory::CreatePoint(Coordinate ^coordinate)
		{
			return gcnew Point(coordinate, this);
		}

		MultiLineString ^GeometryFactory::CreateMultiLineString(array<BasicLineString^> ^lineStrings)
		{
			if (lineStrings == nullptr)
			{
				return gcnew MultiLineString();
			}
			int count = lineStrings->Length;
			array<LineString^> ^ls = gcnew array<LineString^>(count);
			for (int I = 0; I < count; I++)
			{
				ls[I] = gcnew LineString(lineStrings[I]);
			}
			MultiLineString ^temp = gcnew MultiLineString(ls);
			return temp;
		}

		GeometryCollection ^GeometryFactory::CreateGeometryCollection(array<Geometry^> ^geometries)
		{
			  return gcnew GeometryCollection(geometries, this);
		}

		MultiPolygon ^GeometryFactory::CreateMultiPolygon(array<Polygon^> ^polygons)
		{
			return gcnew MultiPolygon(polygons, this);
		}

		LinearRing ^GeometryFactory::CreateLinearRing(IList<Coordinate^> ^coordinates)
		{
			return gcnew LinearRing(coordinates);
		}

		MultiPoint ^GeometryFactory::CreateMultiPoint(IEnumerable<Coordinate^> ^point)
		{
			  return gcnew MultiPoint(point, this);
		}

		IMultiPoint ^GeometryFactory::CreateMultiPoint(ICoordinateSequence ^coordinates)
		{
			if (coordinates == nullptr)
			{
				coordinates = CoordinateSequenceFactory->Create(gcnew array<Coordinate^> { });
			}

			List<IPoint^> ^points = gcnew List<IPoint^>();
			for (int i = 0; i < coordinates->Count; i++)
			{
				points->Add(CreatePoint(coordinates[i]));
			}

			return gcnew MultiPoint(points->ToArray());
		}

		MultiPoint ^GeometryFactory::CreateMultiPoint(IEnumerable<ICoordinate^> ^coordinates)
		{
			return gcnew MultiPoint(coordinates);
		}

		Polygon ^GeometryFactory::CreatePolygon(LinearRing ^shell, array<ILinearRing^> ^holes)
		{
			return gcnew Polygon(shell, holes, this);
		}

		Geometry ^GeometryFactory::BuildGeometry(System::Collections::IList ^geomList)
		{
			Type ^geomClass = nullptr;
			bool isHeterogeneous = false;

			for (IEnumerator ^i = geomList->GetEnumerator(); i->MoveNext();)
			{
				Geometry ^geom = safe_cast<Geometry^>(i->Current);
				Type ^partClass = geom->GetType();
				if (geomClass == nullptr)
				{
					geomClass = partClass;
				}
				if (partClass != geomClass)
				{
					isHeterogeneous = true;
				}
			}

			// for the empty point, return an empty GeometryCollection
			if (geomClass == nullptr)
			{
				return CreateGeometryCollection(nullptr);
			}

			if (isHeterogeneous)
			{
				return CreateGeometryCollection(ToGeometryArray(geomList));
			}

			// at this point we know the collection is hetereogenous.
			// Determine the type of the result from the first Geometry in the list
			// this should always return a point, since otherwise an empty collection would have already been returned
			IEnumerator ^ienum = geomList->GetEnumerator();
			ienum->MoveNext();
			Geometry ^geom0 = safe_cast<Geometry^>(ienum->Current);
			bool isCollection = geomList->Count > 1;

			if (isCollection)
			{
				if (dynamic_cast<Polygon^>(geom0) != nullptr)
				{
					return CreateMultiPolygon(ToPolygonArray(geomList));
				}
				if (dynamic_cast<LineString^>(geom0) != nullptr)
				{
					return CreateMultiLineString(ToLineStringArray(geomList));
				}
				if (dynamic_cast<Point^>(geom0) != nullptr)
				{
					return gcnew MultiPoint(ToPointArray(geomList));
				}
				Assert::ShouldNeverReachHere();
			}
			return geom0;
		}

		LineString ^GeometryFactory::CreateLineString(System::Collections::IList<Coordinate^> ^coordinates)
		{
			return gcnew LineString(coordinates, this);
		}

		IGeometry ^GeometryFactory::CreateGeometry(IGeometry ^g)
		{
			// could this be cached to make this more efficient? Or maybe it isn't enough overhead to bother
			GeometryEditor ^editor = gcnew GeometryEditor(this);
			return editor->Edit(g, gcnew AnonymousCoordinateOperationImpl());
		}

		ICoordinateSequenceFactory ^GeometryFactory::GetDefaultCoordinateSequenceFactory()
		{
			return CoordinateArraySequenceFactory::Instance;
		}

		Generic::IList<Coordinate^> ^GeometryFactory::AnonymousCoordinateOperationImpl::Edit(Generic::IList<Coordinate^> ^coordinates, Geometry ^geometry)
		{
			return coordinates;
		}
	}
}
