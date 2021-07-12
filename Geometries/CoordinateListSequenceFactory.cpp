#include "CoordinateListSequenceFactory.h"
#include "ICoordinateSequence.h"
#include "CoordinateListSequence.h"

using namespace System;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		ICoordinateSequence ^CoordinateListSequenceFactory::Create(IEnumerable<Coordinate^> ^coordinates)
		{
			return gcnew CoordinateListSequence(coordinates);
		}

		ICoordinateSequence ^CoordinateListSequenceFactory::Create(ICoordinateSequence ^coordSeq)
		{
			return gcnew CoordinateListSequence(coordSeq);
		}

		ICoordinateSequence ^CoordinateListSequenceFactory::Create()
		{
			return gcnew CoordinateListSequence();
		}

		ICoordinateSequence ^CoordinateListSequenceFactory::Create(Coordinate ^coordinate)
		{
			return gcnew CoordinateListSequence(coordinate);
		}
	}
}
