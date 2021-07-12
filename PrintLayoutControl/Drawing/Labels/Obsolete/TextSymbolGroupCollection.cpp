#include "TextSymbolGroupCollection.h"
#include "ITextSymbolGroup.h"
#include "ILabel.h"
#include "TextSymbolGroup.h"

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
	namespace Drawing
	{

		TextSymbolGroupCollection::TextSymbolGroupCollection()
		{
			_list = gcnew List<ITextSymbolGroup^>();
		}

		TextSymbolGroupCollection::TextSymbolGroupCollection(IList<ILabel^> ^labels)
		{
			_list = gcnew List<ITextSymbolGroup^>();
			for (int lbl = 0; lbl < labels->Count; lbl++)
			{
				ILabel ^label = labels[lbl];
				bool found = false;
				for each (ITextSymbolGroup ^sg in _list)
				{
					if (sg->Symbolizer == label->Symbolizer)
					{
						sg->RegularLabels->Add(lbl);
						label->SelectionSymbolizer = sg->SelectionSymbolizer;
						found = true;
						break;
					}
				}
				if (found == false)
				{

					ITextSymbolGroup ^sg = gcnew TextSymbolGroup();
					sg->RegularLabels->Add(lbl);
					sg->Symbolizer = label->Symbolizer;
					sg->SelectionSymbolizer = label->Symbolizer;

				}
			}

		}

		int TextSymbolGroupCollection::IndexOf(ITextSymbolGroup ^item)
		{
			return _list->IndexOf(item);
		}

		void TextSymbolGroupCollection::Insert(int index, ITextSymbolGroup ^item)
		{
			_list->Insert(index, item);
		}

		void TextSymbolGroupCollection::RemoveAt(int index)
		{
			_list->RemoveAt(index);
		}

		ITextSymbolGroup ^TextSymbolGroupCollection::default::get(int index)
		{
			return _list[index];
		}

		void TextSymbolGroupCollection::default::set(int index, ITextSymbolGroup ^value)
		{
			_list[index] = value;
		}

		void TextSymbolGroupCollection::Add(ITextSymbolGroup ^item)
		{
			_list->Add(item);
		}

		void TextSymbolGroupCollection::Clear()
		{
			_list->Clear();
		}

		bool TextSymbolGroupCollection::Contains(ITextSymbolGroup ^item)
		{
			return _list->Contains(item);
		}

		void TextSymbolGroupCollection::CopyTo(array<ITextSymbolGroup^> ^array_Renamed, int arrayIndex)
		{
			_list->CopyTo(array_Renamed, arrayIndex);
		}

		int TextSymbolGroupCollection::Count::get()
		{
			return _list->Count;
		}

		bool TextSymbolGroupCollection::IsReadOnly::get()
		{
			return false;
		}

		bool TextSymbolGroupCollection::Remove(ITextSymbolGroup ^item)
		{
			return _list->Remove(item);
		}

		IEnumerator<ITextSymbolGroup^> ^TextSymbolGroupCollection::GetEnumerator()
		{
			return _list->GetEnumerator();
		}

		System::Collections::IEnumerator ^TextSymbolGroupCollection::System_Collections_IEnumerable_GetEnumerator()
		{
			return dynamic_cast<System::Collections::IEnumerator^>(_list->GetEnumerator());
		}
	}
}
