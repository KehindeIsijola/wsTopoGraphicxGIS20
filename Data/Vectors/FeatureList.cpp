#include "FeatureList.h"
#include "FeatureEventArgs.h"
#include "IFeatureSet.h"
#include "IFeature.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
namespace TopoGraphicxGIS
{
	namespace Data
	{

		FeatureList::FeatureList()
		{
			Configure();
		}

		FeatureList::FeatureList(IFeatureSet ^parent)
		{
			_parent = parent;
			Configure();
		}

		void FeatureList::Configure()
		{
			_suspension = 0;
			_list = gcnew List<IFeature^>();
			_includeAttributes = true;
		}

		void FeatureList::IncludeFeature(IFeature ^item)
		{
			if (_list->Count == 1)
			{
				_parent->FeatureType = item->FeatureType;
			}
			item->ParentFeatureSet = _parent;
			if (_includeAttributes)
			{
				DataRow ^row = _parent->DataTable->NewRow();
				if (item->DataRow != nullptr)
				{
					for (int col = 0; col < _parent->DataTable->Columns->Count; col++)
					{
						String ^name = _parent->DataTable->Columns[col].ColumnName;
						if (item->ParentFeatureSet->DataTable->Columns->Contains(name))
						{
							row[col] = item->DataRow[name];
						}
					}
				}
				item->DataRow = row;
			}
			OnFeatureAdded(item);

		}

		void FeatureList::ExcludeFeature(IFeature ^item)
		{
			item->ParentFeatureSet = nullptr;
			_parent->DataTable->Rows->Remove(item->DataRow);
			OnFeatureRemoved(item);
		}

		void FeatureList::Add(IFeature ^item)
		{
			_list->Add(item);
			IncludeFeature(item);
			if (_includeAttributes)
			{
				_parent->DataTable->Rows->Add(item->DataRow);
			}
		}

		void FeatureList::AddRange(IEnumerable<IFeature^> ^collection)
		{
			for each (IFeature ^item in collection)
			{
				_list->Add(item);
				IncludeFeature(item);
				if (_includeAttributes)
				{
					_parent->DataTable->Rows->Add(item->DataRow);
				}
			}
		}

		int FeatureList::BinarySearch(IFeature ^item)
		{
			return _list->BinarySearch(item);
		}

		void FeatureList::Clear()
		{
			_list->Clear();

		}

generic<typename TOutput>
		List<TOutput> ^FeatureList::ConvertAll(Converter<IFeature^, TOutput> ^converter)
		{
			return _list->ConvertAll(converter);
		}

		bool FeatureList::Contains(IFeature ^item)
		{
			return _list->Contains(item);
		}

		void FeatureList::CopyTo(int index, array<IFeature^> ^array_Renamed, int arrayIndex, int count)
		{

			_list->CopyTo(index, array_Renamed, arrayIndex, count);
		}

		void FeatureList::CopyTo(array<IFeature^> ^array_Renamed, int arrayIndex)
		{
			_list->CopyTo(array_Renamed, arrayIndex);
		}

		void FeatureList::CopyTo(array<IFeature^> ^array_Renamed)
		{
			_list->CopyTo(array_Renamed);
		}

		bool FeatureList::EventsSuspended::get()
		{
			return (_suspension > 0);
		}

		bool FeatureList::Exists(Predicate<IFeature^> ^match)
		{
			return _list->Exists(match);
		}

		List<IFeature^> ^FeatureList::FindAll(Predicate<IFeature^> ^match)
		{
			return _list->FindAll(match);
		}

		int FeatureList::FindIndex(int startIndex, int count, Predicate<IFeature^> ^match)
		{
			return _list->FindIndex(startIndex, count, match);
		}

		int FeatureList::FindIndex(int startIndex, Predicate<IFeature^> ^match)
		{
			return _list->FindIndex(startIndex, match);
		}

		int FeatureList::FindIndex(Predicate<IFeature^> ^match)
		{
			return _list->FindIndex(match);
		}

		IFeature ^FeatureList::FindLast(Predicate<IFeature^> ^match)
		{
			return _list->FindLast(match);
		}

		int FeatureList::FindLastIndex(int startIndex, int count, Predicate<IFeature^> ^match)
		{
			return _list->FindLastIndex(startIndex, count, match);
		}

		int FeatureList::FindLastIndex(int startIndex, Predicate<IFeature^> ^match)
		{
			return _list->FindLastIndex(startIndex, match);
		}

		int FeatureList::FindLastIndex(Predicate<IFeature^> ^match)
		{
			return _list->FindLastIndex(match);
		}

		IEnumerator<IFeature^> ^FeatureList::GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		System::Collections::IEnumerator ^FeatureList::System_Collections_IEnumerable_GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		List<IFeature^> ^FeatureList::GetRange(int index, int count)
		{
			return _list->GetRange(index, count);
		}

		int FeatureList::IndexOf(IFeature ^item, int index, int count)
		{
			return _list->IndexOf(item, index, count);
		}

		int FeatureList::IndexOf(IFeature ^item, int index)
		{
			return _list->IndexOf(item, index);
		}

		int FeatureList::IndexOf(IFeature ^item)
		{
			return _list->IndexOf(item);
		}

		void FeatureList::InsertRange(int index, IEnumerable<IFeature^> ^collection)
		{
			int indx = index;
			for each (IFeature ^item in collection)
			{
				_list->Insert(indx, item);
				indx++;
				IncludeFeature(item);
				if (_includeAttributes)
				{
					_parent->DataTable->Rows->InsertAt(item->DataRow, indx);
				}
			}

		}

		void FeatureList::Insert(int index, IFeature ^item)
		{
			_list->Insert(index, item);
			IncludeFeature(item);
			if (_includeAttributes)
			{
				_parent->DataTable->Rows->InsertAt(item->DataRow, index);
			}
		}

		int FeatureList::LastIndexOf(IFeature ^item, int index, int count)
		{
			return _list->LastIndexOf(item, index, count);
		}

		int FeatureList::LastIndexOf(IFeature ^item, int index)
		{
			return _list->LastIndexOf(item, index, Count);
		}

		int FeatureList::LastIndexOf(IFeature ^item)
		{
			return _list->LastIndexOf(item);
		}

		bool FeatureList::Remove(IFeature ^item)
		{


			if (_list->Remove(item))
			{
				ExcludeFeature(item);
				return true;
			}
			return false;
		}

		int FeatureList::RemoveAll(Predicate<IFeature^> ^match)
		{

			List<IFeature^> ^matches = FindAll(match);

			int NumRemoved = matches->Count;
			for each (IFeature ^item in matches)
			{
				if (_list->Remove(item))
				{
					ExcludeFeature(item);
				}
				else
				{
					NumRemoved--;
				}

			}
			return NumRemoved;
		}

		void FeatureList::RemoveAt(int index)
		{
			IFeature ^item = _list[index];
			ExcludeFeature(item);
			_list->RemoveAt(index);
		}

		void FeatureList::RemoveRange(int index, int count)
		{
			array<IFeature^> ^temp = gcnew array<IFeature^>(count);
			_list->CopyTo(index, temp, 0, count);
			_list->RemoveRange(index, count);
			for each (IFeature ^item in temp)
			{
				ExcludeFeature(item);
			}
		}

		void FeatureList::ResumeEvents()
		{
			_suspension -= 1;
		}

		void FeatureList::Reverse(int index, int count)
		{
			_list->Reverse(index, count);
		}

		void FeatureList::Reverse()
		{

			_list->Reverse();
		}

		void FeatureList::Sort(Comparison<IFeature^> ^comparison)
		{
			_list->Sort(comparison);
		}

		void FeatureList::Sort(int index, int count, IComparer<IFeature^> ^comparer)
		{
			_list->Sort(index, count, comparer);
		}

		void FeatureList::Sort(IComparer<IFeature^> ^comparer)
		{

			_list->Sort(comparer);
		}

		void FeatureList::Sort()
		{

			_list->Sort();
		}

		void FeatureList::SuspendEvents()
		{
			_suspension += 1;
		}

		array<IFeature^> ^FeatureList::ToArray()
		{
			return _list->ToArray();
		}

		List<IFeature^> ^FeatureList::ToList()
		{
			return _list;
		}

		void FeatureList::TrimExcess()
		{
			_list->TrimExcess();
		}

		bool FeatureList::TrueForAll(Predicate<IFeature^> ^match)
		{
			return _list->TrueForAll(match);
		}

		int FeatureList::Capacity::get()
		{
			return _list->Capacity;
		}

		void FeatureList::Capacity::set(int value)
		{
			_list->Capacity = value;
		}

		int FeatureList::Count::get()
		{
			return _list->Count;
		}

		IFeature ^FeatureList::default::get(int index)
		{
			return _list[index];
		}

		void FeatureList::default::set(int index, IFeature ^value)
		{
			// Don't add handlers if the items are already members of this list
			ExcludeFeature(_list[index]);
			_list[index] = value;
			IncludeFeature(value);
			if (_includeAttributes)
			{
				_parent->DataTable->Rows->RemoveAt(index);
			}
			if (_includeAttributes)
			{
				_parent->DataTable->Rows->InsertAt(value->DataRow, index);
			}

		}

		bool FeatureList::IsReadOnly::get()
		{
			return false;
		}

		bool FeatureList::IncludeAttributes::get()
		{
			return _includeAttributes;
		}

		void FeatureList::IncludeAttributes::set(bool value)
		{
			_includeAttributes = value;
		}

		void FeatureList::OnFeatureAdded(IFeature ^feature)
		{
			if (EventsSuspended == false)
			{
				FeatureAdded(this, gcnew FeatureEventArgs(feature));
			}
		}

		void FeatureList::OnFeatureRemoved(IFeature ^feature)
		{
			if (EventsSuspended == false)
			{
				FeatureRemoved(this, gcnew FeatureEventArgs(feature));
			}
		}
	}
}
