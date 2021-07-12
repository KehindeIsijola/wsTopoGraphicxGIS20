#include "GeometryCollection.h"
#include "IGeometry.h"
#include "IGeometryFactory.h"
#include "IBasicGeometry.h"
#include "IBasicPolygon.h"
#include "Polygon.h"
#include "IBasicPoint.h"
#include "Point.h"
#include "IBasicLineString.h"
#include "LineString.h"
#include "ICoordinateFilter.h"
#include "IGeometryFilter.h"
#include "IGeometryComponentFilter.h"
#include "IEnvelope.h"
#include "GeometryCollectionEnumerator.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Analysis::Topology::Utilities;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		GeometryCollection::GeometryCollection(array<IGeometry^> ^inGeometries) : GeometryCollection(inGeometries, DefaultFactory)
		{
		}

		GeometryCollection::GeometryCollection() : Geometry(DefaultFactory)
		{

		}

		GeometryCollection::GeometryCollection(IGeometryFactory ^factory) : Geometry(factory)
		{
		}

		GeometryCollection::GeometryCollection(array<IGeometry^> ^inGeometries, IGeometryFactory ^factory) : Geometry(factory)
		{
			if (inGeometries == nullptr)
			{
				inGeometries = gcnew array<IGeometry^> { };
			}
			if (HasNullElements(inGeometries))
			{
				throw gcnew ArgumentException("geometries must not contain null elements");
			}
			_geometries = inGeometries;
		}

		GeometryCollection::GeometryCollection(IBasicGeometry ^inGeometry, IGeometryFactory ^inFactory) : Geometry(inFactory)
		{

			if (inGeometry == nullptr)
			{
				_geometries = gcnew array<IGeometry^> { };
				return;
			}

			IBasicPolygon ^pg = dynamic_cast<IBasicPolygon^>(inGeometry->GetBasicGeometryN(0));
			if (pg != nullptr)
			{
				_geometries = gcnew array<IGeometry^>(inGeometry->NumGeometries);
				for (int iGeom = 0; iGeom < inGeometry->NumGeometries; iGeom++)
				{
					pg = dynamic_cast<IBasicPolygon^>(inGeometry->GetBasicGeometryN(iGeom));
					_geometries[iGeom] = gcnew Polygon(pg);
				}
				return;
			}
			IBasicPoint ^pt = dynamic_cast<IBasicPoint^>(inGeometry->GetBasicGeometryN(0));
			if (pt != nullptr)
			{
				_geometries = gcnew array<IGeometry^>(inGeometry->NumGeometries);
				for (int iGeom = 0; iGeom < inGeometry->NumGeometries; iGeom++)
				{
					pt = dynamic_cast<IBasicPoint^>(inGeometry->GetBasicGeometryN(iGeom));
					_geometries[iGeom] = gcnew Point(pt);
				}
				return;
			}
			IBasicLineString ^ls = dynamic_cast<IBasicLineString^>(inGeometry->GetBasicGeometryN(0));
			if (ls != nullptr)
			{
				_geometries = gcnew array<IGeometry^>(inGeometry->NumGeometries);
				for (int iGeom = 0; iGeom < inGeometry->NumGeometries; iGeom++)
				{
					ls = dynamic_cast<IBasicLineString^>(inGeometry->GetBasicGeometryN(iGeom));
					_geometries[iGeom] = gcnew LineString(ls);
				}
				return;
			}
		}

		GeometryCollection::GeometryCollection(IEnumerable<IBasicGeometry^> ^baseGeometries, IGeometryFactory ^factory) : Geometry(factory)
		{
			if (baseGeometries == nullptr)
			{
				return; // Don't set up the geometries array
			}
			int count = baseGeometries->Count();

			if (_geometries == nullptr)
			{
				_geometries = gcnew array<IGeometry^>(count);
			}
			if (HasNullElements(baseGeometries))
			{
				throw gcnew ArgumentException("geometries must not contain null elements");
			}

			int index = 0;
			for each (IBasicGeometry ^baseGeometry in baseGeometries)
			{
				_geometries[index] = FromBasicGeometry(baseGeometry);
				index = index + 1;
			}

		}

		Coordinate ^GeometryCollection::Coordinate::get()
		{
			if (IsEmpty)
			{
				return nullptr;
			}
			return _geometries[0]->Coordinate;
		}

		IList<Coordinate^> ^GeometryCollection::Coordinates::get()
		{
			IList<Coordinate^> ^coordinates = gcnew array<Coordinate^>(NumPoints);
			int k = -1;
			for (int i = 0; i < _geometries->Length; i++)
			{
				IList<Coordinate^> ^childCoordinates = _geometries[i]->Coordinates;
				for (int j = 0; j < childCoordinates->Count; j++)
				{
					k++;
					coordinates[k] = childCoordinates[j];
				}
			}
			return coordinates;
		}

		void GeometryCollection::Coordinates::set(IList<Coordinate^> ^value)
		{
			// Make the assumption that we are setting only the first geometry coordinates?
			if (_geometries->Length < 1)
			{
				return;
			}
			_geometries[0]->Coordinates = value;
		}

		Coordinate ^GeometryCollection::ClosestPoint(Coordinate ^testPoint)
		{
			// For a point outside the polygon, it must be closer to the shell than
			// any holes.
			Coordinate ^closest = nullptr;
			double dist = double::MaxValue;
			for each (IGeometry ^geometry in Geometries)
			{
				Coordinate ^temp = geometry->ClosestPoint(testPoint);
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

		bool GeometryCollection::IsEmpty::get()
		{
			for (int i = 0; i < _geometries->Length; i++)
			{
				if (!_geometries[i]->IsEmpty)
				{
					return false;
				}
			}
			return true;
		}

		Dimensions GeometryCollection::Dimension::get()
		{
			Dimensions dimension = Dimensions::False;
			for (int i = 0; i < _geometries->Length; i++)
			{
				dimension = safe_cast<Dimensions>(Math::Max(safe_cast<int>(dimension), safe_cast<int>(_geometries[i]->Dimension)));
			}
			return dimension;
		}

		Dimensions GeometryCollection::BoundaryDimension::get()
		{
			Dimensions dimension = Dimensions::False;
			for (int i = 0; i < _geometries->Length; i++)
			{
				dimension = safe_cast<Dimensions>(Math::Max(safe_cast<int>(dimension), safe_cast<int>((safe_cast<Geometry^>(_geometries[i]))->BoundaryDimension)));
			}
			return dimension;
		}

		int GeometryCollection::NumGeometries::get()
		{
			return _geometries->Length;
		}

		IGeometry ^GeometryCollection::GetGeometryN(int n)
		{
			return _geometries[n];
		}

		IBasicGeometry ^GeometryCollection::GetBasicGeometryN(int index)
		{
			return _geometries[index];
		}

		array<IGeometry^> ^GeometryCollection::Geometries::get()
		{
			return _geometries;
		}

		void GeometryCollection::Geometries::set(array<IGeometry^> ^value)
		{
			_geometries = value;
		}

		int GeometryCollection::NumPoints::get()
		{
			int numPoints = 0;
			for (int i = 0; i < _geometries->Length; i++)
			{
				numPoints += (safe_cast<Geometry^>(_geometries[i]))->NumPoints;
			}
			return numPoints;
		}

		String ^GeometryCollection::GeometryType::get()
		{
			return "GeometryCollection";
		}

		bool GeometryCollection::IsSimple::get()
		{
			CheckNotGeometryCollection(this);
			Assert::ShouldNeverReachHere();
			return false;
		}

		IGeometry ^GeometryCollection::Boundary::get()
		{
			CheckNotGeometryCollection(this);
			Assert::ShouldNeverReachHere();
			return nullptr;
		}

		double GeometryCollection::Area::get()
		{
			double area = 0.0;
			for (int i = 0; i < _geometries->Length; i++)
			{
				area += _geometries[i]->Area;
			}
			return area;
		}

		double GeometryCollection::Length::get()
		{
			double sum = 0.0;
			for (int i = 0; i < _geometries->Length; i++)
			{
				sum += (_geometries[i])->Length;
			}
			return sum;
		}

		bool GeometryCollection::EqualsExact(IGeometry ^other, double tolerance)
		{
			if (!IsEquivalentClass(other))
			{
				return false;
			}

			GeometryCollection ^otherCollection = safe_cast<GeometryCollection^>(other);
			if (_geometries->Length != otherCollection->Geometries->Length)
			{
				return false;
			}

			for (int i = 0; i < _geometries->Length; i++)
			{
				if (!(safe_cast<Geometry^>(_geometries[i]))->EqualsExact(otherCollection->Geometries[i], tolerance))
				{
					return false;
				}
			}
			return true;
		}

		void GeometryCollection::Apply(ICoordinateFilter ^filter)
		{
			for (int i = 0; i < _geometries->Length; i++)
			{
				_geometries[i]->Apply(filter);
			}
		}

		void GeometryCollection::Apply(IGeometryFilter ^filter)
		{
			filter->Filter(this);
			for (int i = 0; i < _geometries->Length; i++)
			{
				_geometries[i]->Apply(filter);
			}
		}

		void GeometryCollection::Apply(IGeometryComponentFilter ^filter)
		{
			filter->Filter(this);
			for (int i = 0; i < _geometries->Length; i++)
			{
				_geometries[i]->Apply(filter);
			}
		}

		void GeometryCollection::OnCopy(Geometry ^copy)
		{
			GeometryCollection ^gc = dynamic_cast<GeometryCollection^>(copy);
			if (gc == nullptr)
			{
				return;
			}
			gc->_geometries = gcnew array<Geometry^>(_geometries->Length);
			for (int i = 0; i < _geometries->Length; i++)
			{
				gc->_geometries[i] = safe_cast<Geometry^>(_geometries[i]->Clone());
			}
		}

		void GeometryCollection::Normalize()
		{
			for (int i = 0; i < _geometries->Length; i++)
			{
				_geometries[i]->Normalize();
			}
			Array::Sort(_geometries);
		}

		IEnvelope ^GeometryCollection::ComputeEnvelopeInternal()
		{
			TopoGraphicxGIS::Geometries::Envelope ^envelope = gcnew Envelope();
			for (int i = 0; i < _geometries->Length; i++)
			{
				envelope->ExpandToInclude(_geometries[i]->EnvelopeInternal);
			}
			return envelope;
		}

		int GeometryCollection::CompareToSameClass(Object ^o)
		{
			ArrayList ^theseElements = gcnew ArrayList(_geometries);
			ArrayList ^otherElements = gcnew ArrayList((safe_cast<GeometryCollection^>(o))->_geometries);
			return Compare(theseElements, otherElements);
		}

		bool GeometryCollection::IsHomogeneous::get()
		{
			IGeometry ^baseGeom = _geometries[0];
			for (int i = 1; i < _geometries->Length; i++)
			{
				if (baseGeom->GetType() != _geometries[i]->GetType())
				{
					return false;
				}
			}
			return true;
		}

		IEnumerator ^GeometryCollection::GetEnumerator()
		{
			return gcnew GeometryCollectionEnumerator(this);
		}

		IGeometry ^GeometryCollection::default::get(int i)
		{
			return _geometries[i];
		}

		void GeometryCollection::default::set(int i, IGeometry ^value)
		{
			_geometries[i] = value;
		}

		int GeometryCollection::Count::get()
		{
			return _geometries->Length;
		}

		IEnvelope ^GeometryCollection::Envelope::get()
		{
			IEnvelope ^env = gcnew Envelope();
			// Enlarge the envelope to include all of the smaller envelopes
			for (int I = 0; I < NumGeometries; I++)
			{
				env->ExpandToInclude(Geometries[I]->Envelope);
			}
			return env;
		}
	}
}
