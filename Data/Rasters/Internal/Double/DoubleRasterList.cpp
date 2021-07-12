#include "DoubleRasterList.h"
#include "../../DoubleRaster.h"
#include "../../IRaster.h"
#include "DoubleRasterEnumerator.h"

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

		DoubleRasterList::DoubleRasterList()
		{
			_list = gcnew List<DoubleRaster^>();


		}

		int DoubleRasterList::IndexOf(DoubleRaster ^item)
		{

			return _list->IndexOf(item);
		}

		void DoubleRasterList::Insert(int index, DoubleRaster ^item)
		{
			_list->Insert(index, item);
		}

		void DoubleRasterList::RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		DoubleRaster ^DoubleRasterList::default::get(int index)
		{
			return _list[index];
		}

		void DoubleRasterList::default::set(int index, DoubleRaster ^value)
		{
			_list[index] = value;
		}

		void DoubleRasterList::Add(DoubleRaster ^item)
		{
			_list->Add(item);
		}

		void DoubleRasterList::Clear()
		{
			_list->Clear();
		}

		bool DoubleRasterList::Contains(DoubleRaster ^item)
		{
			return _list->Contains(item);
		}

		void DoubleRasterList::CopyTo(array<DoubleRaster^> ^array_Renamed, int arrayIndex)
		{
			_list->CopyTo(array_Renamed, arrayIndex);
		}

		int DoubleRasterList::Count::get()
		{
			return _list->Count;
		}

		bool DoubleRasterList::IsReadOnly::get()
		{
			return false;
		}

		bool DoubleRasterList::Remove(DoubleRaster ^item)
		{
			return _list->Remove(item);
		}

		IEnumerator<DoubleRaster^> ^DoubleRasterList::GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		System::Collections::IEnumerator ^DoubleRasterList::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(_list->GetEnumerator());
		}

		int DoubleRasterList::IList_IndexOf(IRaster ^item)
		{
			if (item == nullptr)
			{
				return -1;
			}
			DoubleRaster ^raster = dynamic_cast<DoubleRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "DoubleRasterList"));
			}
			return _list->IndexOf(raster);

		}

		void DoubleRasterList::IList_Insert(int index, IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			DoubleRaster ^raster = dynamic_cast<DoubleRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "DoubleRasterList"));
			}
			_list->Insert(index, raster);

		}

		void DoubleRasterList::IList_RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		IRaster ^DoubleRasterList::default::get(int index)
		{
			return dynamic_cast<IRaster^>(_list[index]);
		}

		void DoubleRasterList::default::set(int index, IRaster ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			DoubleRaster ^raster = dynamic_cast<DoubleRaster^>(value);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "DoubleRasterList"));
			}
			_list[index] = raster;
		}

		void DoubleRasterList::ICollection_Add(IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			DoubleRaster ^raster = dynamic_cast<DoubleRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "DoubleRasterList"));
			}
			_list->Add(raster);
		}

		void DoubleRasterList::ICollection_Clear()
		{
			_list->Clear();
		}

		bool DoubleRasterList::ICollection_Contains(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			DoubleRaster ^raster = dynamic_cast<DoubleRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "DoubleRasterList"));
			}
			return _list->Contains(raster);
		}

		void DoubleRasterList::ICollection_CopyTo(array<IRaster^> ^array_Renamed, int arrayIndex)
		{
			int index = arrayIndex;
			for each (DoubleRaster ^raster in _list)
			{
				array_Renamed[index] = dynamic_cast<IRaster^>(raster);
				index++;
			}

		}

		int DoubleRasterList::ICollection_Count::get()
		{
			return _list->Count;
		}

		bool DoubleRasterList::ICollection_IsReadOnly::get()
		{
			return false;
		}

		bool DoubleRasterList::ICollection_Remove(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			DoubleRaster ^raster = dynamic_cast<DoubleRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "DoubleRasterList"));
			}
			return _list->Remove(raster);
		}

		IEnumerator<IRaster^> ^DoubleRasterList::IEnumerable_GetEnumerator()
		{
			return gcnew DoubleRasterEnumerator(_list);
		}
	}
}
