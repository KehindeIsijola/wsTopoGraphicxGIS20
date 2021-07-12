#include "CoordinateArraySequenceFactory.h"
#include "ICoordinateSequence.h"
#include "CoordinateArraySequence.h"

using namespace System;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		CoordinateArraySequenceFactory::CoordinateArraySequenceFactory()
		{
		}

		CoordinateArraySequenceFactory ^CoordinateArraySequenceFactory::Instance::get()
		{
			return _instance;
		}

		ICoordinateSequence ^CoordinateArraySequenceFactory::Create(IEnumerable<Coordinate^> ^coordinates)
		{
			return gcnew CoordinateArraySequence(coordinates);
		}

		ICoordinateSequence ^CoordinateArraySequenceFactory::Create(ICoordinateSequence ^coordSeq)
		{
			return gcnew CoordinateArraySequence(coordSeq);
		}

		ICoordinateSequence ^CoordinateArraySequenceFactory::Create(Coordinate ^coord)
		{
			return gcnew CoordinateArraySequence(coord);
		}

		ICoordinateSequence ^CoordinateArraySequenceFactory::Create()
		{
			return gcnew CoordinateArraySequence();
		}
	}
}
