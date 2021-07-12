#include "Point.h"
#include "IGeometryFactory.h"
#include "ICoordinate.h"
#include "ICoordinateFilter.h"
#include "IGeometryFilter.h"
#include "IGeometryComponentFilter.h"
#include "IEnvelope.h"
#include "CoordinateMismatchException.h"
#include "IGeometry.h"

using namespace System;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Point::Point()
		{



		}

		Point::Point(IGeometryFactory ^factory) : Geometry(factory)
		{

		}

		Point::Point(Coordinate ^coordinate) : Point(coordinate, gcnew GeometryFactory())
		{
		}

		Point::Point(ICoordinate ^coordinate) : Point(gcnew Coordinate(coordinate), gcnew GeometryFactory())
		{
		}

		Point::Point(Coordinate ^coordinate, IGeometryFactory ^factory) : Geometry(factory)
		{
			_coordinate = coordinate;
			// SelectShapeType();
		}

		Point::Point(double x, double y, double z) : Point(gcnew Coordinate(x, y, z), DefaultFactory)
		{
		}

		Point::Point(double x, double y) : Point(gcnew Coordinate(x, y), DefaultFactory)
		{
		}

		void Point::Apply(ICoordinateFilter ^filter)
		{
			if (IsEmpty)
			{
				return;
			}
			filter->Filter(Coordinate);
		}

		void Point::Apply(IGeometryFilter ^filter)
		{
			filter->Filter(this);
		}

		void Point::Apply(IGeometryComponentFilter ^filter)
		{
			filter->Filter(this);
		}

		void Point::OnCopy(Geometry ^copy)
		{
			  Geometry::OnCopy(copy);
			 Point ^p = dynamic_cast<Point^>(copy);
			 if (p != nullptr)
			 {
				 p->_coordinate = _coordinate->Copy();
			 }
		}

		int Point::CompareToSameClass(Object ^other)
		{
			Point ^point = safe_cast<Point^>(other);
			return Coordinate->CompareTo(point->Coordinate);
		}

		Coordinate ^Point::ClosestPoint(Coordinate ^testPoint)
		{
			return _coordinate;
		}

		IEnvelope ^Point::ComputeEnvelopeInternal()
		{
			if (IsEmpty)
			{
				return gcnew Envelope();
			}
			return gcnew Envelope(Coordinate->X, Coordinate->X, Coordinate->Y, Coordinate->Y);
		}

		double Point::Distance(Coordinate ^coord)
		{
			double dX = X - coord->X;
			double dY = Y - coord->Y;
			return Math::Sqrt(dX * dX - dY * dY);
		}

		double Point::HyperDistance(Coordinate ^coordinate)
		{
			if (coordinate->NumOrdinates != NumOrdinates)
			{
				throw gcnew CoordinateMismatchException();
			}
			double sqrDist = 0;
			array<double> ^vals = coordinate->ToArray();
			for (int i = 0; i < NumOrdinates; i++)
			{
				double diff = vals[i] - Coordinate[i];
				sqrDist += diff * diff;
			}
			return Math::Sqrt(sqrDist);
		}

		bool Point::Equals2D(Coordinate ^coord)
		{
			if (X == coord->X && Y == coord->Y)
			{
				return true;
			}
			return false;
		}

		bool Point::Equals3D(Coordinate ^coord)
		{
			if (X == coord->X && Y == coord->Y && Z == coord->Z)
			{
				return true;
			}
			return false;
		}

		bool Point::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}
			if (IsEmpty && other->IsEmpty)
			{
				return true;
			}
			return Equal(gcnew Coordinate(other->Coordinate), Coordinate, tolerance);
		}

		void Point::Normalize()
		{
		}

		double Point::default::get(int index)
		{
			return _coordinate[index];
		}

		void Point::default::set(int index, double value)
		{
			_coordinate[index] = value;
		}

		IGeometry ^Point::Boundary::get()
		{
			return Factory->CreateGeometryCollection(nullptr);
		}

		Dimensions Point::BoundaryDimension::get()
		{
			return Dimensions::False;
		}

		Coordinate ^Point::Coordinate::get()
		{
			return _coordinate;
		}

		IList<Coordinate^> ^Point::Coordinates::get()
		{
			return gcnew List<Coordinate^>(gcnew array<Coordinate^> {_coordinate});
		}

		void Point::Coordinates::set(IList<Coordinate^> ^value)
		{
			_coordinate = value[0];
		}

		Dimensions Point::Dimension::get()
		{
			return Dimensions::Point;
		}

		int Point::NumOrdinates::get()
		{
			return _coordinate->NumOrdinates;
		}

		array<double> ^Point::ToArray()
		{
			return _coordinate->ToArray();
		}

		IEnvelope ^Point::Envelope::get()
		{
			return gcnew Envelope(X, X, Y, Y);
		}

		FeatureTypes Point::FeatureType::get()
		{
			return FeatureTypes::Point;
		}

		String ^Point::GeometryType::get()
		{
			return "Point";
		}

		bool Point::IsEmpty::get()
		{
			return Coordinate == nullptr;
		}

		bool Point::IsSimple::get()
		{
			return true;
		}

		bool Point::IsValid::get()
		{
			return true;
		}

		double Point::M::get()
		{
			if (Coordinate == nullptr)
			{
				throw gcnew ArgumentOutOfRangeException();
			}
			return Coordinate->M;
		}

		void Point::M::set(double value)
		{
			Coordinate ^c = Coordinate;
			c->M = value;

		}

		int Point::NumPoints::get()
		{
			return IsEmpty ? 0 : 1;
		}

		array<double> ^Point::Values::get()
		{
			return _coordinate->ToArray();
		}

		void Point::Values::set(array<double> ^value)
		{
			_coordinate = gcnew Coordinate(value);
		}

		int Point::RecordNumber::get()
		{
			return _recordNumber;
		}

		void Point::RecordNumber::set(int value)
		{
			_recordNumber = value;
		}

		double Point::X::get()
		{
			if (Coordinate == nullptr)
			{
				throw gcnew ArgumentOutOfRangeException();
			}
			return Coordinate->X;
		}

		void Point::X::set(double value)
		{
			if (_coordinate == nullptr)
			{
				_coordinate = gcnew Coordinate(0, 0);
			}
			_coordinate->X = value;
		}

		double Point::Y::get()
		{
			if (Coordinate == nullptr)
			{
				throw gcnew ArgumentOutOfRangeException();
			}
			return Coordinate->Y;
		}

		void Point::Y::set(double value)
		{
			if (_coordinate == nullptr)
			{
				_coordinate = gcnew Coordinate(0, 0);
			}
			_coordinate->Y = value;

		}

		double Point::Z::get()
		{
			if (Coordinate == nullptr)
			{
				throw gcnew ArgumentOutOfRangeException();
			}
			return Coordinate->Z;
		}

		void Point::Z::set(double value)
		{
			if (_coordinate == nullptr)
			{
				_coordinate = gcnew Coordinate(0, 0, 0);
			}
			_coordinate->Z = value;
		}
	}
}
