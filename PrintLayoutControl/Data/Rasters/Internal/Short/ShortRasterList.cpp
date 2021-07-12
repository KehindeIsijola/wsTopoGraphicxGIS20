#include "ShortRasterList.h"
#include "../../IRaster.h"
#include "../../ShortRaster.h"
#include "ShortRasterEnumerator.h"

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

		ShortRasterList::ShortRasterList()
		{
			_list = gcnew List<ShortRaster^>();


		}

		int ShortRasterList::IndexOf(ShortRaster ^item)
		{

			return _list->IndexOf(item);
		}

		void ShortRasterList::Insert(int index, ShortRaster ^item)
		{
			_list->Insert(index, item);
		}

		void ShortRasterList::RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		ShortRaster ^ShortRasterList::default::get(int index)
		{
			return _list[index];
		}

		void ShortRasterList::default::set(int index, ShortRaster ^value)
		{
			_list[index] = value;
		}

		void ShortRasterList::Add(ShortRaster ^item)
		{
			_list->Add(item);
		}

		void ShortRasterList::Clear()
		{
			_list->Clear();
		}

		bool ShortRasterList::Contains(ShortRaster ^item)
		{
			return _list->Contains(item);
		}

		void ShortRasterList::CopyTo(array<ShortRaster^> ^array_Renamed, int arrayIndex)
		{
			_list->CopyTo(array_Renamed, arrayIndex);
		}

		int ShortRasterList::Count::get()
		{
			return _list->Count;
		}

		bool ShortRasterList::IsReadOnly::get()
		{
			return false;
		}

		bool ShortRasterList::Remove(ShortRaster ^item)
		{
			return _list->Remove(item);
		}

		IEnumerator<ShortRaster^> ^ShortRasterList::GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		System::Collections::IEnumerator ^ShortRasterList::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(_list->GetEnumerator());
		}

		int ShortRasterList::IList_IndexOf(IRaster ^item)
		{
			if (item == nullptr)
			{
				return -1;
			}
			ShortRaster ^raster = dynamic_cast<ShortRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "ShortRasterList"));
			}
			return _list->IndexOf(raster);

		}

		void ShortRasterList::IList_Insert(int index, IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			ShortRaster ^raster = dynamic_cast<ShortRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "ShortRasterList"));
			}
			_list->Insert(index, raster);

		}

		void ShortRasterList::IList_RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		IRaster ^ShortRasterList::default::get(int index)
		{
			return dynamic_cast<IRaster^>(_list[index]);
		}

		void ShortRasterList::default::set(int index, IRaster ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			ShortRaster ^raster = dynamic_cast<ShortRaster^>(value);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "ShortRasterList"));
			}
			_list[index] = raster;
		}

		void ShortRasterList::ICollection_Add(IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			ShortRaster ^raster = dynamic_cast<ShortRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "ShortRasterList"));
			}
			_list->Add(raster);
		}

		void ShortRasterList::ICollection_Clear()
		{
			_list->Clear();
		}

		bool ShortRasterList::ICollection_Contains(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			ShortRaster ^raster = dynamic_cast<ShortRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "ShortRasterList"));
			}
			return _list->Contains(raster);
		}

		void ShortRasterList::ICollection_CopyTo(array<IRaster^> ^array_Renamed, int arrayIndex)
		{
			int index = arrayIndex;
			for each (ShortRaster ^raster in _list)
			{
				array_Renamed[index] = dynamic_cast<IRaster^>(raster);
				index++;
			}

		}

		int ShortRasterList::ICollection_Count::get()
		{
			return _list->Count;
		}

		bool ShortRasterList::ICollection_IsReadOnly::get()
		{
			return false;
		}

		bool ShortRasterList::ICollection_Remove(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			ShortRaster ^raster = dynamic_cast<ShortRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "ShortRasterList"));
			}
			return _list->Remove(raster);
		}

		IEnumerator<IRaster^> ^ShortRasterList::IEnumerable_GetEnumerator()
		{
			return gcnew ShortRasterEnumerator(_list);
		}
	}
}
