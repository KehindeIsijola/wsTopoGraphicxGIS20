using namespace System;

#include "CoordinateArraySequenceEnumerator.h"

using namespace System::Collections;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		CoordinateArraySequenceEnumerator::CoordinateArraySequenceEnumerator(IEnumerator ^inBaseEnumerator)
		{
			_baseEnumerator = inBaseEnumerator;

		}

		Coordinate ^CoordinateArraySequenceEnumerator::Current::get()
		{
			return dynamic_cast<Coordinate^>(_baseEnumerator->Current);
		}

		Object ^CoordinateArraySequenceEnumerator::IEnumerator_Current::get()
		{
			return _baseEnumerator->Current;
		}

		CoordinateArraySequenceEnumerator::~CoordinateArraySequenceEnumerator()
		{

		}

		bool CoordinateArraySequenceEnumerator::MoveNext()
		{
			return _baseEnumerator->MoveNext();
		}

		void CoordinateArraySequenceEnumerator::Reset()
		{
			_baseEnumerator->Reset();
		}
	}
}
