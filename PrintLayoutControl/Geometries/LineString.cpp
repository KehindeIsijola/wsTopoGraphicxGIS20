#include "LineString.h"
#include "IGeometryFactory.h"
#include "IBasicLineString.h"
#include "ICoordinate.h"
#include "ICoordinateFilter.h"
#include "IGeometryFilter.h"
#include "IGeometryComponentFilter.h"
#include "IEnvelope.h"
#include "Envelope.h"
#include "IGeometry.h"
#include "LineSegment.h"
#include "IPoint.h"
#include "Point.h"
#include "MultiPoint.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
using namespace TopoGraphicxGIS::Analysis::Topology::Operation;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		LineString::LineString(IList<Coordinate^> ^points, IGeometryFactory ^factory) : Geometry(factory)
		{
			if (points == nullptr)
			{
				points = gcnew array<Coordinate^> { };
			}
			if (points->Count == 1)
			{
				throw gcnew ArgumentException("point array must contain 0 or > 1 elements");
			}
			_points = points;
		}

		LineString::LineString(IList<Coordinate^> ^points) : Geometry(DefaultFactory)
		{
			if (points == nullptr)
			{
				points = gcnew array<Coordinate^> { };
			}
			if (points->Count == 1)
			{
				throw gcnew ArgumentException("point array must contain 0 or >1 elements");
			}
			_points = points;
		}

		LineString::LineString(IBasicLineString ^lineStringBase) : Geometry(DefaultFactory)
		{
			if (lineStringBase->NumPoints == 0)
			{
				_points = gcnew array<Coordinate^> { };
			}
			if (lineStringBase->NumPoints == 1)
			{
				throw gcnew ArgumentException("point array must contain 0 or > 1 elements");
			}
			_points = lineStringBase->Coordinates;
		}

		LineString::LineString(IBasicLineString ^lineString, IGeometryFactory ^factory) : Geometry(factory)
		{
			if (lineString->Coordinates == nullptr)
			{
				_points = gcnew array<Coordinate^> { };
			}
			if (lineString->NumPoints == 1)
			{
				throw gcnew ArgumentException("point array must contain 0 or >1 elements");
			}
			_points = lineString->Coordinates;
		}

		LineString::LineString(IGeometryFactory ^factory) : Geometry(factory)
		{
			_points = gcnew array<Coordinate^>{};
		}

		LineString::LineString(IEnumerable<Coordinate^> ^coordinates) : Geometry(DefaultFactory)
		{
			if (coordinates == nullptr)
			{
				_points = gcnew List<Coordinate^>();
				return;
			}
			_points = dynamic_cast<IList<Coordinate^>^>(coordinates);
			if (_points != nullptr)
			{
				return;
			}
			_points = gcnew List<Coordinate^>();
			for each (Coordinate ^c in coordinates)
			{
				_points->Add(c);
			}
		}

		LineString::LineString(IEnumerable<ICoordinate^> ^coordinates) : Geometry(DefaultFactory)
		{
			if (coordinates == nullptr)
			{
				_points = gcnew List<Coordinate^>();
				return;
			}
			_points = dynamic_cast<IList<Coordinate^>^>(coordinates);
			if (_points != nullptr)
			{
				return;
			}
			_points = gcnew List<Coordinate^>();
			for each (ICoordinate ^c in coordinates)
			{
				_points->Add(gcnew Coordinate(c));
			}
		}

		void LineString::Apply(ICoordinateFilter ^filter)
		{
			for each (Coordinate ^c in _points)
			{
				filter->Filter(c);
			}
		}

		void LineString::Apply(IGeometryFilter ^filter)
		{
			filter->Filter(this);
		}

		void LineString::Apply(IGeometryComponentFilter ^filter)
		{
			filter->Filter(this);
		}

		int LineString::CompareToSameClass(Object ^o)
		{
			LineString ^line = dynamic_cast<LineString^>(o);
			// MD - optimized implementation
			int i = 0;
			int j = 0;
			if (line != nullptr)
			{
				while (i < _points->Count && j < line->_points->Count)
				{
					int comparison = _points[i]->CompareTo(line->_points[j]);
					if (comparison != 0)
					{
						return comparison;
					}
					i++;
					j++;
				}
			}
			if (i < _points->Count)
			{
				return 1;
			}
			if (line != nullptr)
			{
				if (j < line->_points->Count)
				{
					return -1;
				}
			}
			return 0;
		}

		IEnvelope ^LineString::ComputeEnvelopeInternal()
		{
			if (IsEmpty)
			{
				return gcnew Envelope();
			}

			//Convert to array, then access array directly, to avoid the function-call overhead
			//of calling Getter millions of times. ToArray may be inefficient for
			//non-BasicCoordinateSequence CoordinateSequences. [Jon Aquino]

			double minx = _points[0]->X;
			double miny = _points[0]->Y;
			double maxx = _points[0]->X;
			double maxy = _points[0]->Y;
			for (int i = 1; i < _points->Count; i++)
			{
				minx = minx < _points[i]->X ? minx : _points[i]->X;
				maxx = maxx > _points[i]->X ? maxx : _points[i]->X;
				miny = miny < _points[i]->Y ? miny : _points[i]->Y;
				maxy = maxy > _points[i]->Y ? maxy : _points[i]->Y;
			}
			return gcnew Envelope(minx, maxx, miny, maxy);
		}

		void LineString::OnCopy(Geometry ^copy)
		{
			 Geometry::OnCopy(copy);
			LineString ^ls = dynamic_cast<LineString^>(copy);
			if (ls == nullptr)
			{
				return;
			}
			ls->Coordinates = gcnew List<Coordinate^>();
			for each (Coordinate ^coordinate in _points)
			{
				ls->Coordinates->Add(coordinate);
			}
		}

		bool LineString::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}

			LineString ^otherLineString = safe_cast<LineString^>(other);
			if (_points->Count != otherLineString->_points->Count)
			{
				return false;
			}

			for (int i = 0; i < _points->Count; i++)
			{
				if (!Equal(gcnew Coordinate(_points[i]), otherLineString->_points[i], tolerance))
				{
					return false;
				}
			}
			return true;
		}

		Coordinate ^LineString::ClosestPoint(Coordinate ^testPoint)
		{
			Coordinate ^closest = Coordinate;
			double dist = double::MaxValue;
			for (int i = 0; i < _points->Count - 1; i++)
			{
				LineSegment ^s = gcnew LineSegment(_points[i], _points[i + 1]);
				Coordinate ^temp = s->ClosestPoint(testPoint);
				double tempDist = testPoint->Distance(temp);
				if (tempDist < dist)
				{
					dist = tempDist;
					closest = temp;
				}
			}
			return closest;
		}

		Coordinate ^LineString::GetCoordinateN(int n)
		{
			return _points[n];
		}

		IPoint ^LineString::GetPointN(int n)
		{
			return gcnew Point(_points[n]);
		}

		bool LineString::IsCoordinate(Coordinate ^pt)
		{
			Coordinate ^Coord = gcnew Coordinate(pt);
			for (int i = 0; i < _points->Count; i++)
			{
				if (Coord == _points[i])
				{
					return true;
				}
			}
			return false;
		}

		bool LineString::IsEquivalentClass(IGeometry ^other)
		{
			return dynamic_cast<LineString^>(other) != nullptr;
		}

		void LineString::Normalize()
		{
			for (int i = 0; i < _points->Count / 2; i++)
			{
				int j = _points->Count - 1 - i;
				// skip equal points on both ends
				if (!_points[i]->Equals(_points[j]))
				{
					if (_points[i]->CompareTo(_points[j]) > 0)
					{
						_points->Reverse();
					}
					return;
				}
			}
		}

		ILineString ^LineString::Offset(double distance)
		{
			if (distance == 0)
			{
				return this->Copy();
			}

			throw gcnew NotImplementedException("This is not yet implemented");

			// The problem with drawing it segment by segment is that segments further down can
			// interfere with the propper pathway.  Trying to clip the boundary of the buffer instead.

			// The problem with doing a buffer is that you are always left with an outer polygon, 
			// and complex shapes will produce "unioned" buffer results that are incorrect from
			// the standpoint of drawing an offset.

		}

		ILineString ^LineString::Reverse()
		{
			List<Coordinate^> ^result = Coordinates->CloneList();
			result->Reverse();
			return gcnew LineString(result);
		}

		double LineString::Angle::get()
		{
			double deltaX = EndPoint->X - StartPoint->X;
			double deltaY = EndPoint->Y - StartPoint->Y;
			double length = Math::Sqrt(deltaX * deltaX + deltaY * deltaY);
			double angleRAD = Math::Asin(Math::Abs(EndPoint->Y - StartPoint->Y) / length);
			double angle = (angleRAD * 180) / Math::PI;

			if (((StartPoint->X < EndPoint->X) && (StartPoint->Y > EndPoint->Y)) || ((StartPoint->X > EndPoint->X) && (StartPoint->Y < EndPoint->Y)))
			{
				angle = 360 - angle;
			}
			return angle;
		}

		IGeometry ^LineString::Boundary::get()
		{
			if (IsEmpty)
			{
				return Factory->CreateGeometryCollection(nullptr);
			}
			if (IsClosed)
			{
				return MultiPoint::Empty;
			}
			return Factory->CreateMultiPoint(gcnew array<Coordinate^> {StartPoint->Coordinate, EndPoint->Coordinate});
		}

		Dimensions LineString::BoundaryDimension::get()
		{
			if (IsClosed)
			{
				return Dimensions::False;
			}
			return Dimensions::Point;
		}

		Coordinate ^LineString::Coordinate::get()
		{
			if (IsEmpty)
			{
				return nullptr;
			}
			return _points->First();
		}

		IList<Coordinate^> ^LineString::Coordinates::get()
		{
			return _points;
		}

		void LineString::Coordinates::set(IList<Coordinate^> ^value)
		{
			_points = value;
		}

		int LineString::Count::get()
		{
			return _points->Count;
		}

		Dimensions LineString::Dimension::get()
		{
			return Dimensions::Curve;
		}

		IPoint ^LineString::EndPoint::get()
		{
			if (IsEmpty)
			{
				return nullptr;
			}
			return GetPointN(NumPoints - 1);
		}

		FeatureTypes LineString::FeatureType::get()
		{
			return FeatureTypes::Line;
		}

		String ^LineString::GeometryType::get()
		{
			return "LineString";
		}

		bool LineString::IsClosed::get()
		{
			if (IsEmpty)
			{
				return false;
			}
			return (gcnew Coordinate(GetCoordinateN(0)))->Equals2D(GetCoordinateN(NumPoints - 1));
		}

		bool LineString::IsEmpty::get()
		{
			return _points->Count == 0;
		}

		bool LineString::IsRing::get()
		{
			return IsClosed && IsSimple;
		}

		bool LineString::IsSimple::get()
		{
			return (gcnew IsSimpleOp())->IsSimple(this);
		}

		double LineString::Length::get()
		{
			return CGAlgorithms->Length(_points);
		}

		int LineString::NumPoints::get()
		{
			return _points->Count;
		}

		IPoint ^LineString::StartPoint::get()
		{
			if (IsEmpty)
			{
				return nullptr;
			}
			return GetPointN(0);
		}

		Coordinate ^LineString::default::get(int n)
		{
			return _points[n];
		}

		void LineString::default::set(int n, Coordinate ^value)
		{
			_points[n] = value;
		}
	}
}
