#include "LinearRing.h"
#include "ICoordinate.h"
#include "IBasicLineString.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		LinearRing::LinearRing(IEnumerable<Coordinate^> ^coordinates) : LineString(coordinates)
		{
			ValidateConstruction();
		}

		LinearRing::LinearRing(IEnumerable<ICoordinate^> ^coordinates) : LineString(coordinates)
		{
			ValidateConstruction();
		}

		LinearRing::LinearRing(IBasicLineString ^linestringbase) : LineString(linestringbase)
		{

		}

		void LinearRing::ValidateConstruction()
		{
			if (!IsEmpty && !LineString::IsClosed)
			{
				IList<Coordinate^> ^lCoords = Coordinates->ToList();
				lCoords->Add(Coordinates[0]->Copy());
				// The sequence is not closed, so add the first point again to close it.
				Coordinates = lCoords;
			}
			if (Coordinates->Count >= 1 && Coordinates->Count < 3)
			{
				throw gcnew ArgumentException("Number of points must be 0 or >= 3");
			}
		}

		bool LinearRing::IsSimple::get()
		{
			return true;
		}

		String ^LinearRing::GeometryType::get()
		{
			return "LinearRing";
		}

		bool LinearRing::IsClosed::get()
		{
			return true;
		}

		FeatureTypes LinearRing::FeatureType::get()
		{
			return FeatureTypes::Line;
		}
	}
}
