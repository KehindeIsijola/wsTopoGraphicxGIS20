#include "GeometryCollectionEnumerator.h"

using namespace System;
using namespace System::Collections;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		GeometryCollectionEnumerator::GeometryCollectionEnumerator(GeometryCollection ^parent)
		{
			_parent = parent;
			_atStart = true;
			_index = 0;
			_max = parent->NumGeometries;
		}

		bool GeometryCollectionEnumerator::MoveNext()
		{
			if (_atStart)
			{
				return true;
			}
			if (_subcollectionEnumerator != nullptr)
			{
				if (_subcollectionEnumerator->MoveNext())
				{
					return true;
				}
				_subcollectionEnumerator = nullptr;
			}
			if (_index >= _max)
			{
				return false;
			}
			return true;
		}

		Object ^GeometryCollectionEnumerator::Current::get()
		{
			// the _parent GeometryCollection is the first object returned
			if (_atStart)
			{
				_atStart = false;
				return _parent;
			}
			if (_subcollectionEnumerator != nullptr)
			{
				if (_subcollectionEnumerator->MoveNext())
				{
					return _subcollectionEnumerator->Current;
				}
				_subcollectionEnumerator = nullptr;
			}
			if (_index >= _max)
			{
				throw gcnew ArgumentOutOfRangeException();
			}

			Geometry ^obj = _parent->GetGeometryN(_index++);
			if (dynamic_cast<GeometryCollection^>(obj) != nullptr)
			{
				_subcollectionEnumerator = gcnew GeometryCollectionEnumerator(safe_cast<GeometryCollection^>(obj));
				// there will always be at least one element in the sub-collection
				return _subcollectionEnumerator->Current;
			}
			return obj;
		}

		void GeometryCollectionEnumerator::Reset()
		{
			_atStart = true;
			_index = 0;
		}
	}
}
