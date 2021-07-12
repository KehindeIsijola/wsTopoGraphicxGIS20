#include "IntRasterList.h"
#include "../../IntRaster.h"
#include "../../IRaster.h"
#include "IntRasterEnumerator.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		IntRasterList::IntRasterList()
		{
			_list = gcnew List<IntRaster^>();


		}

		int IntRasterList::IndexOf(IntRaster ^item)
		{

			return _list->IndexOf(item);
		}

		void IntRasterList::Insert(int index, IntRaster ^item)
		{
			 _list->Insert(index, item);
		}

		void IntRasterList::RemoveAt(int index)
		{
			 _list->RemoveAt(index);
		}

		IntRaster ^IntRasterList::default::get(int index)
		{
			return _list[index];
		}

		void IntRasterList::default::set(int index, IntRaster ^value)
		{
			_list[index] = value;
		}

		void IntRasterList::Add(IntRaster ^item)
		{
			_list->Add(item);
		}

		void IntRasterList::Clear()
		{
			_list->Clear();
		}

		bool IntRasterList::Contains(IntRaster ^item)
		{
			return _list->Contains(item);
		}

		void IntRasterList::CopyTo(array<IntRaster^> ^array_Renamed, int arrayIndex)
		{
			_list->CopyTo(array_Renamed, arrayIndex);
		}

		int IntRasterList::Count::get()
		{
			return _list->Count;
		}

		bool IntRasterList::IsReadOnly::get()
		{
			return false;
		}

		bool IntRasterList::Remove(IntRaster ^item)
		{
			return _list->Remove(item);
		}

		IEnumerator<IntRaster^> ^IntRasterList::GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		System::Collections::IEnumerator ^IntRasterList::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(_list->GetEnumerator());
		}

		int IntRasterList::IList_IndexOf(IRaster ^item)
		{
			if (item == nullptr)
			{
				return -1;
			}
			IntRaster ^raster = dynamic_cast<IntRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2","IntRasterList"));
			}
			return _list->IndexOf(raster);

		}

		void IntRasterList::IList_Insert(int index, IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			IntRaster ^raster = dynamic_cast<IntRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2","IntRasterList"));
			}
			_list->Insert(index, raster);

		}

		void IntRasterList::IList_RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		IRaster ^IntRasterList::default::get(int index)
		{
			return dynamic_cast<IRaster^>(_list[index]);
		}

		void IntRasterList::default::set(int index, IRaster ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			IntRaster ^raster = dynamic_cast<IntRaster^>(value);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "IntRasterList"));
			}
			_list[index] = raster;
		}

		void IntRasterList::ICollection_Add(IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			IntRaster ^raster = dynamic_cast<IntRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "IntRasterList"));
			}
			_list->Add(raster);
		}

		void IntRasterList::ICollection_Clear()
		{
			_list->Clear();
		}

		bool IntRasterList::ICollection_Contains(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			IntRaster ^raster = dynamic_cast<IntRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "IntRasterList"));
			}
			return _list->Contains(raster);
		}

		void IntRasterList::ICollection_CopyTo(array<IRaster^> ^array_Renamed, int arrayIndex)
		{
			int index = arrayIndex;
			for each (IntRaster ^raster in _list)
			{
				array_Renamed[index] = dynamic_cast<IRaster^>(raster);
				index++;
			}

		}

		int IntRasterList::ICollection_Count::get()
		{
			return _list->Count;
		}

		bool IntRasterList::ICollection_IsReadOnly::get()
		{
			return false;
		}

		bool IntRasterList::ICollection_Remove(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			IntRaster ^raster = dynamic_cast<IntRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2","IntRasterList"));
			}
			return _list->Remove(raster);
		}

		IEnumerator<IRaster^> ^IntRasterList::IEnumerable_GetEnumerator()
		{
			return gcnew IntRasterEnumerator(_list);
		}
	}
}
