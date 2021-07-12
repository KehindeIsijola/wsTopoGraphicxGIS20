#include "Polygon.h"
#include "ILinearRing.h"
#include "IGeometryFactory.h"
#include "LinearRing.h"
#include "PolygonException.h"
#include "IBasicPolygon.h"
#include "ICoordinateFilter.h"
#include "IGeometryFilter.h"
#include "IGeometryComponentFilter.h"
#include "IEnvelope.h"
#include "IGeometry.h"
#include "Point.h"
#include "ILineString.h"
#include "CoordinateArrays.h"
#include "IBasicLineString.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Analysis::Topology::Algorithm;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		Polygon::Polygon(ILinearRing ^shell, IGeometryFactory ^factory) : Polygon(shell, nullptr, factory)
		{
		}

		Polygon::Polygon(ILinearRing ^shell) : Polygon(shell, nullptr, DefaultFactory)
		{
		}

		Polygon::Polygon(IEnumerable<Coordinate^> ^shell) : Polygon(gcnew LinearRing(shell))
		{

		}

		Polygon::Polygon(ILinearRing ^shell, array<ILinearRing^> ^holes) : Polygon(shell, holes, DefaultFactory)
		{
		}

		Polygon::Polygon(ILinearRing ^inShell, array<ILinearRing^> ^inHoles, IGeometryFactory ^factory) : Geometry(factory)
		{
			if (inShell == nullptr)
			{
				inShell = Factory->CreateLinearRing(nullptr);
			}
			if (inHoles == nullptr)
			{
				inHoles = gcnew array<LinearRing^> { };
			}
			if (HasNullElements(inHoles))
			{
				throw gcnew PolygonException(MessageStrings::PolygonException_HoleElementNull);
			}
			if (inShell->IsEmpty && HasNonEmptyElements(inHoles))
			{
				throw gcnew PolygonException(MessageStrings::PolygonException_ShellEmptyButHolesNot);
			}
			_shell = inShell;
			_holes = inHoles;
		}

		Polygon::Polygon(IBasicPolygon ^polygonBase) : Geometry(DefaultFactory)
		{
			SetHoles(polygonBase->Holes);

			LinearRing ^shell = gcnew LinearRing(polygonBase->Shell);
			if (HasNullElements(_holes))
			{
				throw gcnew PolygonException(MessageStrings::PolygonException_HoleElementNull);
			}
			if (shell->IsEmpty && HasNonEmptyElements(_holes))
			{
				throw gcnew PolygonException(MessageStrings::PolygonException_ShellEmptyButHolesNot);
			}
			_shell = shell;


		}

		void Polygon::Apply(ICoordinateFilter ^filter)
		{
			_shell->Apply(filter);
			for (int i = 0; i < _holes->Length; i++)
			{
				_holes[i]->Apply(filter);
			}
		}

		void Polygon::Apply(IGeometryFilter ^filter)
		{
			filter->Filter(this);
		}

		void Polygon::Apply(IGeometryComponentFilter ^filter)
		{
			filter->Filter(this);
			_shell->Apply(filter);
			for (int i = 0; i < _holes->Length; i++)
			{
				_holes[i]->Apply(filter);
			}
		}

		void Polygon::OnCopy(Geometry ^copy)
		{
			Geometry::OnCopy(copy);
			Polygon ^poly = dynamic_cast<Polygon^>(copy);
			if (poly == nullptr)
			{
				return;
			}
			poly->Shell = _shell->Copy();
			poly->Holes = gcnew array<ILinearRing^>(_holes->Length);
			for (int i = 0; i < _holes->Length; i++)
			{
				poly->Holes[i] = Holes[i]->Copy();
			}
		}

		int Polygon::CompareToSameClass(Object ^o)
		{
			ILinearRing ^thisShell = _shell;
			ILinearRing ^otherShell = (safe_cast<IPolygon^>(o))->Shell;
			return thisShell->CompareToSameClass(otherShell);
		}

		IEnvelope ^Polygon::ComputeEnvelopeInternal()
		{
			return _shell->EnvelopeInternal;
		}

		void Polygon::ClearEnvelope()
		{
			_shell->ClearEnvelope();
			for each (ILinearRing ^ring in Holes)
			{
				ring->ClearEnvelope();
			}
		}

		IGeometry ^Polygon::ConvexHull()
		{
			return _shell->ConvexHull();
		}

		bool Polygon::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}
			Polygon ^otherPolygon = safe_cast<Polygon^>(other);
			IGeometry ^thisShell = _shell;
			IGeometry ^otherPolygonShell = otherPolygon->Shell;
			if (!thisShell->EqualsExact(otherPolygonShell, tolerance))
			{
				return false;
			}
			if (_holes->Length != otherPolygon->Holes->Length)
			{
				return false;
			}
			if (_holes->Length != otherPolygon->Holes->Length)
			{
				return false;
			}
			for (int i = 0; i < _holes->Length; i++)
			{
				if (!_holes[i]->EqualsExact(otherPolygon->Holes[i], tolerance))
				{
					return false;
				}
			}
			return true;
		}

		Coordinate ^Polygon::ClosestPoint(Coordinate ^testPoint)
		{
			// For a point outside the polygon, it must be closer to the shell than
			// any holes.
			if (Intersects(gcnew Point(testPoint)) == false)
			{
				return _shell->ClosestPoint(testPoint);
			}

			Coordinate ^closest = _shell->ClosestPoint(testPoint);
			double dist = testPoint->Distance(closest);
			for each (ILinearRing ^ring in Holes)
			{
				Coordinate ^temp = ring->ClosestPoint(testPoint);
				double tempDist = testPoint->Distance(temp);
				if (tempDist >= dist)
				{
					continue;
				}
				dist = tempDist;
				closest = temp;
			}
			return closest;
		}

		ILineString ^Polygon::GetInteriorRingN(int n)
		{
			return _holes[n];
		}

		void Polygon::Normalize()
		{
			Normalize(_shell, true);
			for each (LinearRing ^hole in _holes)
			{
				Normalize(hole, false);
			}
			Array::Sort(Holes);
		}

		void Polygon::Normalize(ILinearRing ^ring, bool clockwise)
		{
			if (ring->IsEmpty)
			{
				return;
			}
			array<Coordinate^> ^uniqueCoordinates = gcnew array<Coordinate^>(ring->Coordinates->Count - 1);
			for (int i = 0; i < uniqueCoordinates->Length; i++)
			{
				uniqueCoordinates[i] = ring->Coordinates[i];
			}
			Coordinate ^minCoordinate = CoordinateArrays::MinCoordinate(uniqueCoordinates);
			CoordinateArrays::Scroll(uniqueCoordinates, minCoordinate);
			List<Coordinate^> ^result = gcnew List<Coordinate^>();
			for (int i = 0; i < uniqueCoordinates->Length; i++)
			{
				result->Add(ring->Coordinates[i]);
			}
			result->Add(uniqueCoordinates[0]->Copy());
			ring->Coordinates = result;
			if (CGAlgorithms::IsCounterClockwise(ring->Coordinates) == clockwise)
			{
				ring->Coordinates.Reverse();
			}
		}

		double Polygon::Area::get()
		{
			double area = 0.0;
			area += Math::Abs(CGAlgorithms::SignedArea(_shell->Coordinates));
			for (int i = 0; i < _holes->Length; i++)
			{
				area -= Math::Abs(CGAlgorithms::SignedArea(_holes[i]->Coordinates));
			}
			return area;
		}

		IGeometry ^Polygon::Boundary::get()
		{
			if (IsEmpty)
			{
				return Factory->CreateGeometryCollection(nullptr);
			}
			array<ILinearRing^> ^rings = gcnew array<ILinearRing^>(_holes->Length + 1);
			rings[0] = _shell;
			for (int i = 0; i < _holes->Length; i++)
			{
				rings[i + 1] = _holes[i];
			}
			if (rings->Length <= 1)
			{
				return Factory->CreateLinearRing(rings[0]->Coordinates);
			}
			return Factory->CreateMultiLineString(rings);
		}

		Dimensions Polygon::BoundaryDimension::get()
		{
			return Dimensions::Curve;
		}

		Coordinate ^Polygon::Coordinate::get()
		{
			return _shell->Coordinate;
		}

		IList<Coordinate^> ^Polygon::Coordinates::get()
		{
			if (IsEmpty)
			{
				return gcnew array<Coordinate^> { };
			}

			List<Coordinate^> ^result = gcnew List<Coordinate^>();
			result->AddRange(Shell->Coordinates);
			for each (auto ring in Holes)
			{
				result->AddRange(ring->Coordinates);
			}
			return result;
		}

		void Polygon::Coordinates::set(IList<Coordinate^> ^value)
		{
			// Sets the coordinates of the shell and doesn't change holes
			Shell->Coordinates = value;

		}

		Dimensions Polygon::Dimension::get()
		{
			return Dimensions::Surface;
		}

		IBasicLineString ^Polygon::ExteriorRing::get()
		{
			return _shell;
		}

		FeatureTypes Polygon::FeatureType::get()
		{
			return FeatureTypes::Polygon;
		}

		String ^Polygon::GeometryType::get()
		{
			return "Polygon";
		}

		array<ILinearRing^> ^Polygon::Holes::get()
		{
			return _holes;
		}

		void Polygon::Holes::set(array<ILinearRing^> ^value)
		{
			_holes = value;
		}

		ICollection<IBasicLineString^> ^Polygon::IBasicPolygon_Holes::get()
		{
			return _holes;
		}

		void Polygon::IBasicPolygon_Holes::set(ICollection<IBasicLineString^> ^value)
		{
			SetHoles(value);
		}

		void Polygon::SetHoles(ICollection<IBasicLineString^> ^holeData)
		{
			if (holeData == nullptr || holeData->Count == 0)
			{
				_holes = gcnew array<ILinearRing^>{ };
				return;
			}
			_holes = dynamic_cast<array<ILinearRing^>^>(holeData);
			if (_holes != nullptr)
			{
				return;
			}

			List<ILinearRing^> ^rings = gcnew List<ILinearRing^>();
			for each (IBasicLineString ^linestring in holeData)
			{
				rings->Add(gcnew LinearRing(dynamic_cast<ILineString^>(FromBasicGeometry(linestring))));
			}
			_holes = rings->ToArray();
		}

		bool Polygon::IsEmpty::get()
		{
			return _shell->IsEmpty;
		}

		bool Polygon::IsRectangle::get()
		{
			if (NumHoles != 0)
			{
				return false;
			}
			if (_shell == nullptr)
			{
				return false;
			}
			if (_shell->NumPoints != 5)
			{
				return false;
			}

			// check vertices have correct values
			IList<Coordinate^> ^seq = _shell->Coordinates;
			IEnvelope ^env = EnvelopeInternal;
			for (int i = 0; i < 5; i++)
			{
				Coordinate ^coord = seq[i];
				double x = coord->X;
				if (!(x == env->Minimum->X || x == env->Maximum->X))
				{
					return false;
				}

				double y = coord->Y;
				if (!(y == env->Minimum->Y || y == env->Maximum->Y))
				{
					return false;
				}
			}

			// check vertices are in right order
			double prevX = seq[0]->X;
			double prevY = seq[0]->Y;
			for (int i = 1; i <= 4; i++)
			{
				double x = seq[i]->X;
				double y = seq[i]->Y;

				bool xChanged = x != prevX;
				bool yChanged = y != prevY;

				if (xChanged == yChanged)
				{
					return false;
				}

				prevX = x;
				prevY = y;
			}
			return true;
		}

		bool Polygon::IsSimple::get()
		{
			return true;
		}

		double Polygon::Length::get()
		{
			double len = 0.0;
			len += _shell->Length;
			for each (ILinearRing ^ring in Holes)
			{
				len += ring->Length;
			}
			return len;
		}

		int Polygon::NumHoles::get()
		{
			return _holes->Length;
		}

		int Polygon::NumPoints::get()
		{
			int numPoints = _shell->NumPoints;
			for (int i = 0; i < _holes->Length; i++)
			{
				numPoints += _holes[i]->NumPoints;
			}
			return numPoints;
		}

		ILinearRing ^Polygon::Shell::get()
		{
			return _shell;
		}

		void Polygon::Shell::set(ILinearRing ^value)
		{
			_shell = value;
		}

		IBasicLineString ^Polygon::IBasicPolygon_Shell::get()
		{
			return _shell;
		}

		void Polygon::IBasicPolygon_Shell::set(IBasicLineString ^value)
		{
			SetShell(value);
		}

		void Polygon::SetShell(IBasicLineString ^basicShell)
		{
			if (basicShell == nullptr)
			{
				_shell = nullptr;
				return;
			}
			ILinearRing ^ring = dynamic_cast<ILinearRing^>(basicShell);
			if (ring == nullptr)
			{
				_shell = gcnew LinearRing(basicShell);
			}

		}
	}
}
