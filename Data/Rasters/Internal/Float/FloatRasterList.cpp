#include "FloatRasterList.h"
#include "../../FloatRaster.h"
#include "../../IRaster.h"
#include "FloatRasterEnumerator.h"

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

		FloatRasterList::FloatRasterList()
		{
			_list = gcnew List<FloatRaster^>();


		}

		int FloatRasterList::IndexOf(FloatRaster ^item)
		{

			return _list->IndexOf(item);
		}

		void FloatRasterList::Insert(int index, FloatRaster ^item)
		{
			 _list->Insert(index, item);
		}

		void FloatRasterList::RemoveAt(int index)
		{
			 _list->RemoveAt(index);
		}

		FloatRaster ^FloatRasterList::default::get(int index)
		{
			return _list[index];
		}

		void FloatRasterList::default::set(int index, FloatRaster ^value)
		{
			_list[index] = value;
		}

		void FloatRasterList::Add(FloatRaster ^item)
		{
			_list->Add(item);
		}

		void FloatRasterList::Clear()
		{
			_list->Clear();
		}

		bool FloatRasterList::Contains(FloatRaster ^item)
		{
			return _list->Contains(item);
		}

		void FloatRasterList::CopyTo(array<FloatRaster^> ^array_Renamed, int arrayIndex)
		{
			_list->CopyTo(array_Renamed, arrayIndex);
		}

		int FloatRasterList::Count::get()
		{
			return _list->Count;
		}

		bool FloatRasterList::IsReadOnly::get()
		{
			return false;
		}

		bool FloatRasterList::Remove(FloatRaster ^item)
		{
			return _list->Remove(item);
		}

		IEnumerator<FloatRaster^> ^FloatRasterList::GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		System::Collections::IEnumerator ^FloatRasterList::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(_list->GetEnumerator());
		}

		int FloatRasterList::IList_IndexOf(IRaster ^item)
		{
			if (item == nullptr)
			{
				return -1;
			}
			FloatRaster ^raster = dynamic_cast<FloatRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "FloatRasterList"));
			}
			return _list->IndexOf(raster);

		}

		void FloatRasterList::IList_Insert(int index, IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			FloatRaster ^raster = dynamic_cast<FloatRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "FloatRasterList"));
			}
			_list->Insert(index, raster);

		}

		void FloatRasterList::IList_RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		IRaster ^FloatRasterList::default::get(int index)
		{
			return dynamic_cast<IRaster^>(_list[index]);
		}

		void FloatRasterList::default::set(int index, IRaster ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			FloatRaster ^raster = dynamic_cast<FloatRaster^>(value);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "FloatRasterList"));
			}
			_list[index] = raster;
		}

		void FloatRasterList::ICollection_Add(IRaster ^item)
		{
			if (item == nullptr)
			{
				return;
			}
			FloatRaster ^raster = dynamic_cast<FloatRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "FloatRasterList"));
			}
			_list->Add(raster);
		}

		void FloatRasterList::ICollection_Clear()
		{
			_list->Clear();
		}

		bool FloatRasterList::ICollection_Contains(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			FloatRaster ^raster = dynamic_cast<FloatRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2", "FloatRasterList"));
			}
			return _list->Contains(raster);
		}

		void FloatRasterList::ICollection_CopyTo(array<IRaster^> ^array_Renamed, int arrayIndex)
		{
			int index = arrayIndex;
			for each (FloatRaster ^raster in _list)
			{
				array_Renamed[index] = dynamic_cast<IRaster^>(raster);
				index++;
			}

		}

		int FloatRasterList::ICollection_Count::get()
		{
			return _list->Count;
		}

		bool FloatRasterList::ICollection_IsReadOnly::get()
		{
			return false;
		}

		bool FloatRasterList::ICollection_Remove(IRaster ^item)
		{
			if (item == nullptr)
			{
				return false;
			}
			FloatRaster ^raster = dynamic_cast<FloatRaster^>(item);
			if (raster == nullptr)
			{
				throw gcnew ArgumentException(MessageStrings::ArgumentOfWrongType_S1_S2->Replace("%S1", "item")->Replace("%S2","FloatRasterList"));
			}
			return _list->Remove(raster);
		}

		IEnumerator<IRaster^> ^FloatRasterList::IEnumerable_GetEnumerator()
		{
			return gcnew FloatRasterEnumerator(_list);
		}
	}
}
