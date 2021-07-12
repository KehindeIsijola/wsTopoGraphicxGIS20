#include "CoordinateList.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{

		CoordinateList::CoordinateList()
		{
			InnerList = gcnew List<Coordinate^>();
		}

		CoordinateList::CoordinateList(IEnumerable<Coordinate^> ^coords)
		{
			DoAddRange(coords, true);
		}

		CoordinateList::CoordinateList(IEnumerable<Coordinate^> ^coords, bool allowRepeated)
		{
			DoAddRange(coords, allowRepeated);
		}

		void CoordinateList::Add(IEnumerable<Coordinate^> ^coords, bool allowRepeated, bool direction)
		{
			if (!direction)
			{
				coords->Reverse();
			}
			DoAddRange(coords, allowRepeated);
		}

		void CoordinateList::Add(IEnumerable<Coordinate^> ^coord, bool allowRepeated)
		{
			Add(coord, allowRepeated, true);
		}

		void CoordinateList::Add(Coordinate ^coord, bool allowRepeated)
		{
			// don't add duplicate coordinates
			DoAdd(coord, allowRepeated);
		}

		void CoordinateList::DoAdd(Coordinate ^coord, bool allowRepeated)
		{
			if (!allowRepeated)
			{
				if (Count >= 1)
				{
					Coordinate ^last = this[Count - 1];
					if (last->Equals2D(coord))
					{
						return;
					}
				}
			}
			Add(coord);
			return;
		}

		void CoordinateList::DoAddRange(IEnumerable<Coordinate^> ^coords, bool allowRepeated)
		{
			for each (Coordinate ^coord in coords)
			{
				DoAdd(coord, allowRepeated);
			}
		}

		void CoordinateList::CloseRing()
		{
			if (Count > 0)
			{
				Add(this[0], false);
			}
		}

		array<Coordinate^> ^CoordinateList::ToCoordinateArray()
		{
			return InnerList->ToArray();
		}

		Object ^CoordinateList::Clone()
		{
			CoordinateList ^copy = gcnew CoordinateList();
			for each (Coordinate ^c in this)
			{
				copy->Add(c->Copy());
			}
			return copy;
		}
	}
}
