#include "VertexRange.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		VertexRange::VertexRangeEnumerator::VertexRangeEnumerator(array<array<double>^> ^vertices, int start, int end)
		{
			_start = start;
			_end = end;
			_index = start - 1;
			_vertices = vertices;
		}

		array<double> ^VertexRange::VertexRangeEnumerator::Current::get()
		{
			return _current;
		}

		Object ^VertexRange::VertexRangeEnumerator::System_Collections_IEnumerator_Current::get()
		{
			return dynamic_cast<Object^>(_current);
		}

		VertexRange::VertexRangeEnumerator::~VertexRangeEnumerator()
		{

		}

		bool VertexRange::VertexRangeEnumerator::MoveNext()
		{
			_index += 1;
			if (_index > _end)
			{
				return false;
			}
			_current = _vertices[_index];
			return true;
		}

		void VertexRange::VertexRangeEnumerator::Reset()
		{
			_index = _start - 1;
		}

		VertexRange::VertexRange(array<array<double>^> ^allVertices, int startIndex)
		{
			StartIndex = startIndex;
			_vertices = allVertices;

		}

		IEnumerator<array<double>^> ^VertexRange::GetEnumerator()
		{
			return gcnew VertexRangeEnumerator(_vertices, StartIndex, EndIndex);
		}

		System::Collections::IEnumerator ^VertexRange::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(GetEnumerator());
		}

		int VertexRange::NumVertices::get()
		{
			return _numVertices;
		}

		void VertexRange::NumVertices::set(int value)
		{
			_numVertices = value;
			EndIndex = StartIndex + _numVertices - 1;
		}
	}
}
