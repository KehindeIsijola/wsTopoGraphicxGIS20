#include "Geometry.h"

#include "GeometryFactory.h"
#include "Envelope.h"
//#include "ICoordinateFilter.h"
#include "GeometryFactory.h"
//#include "IIntersectionMatrix.h"
#include "IBasicGeometry.h"
#include "IBasicPolygon.h"
#include "IBasicLineString.h"
#include "IBasicPoint.h"
#include "IGeometryFilter.h"
//#include "IPoint.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Xml;
//using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Buffer;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Distance;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Overlay;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Predicate;
////using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Relate;
//using namespace TopoGraphicxGIS::Analysis::Topology::Operation::Valid;
//using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
//using namespace TopoGraphicxGIS::Data::IO;
//using namespace TopoGraphicxGIS::Data::IO::GML2;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Geometry::Geometry()
		{
			if (DefaultFactory == nullptr)
			{
				DefaultFactory = gcnew GeometryFactory(gcnew Geometries::PrecisionModel(PrecisionModels::Floating));

			}
			_factory = DefaultFactory;
			_srid = _factory->SRID;
		}

		Geometry::Geometry(GeometryFactory ^factory)
		{
			_factory = factory;
			_srid = factory->SRID;
		}

		GeometryFactory ^Geometry::Factory::get()
		{
			return _factory;
		}

		Object ^Geometry::UserData::get()
		{
			return _userData;
		}

		void Geometry::UserData::set(Object ^value)
		{
			_userData = value;
		}

		int Geometry::SRID::get()
		{
			return _srid;
		}

		void Geometry::SRID::set(int value)
		{
			_srid = value;
		}

		Geometry ^Geometry::FromBasicGeometry(/*IBasic*/Geometry ^geom)
		{
			// first try to use the geometry as a sub-class itself
			IBasicPolygon ^pg = dynamic_cast<IBasicPolygon^>(geom);
			if (pg != nullptr)
			{
				return gcnew Polygon(pg);
			}

			IBasicLineString ^ls = dynamic_cast<IBasicLineString^>(geom);
			if (ls != nullptr)
			{
				return gcnew LineString(ls);
			}

			/*IBasic*/Point ^p = dynamic_cast</*IBasic*/Point^>(geom);
			if (p != nullptr)
			{
				return gcnew Point(p);
			}

			// if that fails, test for multi-geometry
			/*IBasic*/Geometry ^test = geom->GetBasicGeometryN(0);
			pg = dynamic_cast</*IBasic*/Polygon^>(test);
			if (pg != nullptr)
			{
				return gcnew MultiPolygon(geom);
			}

			ls = dynamic_cast<IBasicLineString^>(test);
			if (ls != nullptr)
			{
				return gcnew MultiLineString(geom);
			}

			p = dynamic_cast<IBasicPoint^>(test);
			if (p != nullptr)
			{
				return gcnew MultiPoint(geom);
			}

			return nullptr;
		}

		bool Geometry::HasNonEmptyElements(array<Geometry^> ^geometries)
		{
			for each (Geometry ^g in geometries)
			{
				if (!g->IsEmpty)
				{
					return true;
				}
			}
			return false;
		}

		bool Geometry::HasNullElements(array<Geometry^> ^array_Renamed)
		{
			for each (Geometry ^o in array_Renamed)
			{
				if (o == nullptr)
				{
					return true;
				}
			}
			return false;
		}

		bool Geometry::HasNullElements(Generic::IEnumerable<IBasicGeometry^> ^array_Renamed)
		{
			for each (IBasicGeometry ^o in array_Renamed)
			{
				if (o == nullptr)
				{
					return true;
				}
			}
			return false;
		}

		PrecisionModels Geometry::PrecisionModel::get()
		{
			return Factory->PrecisionModel;
		}

		int Geometry::NumGeometries::get()
		{
			return 1;
		}

		Geometry ^Geometry::GetGeometryN(int n)
		{
			return this;
		}

		/*IBasic*/Geometry ^Geometry::GetBasicGeometryN(int index)
		{
			return this;
		}
/*
		bool Geometry::IsValid::get()
		{
			IsValidOp ^isValidOp = gcnew IsValidOp(this);
			return isValidOp->IsValid;
		}

		
		double Geometry::Distance(Geometry ^g)
		{
			return DistanceOp::Distance(this, g);
		}

		bool Geometry::IsWithinDistance(Geometry ^geom, double distance)
		{
			double envDist = EnvelopeInternal->Distance(geom->EnvelopeInternal);
			if (envDist > distance)
			{
				return false;
			}
			return DistanceOp::IsWithinDistance(this, geom, distance);
		}

		double Geometry::Area::get()
		{
			return 0.0;
		}

		double Geometry::Length::get()
		{
			return 0.0;
		}

		Geometry ^Geometry::InteriorPoint::get()
		{
			Geometries::Coordinate ^interiorPt;

			Dimensions dim = Dimension;
			if (dim == Dimensions::Point)
			{
				InteriorPointPoint ^intPt = gcnew InteriorPointPoint(this);
				interiorPt = intPt->InteriorPoint;
			}
			else if (dim == Dimensions::Curve)
			{
				InteriorPointLine ^intPt = gcnew InteriorPointLine(this);
				interiorPt = intPt->InteriorPoint;
			}
			else
			{
				InteriorPointArea ^intPt = gcnew InteriorPointArea(this);
				interiorPt = intPt->InteriorPoint;
			}
			return CreatePointFromInternalCoord(interiorPt, this);
		}

		Dimensions Geometry::Dimension::get()
		{
			return _dimension;
		}

		void Geometry::Dimension::set(Dimensions value)
		{
			_dimension = value;
		}

		Coordinate ^Geometry::ClosestPoint(Geometries::Coordinate ^testPoint)
		{
			// default implementation assumes there is no connection between vertices
			return Coordinate;
		}

		Dimensions Geometry::BoundaryDimension::get()
		{
			return boundaryDimension;
		}
*/
		void Geometry::BoundaryDimension::set(Dimensions value)
		{
			boundaryDimension = value;
		}

		Geometry ^Geometry::EnvelopeAsGeometry::get()
		{
			return (gcnew GeometryFactory(Factory))->ToGeometry(gcnew Geometries::Envelope(EnvelopeInternal));
		}

		Envelope ^Geometry::EnvelopeInternal::get()
		{
			if (_envelope == nullptr)
			{
				_envelope = ComputeEnvelopeInternal();
			}
			return _envelope;
		}

		Envelope ^Geometry::Envelope::get()
		{
			if (_envelope == nullptr)
			{
				_envelope = ComputeEnvelopeInternal();
				return _envelope;
			}
			return _envelope;
		}

		void Geometry::GeometryChangedFilter::Filter(Geometry ^geom)
		{
			geom->GeometryChangedAction();
		}

		void Geometry::GeometryChanged()
		{
			Apply(gcnew GeometryChangedFilter());
		}

		void Geometry::GeometryChangedAction()
		{
			_envelope = nullptr;
		}

		bool Geometry::Disjoint(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Intersects(g->EnvelopeInternal))
			{
				return true;
			}
			return Relate(g)->IsDisjoint();
		}

		bool Geometry::Touches(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Intersects(g->EnvelopeInternal))
			{
				return false;
			}
			return Relate(g)->IsTouches(Dimension, g->Dimension);
		}

		bool Geometry::Intersects(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Intersects(g->EnvelopeInternal))
			{
				return false;
			}
			// optimizations for rectangle arguments
			if (IsRectangle)
			{
				return RectangleIntersects::Intersects(safe_cast<Polygon^>(this), g);
			}
			if (g->IsRectangle)
			{
				return RectangleIntersects::Intersects(safe_cast<Polygon^>(g), this);
			}
			return Relate(g)->IsIntersects();
		}

		bool Geometry::Crosses(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Intersects(g->EnvelopeInternal))
			{
				return false;
			}
			return Relate(g)->IsCrosses(Dimension, g->Dimension);
		}

		bool Geometry::Within(Geometry ^g)
		{
			return g->Contains(this);
		}

		bool Geometry::Overlaps(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Intersects(g->EnvelopeInternal))
			{
				return false;
			}
			return Relate(g)->IsOverlaps(Dimension, g->Dimension);
		}

		bool Geometry::Covers(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Contains(g->EnvelopeInternal))
			{
				return false;
			}

			// optimization for rectangle arguments
			if (IsRectangle)
			{
				return EnvelopeInternal->Contains(g->EnvelopeInternal);
			}

			return Relate(g)->IsCovers();
		}

		bool Geometry::CoveredBy(Geometry ^g)
		{
			return g->Covers(this);
		}

		bool Geometry::Relate(Geometry ^g, String ^intersectionPattern)
		{
			return Relate(g)->Matches(intersectionPattern);
		}

		IIntersectionMatrix ^Geometry::Relate(Geometry ^g)
		{
			CheckNotGeometryCollection(this);
			CheckNotGeometryCollection(g);

			return RelateOp::Relate(this, g);
		}

		bool Geometry::Equals(Geometry ^g)
		{
			// short-circuit test
			if (!EnvelopeInternal->Intersects(g->EnvelopeInternal))
			{
				return false;
			}
			return Relate(g)->IsEquals(Dimension, g->Dimension);
		}

		String ^Geometry::ToString()
		{
			return ToText();
		}

		String ^Geometry::ToText()
		{
			WKTWriter ^writer = gcnew WKTWriter();
			return writer->Write(this);
		}

		array<Byte> ^Geometry::ToBinary()
		{
			WKBWriter ^writer = gcnew WKBWriter();
			return writer->Write(this);
		}

		XmlReader ^Geometry::ToGMLFeature()
		{
			GMLWriter ^writer = gcnew GMLWriter();
			return writer->Write(this);
		}

		String ^Geometry::ExportToGML()
		{
			return ToGMLFeature()->ToString();
		}

		Geometry ^Geometry::ConvexHull()
		{
			return (gcnew ConvexHull(this))->GetConvexHull();
		}

		Geometry ^Geometry::Intersection(Geometry ^other)
		{
			CheckNotGeometryCollection(this);
			CheckNotGeometryCollection(other);

			return OverlayOp::Overlay(this, other, SpatialFunctions::Intersection);
		}

		void Geometry::UpdateEnvelope()
		{
			if (NumGeometries > 1)
			{
				for (int i = 0; i < NumGeometries; i++)
				{
					GetGeometryN(i)->UpdateEnvelope();
				}
			}
			else
			{
				ClearEnvelope();
				_envelope = ComputeEnvelopeInternal();
			}
		}

		void Geometry::ClearEnvelope()
		{
			_envelope = nullptr;
		}

		Geometry ^Geometry::Union(Geometry ^other)
		{
			CheckNotGeometryCollection(this);
			CheckNotGeometryCollection(other);

			return OverlayOp::Overlay(this, other, SpatialFunctions::Union);
		}

		Geometry ^Geometry::Difference(Geometry ^other)
		{
			CheckNotGeometryCollection(this);
			CheckNotGeometryCollection(other);

			return OverlayOp::Overlay(this, other, SpatialFunctions::Difference);
		}

		Geometry ^Geometry::SymmetricDifference(Geometry ^other)
		{
			CheckNotGeometryCollection(this);
			CheckNotGeometryCollection(other);

			return OverlayOp::Overlay(this, other, SpatialFunctions::SymDifference);
		}

		bool Geometry::EqualsExact(Geometry ^other)
		{
			return EqualsExact(other, 0);
		}

		Object ^Geometry::Clone()
		{
			Geometry ^clone = safe_cast<Geometry^>(MemberwiseClone());
			OnCopy(clone);
			return clone;
		}

		void Geometry::OnCopy(Geometry ^copy)
		{

		}

		int Geometry::CompareTo(Object ^o)
		{

			Geometry ^other = dynamic_cast<Geometry^>(o);
			if (other == nullptr)
			{
				Coordinate ^otherC = dynamic_cast<Coordinate^>(o);
				if (otherC == nullptr)
				{
					IEnvelope ^otherE = dynamic_cast<IEnvelope^>(o);
					if (otherE == nullptr)
					{
						throw gcnew ApplicationException("the specified object could not be treated like a geometry.");
					}
					other = dynamic_cast<Geometry^>(otherE->ToLinearRing());
				}
				else
				{
					other = gcnew Point(otherC);
				}

			}
			if (other != nullptr)
			{
				if (ClassSortIndex != other->ClassSortIndex)
				{
					return ClassSortIndex - other->ClassSortIndex;
				}
				if (IsEmpty && other->IsEmpty)
				{
					return 0;
				}
			}
			if (IsEmpty)
			{
				return -1;
			}
			if (other == nullptr)
			{
				return 1;
			}
			return other->IsEmpty ? 1 : CompareToSameClass(other);
		}

		bool Geometry::IsEquivalentClass(Geometry ^other)
		{
			return GetType()->FullName == other->GetType()->FullName;
		}

		void Geometry::CheckNotGeometryCollection(Geometry ^g)
		{
			if (g->GetType()->Name == "GeometryCollection" && g->GetType()->Namespace == GetType()->Namespace)
			{
				throw gcnew ArgumentException("This method does not support GeometryCollection arguments");
			}
		}

		int Geometry::Compare(ArrayList ^a, ArrayList ^b)
		{
			IEnumerator ^i = a->GetEnumerator();
			IEnumerator ^j = b->GetEnumerator();

			while (i->MoveNext() && j->MoveNext())
			{
				IComparable ^aElement = safe_cast<IComparable^>(i->Current);
				IComparable ^bElement = safe_cast<IComparable^>(j->Current);
				int comparison = aElement->CompareTo(bElement);

				if (comparison != 0)
				{
					return comparison;
				}
			}

			if (i->MoveNext())
			{
				return 1;
			}

			if (j->MoveNext())
			{
				return -1;
			}

			return 0;
		}

		bool Geometry::Equal(Coordinate ^a, Coordinate ^b, double tolerance)
		{
			if (tolerance == 0)
			{
				return a->Equals(b);
			}

			return a->Distance(b) <= tolerance;
		}

		int Geometry::ClassSortIndex::get()
		{
			for (int i = 0; i < SortedClasses->Length; i++)
			{
				if (GetType()->Equals(SortedClasses[i]))
				{
					return i;
				}
			}
			Assert::ShouldNeverReachHere("Class not supported: " + GetType()->FullName);
			return -1;
		}

		IPoint ^Geometry::CreatePointFromInternalCoord(Coordinate ^coord, Geometry ^exemplar)
		{
			Coordinate ^c = gcnew Coordinate(coord);
			TopoGraphicxGIS::Geometries::PrecisionModel ^prc = gcnew PrecisionModel(exemplar->PrecisionModel);
			prc->MakePrecise(c);

			return exemplar->Factory->CreatePoint(c);
		}

		bool Geometry::IsRectangle::get()
		{
			// Polygon overrides to check for actual rectangle
			return false;
		}

		Geometry ^Geometry::Boundary::get()
		{
			return boundary;
		}

		void Geometry::Boundary::set(Geometry ^value)
		{
			boundary = value;
		}

		Geometry ^Geometry::Buffer(double distance, int quadrantSegments, BufferStyles endCapStyle)
		{
			return BufferOp::Buffer(this, distance, quadrantSegments, endCapStyle);
		}

		Geometry ^Geometry::Buffer(double distance, int quadrantSegments)
		{
			return BufferOp::Buffer(this, distance, quadrantSegments);
		}

		Geometry ^Geometry::Buffer(double distance, BufferStyles endCapStyle)
		{
			return BufferOp::Buffer(this, distance, endCapStyle);
		}

		Geometry ^Geometry::Buffer(double distance)
		{
			return BufferOp::Buffer(this, distance);
		}

		IPoint ^Geometry::Centroid::get()
		{
			if (IsEmpty)
			{
				return nullptr;
			}

			Coordinate ^centPt;
			Dimensions dim = Dimension;

			switch (dim)
			{
				case Dimensions::Point:
				{
						CentroidPoint ^cent = gcnew CentroidPoint();
						cent->Add(this);
						centPt = cent->Centroid;
				}
					break;
				case Dimensions::Curve:
				{
						CentroidLine ^cent = gcnew CentroidLine();
						cent->Add(this);
						centPt = cent->Centroid;
				}
					break;
				default:
				{
						CentroidArea ^cent = gcnew CentroidArea();
						cent->Add(this);
						centPt = cent->Centroid;
				}
					break;
			}
			return gcnew Point(centPt);

		}

		bool Geometry::Contains(Geometry ^geom)
		{
			// short-circuit test
			if (!EnvelopeInternal->Contains(gcnew Envelope(geom->EnvelopeInternal)))
			{
				return false;
			}
			// optimizations for rectangle arguments
			if (IsRectangle)
			{
				return RectangleContains->Contains(safe_cast<Polygon^>(this), geom);
			}
			// general case
			return Relate(geom)->IsContains();
		}

		bool Geometry::Intersects(IEnvelope ^env)
		{
			return Intersects((gcnew Envelope(env))->ToPolygon());
		}

		bool Geometry::Intersects(double x, double y)
		{
			return Intersects(gcnew Point(x, y));
		}

		FeatureTypes Geometry::FeatureType::get()
		{
			return FeatureTypes::Unspecified;
		}
	}
}
