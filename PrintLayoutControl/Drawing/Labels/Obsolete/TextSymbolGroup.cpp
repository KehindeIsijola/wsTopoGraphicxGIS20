#include "TextSymbolGroup.h"
#include "../ILabelSymbolizer.h"
#include "../LabelSymbolizer.h"
#include "../../SymbolModes.h"
#include "ILabel.h"
#include "../../ILegendItem.h"
#include "../../Descriptor.h"

using namespace System;
using namespace System::ComponentModel;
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

		TextSymbolGroup::TextSymbolGroup()
		{
			Configure();
		}

		TextSymbolGroup::TextSymbolGroup(int count)
		{
			_count = count;
			Configure();
		}

		void TextSymbolGroup::Configure()
		{
			LegendItem::IsDragable = false;
			_selectedLabels = gcnew List<int>();
			_regularLabels = gcnew List<int>();
			if (_count > 0)
			{
				for (int i = 0; i < _count; i++)
				{
					_regularLabels->Add(i);

				}
			}
			_symbolizer = gcnew LabelSymbolizer();
			_selectionSymbolizer = gcnew LabelSymbolizer();
			_selectionSymbolizer->BackColor = Color::LightCyan;
			LegendItem::LegendSymbolMode = SymbolModes::Symbol;
		}

		Size ^TextSymbolGroup::GetLegendSymbolSize()
		{
			return gcnew Size(16, 16);
		}

		bool TextSymbolGroup::Add(ILabel ^label)
		{
			if (RegularLabels->Contains(label->Index))
			{
				return false;
			}
			if (SelectedLabels->Contains(label->Index))
			{
				return false;
			}
			RegularLabels->Add(label->Index);
			label->Parent = this;
			return true;
		}

		bool TextSymbolGroup::CanReceiveItem(ILegendItem ^item)
		{
			LegendItem::CanReceiveItem(item);
			return false;
		}

		IList<int> ^TextSymbolGroup::Clear()
		{
			List<int> ^changeList = gcnew List<int>();
			for (int I = _selectedLabels->Count - 1; I >= 0; I--)
			{
				int lbl = _selectedLabels[I];
				_selectedLabels->RemoveAt(I);
				if (_regularLabels->Contains(lbl))
				{
					continue;
				}
				_regularLabels->Add(lbl);
				changeList->Add(lbl);
			}
			return changeList;

		}

		void TextSymbolGroup::Select(int label)
		{
			// Use public accessors in case they are overridden, but cache the reference to avoid repeatedly using the accessors
			IList<int> ^reg = RegularLabels;
			IList<int> ^sel = SelectedLabels;
			if (reg->Contains(label))
			{
				reg->Remove(label);
			}
			if (sel->Contains(label) == false)
			{
				sel->Add(label);
			}
		}

		void TextSymbolGroup::UnSelect(int label)
		{
			IList<int> ^reg = RegularLabels;
			IList<int> ^sel = SelectedLabels;
			if (sel->Contains(label) == false)
			{
				sel->Add(label);
			}
			if (reg->Contains(label))
			{
				reg->Remove(label);
			}
		}

		IList<int> ^TextSymbolGroup::RegularLabels::get()
		{
			return _regularLabels;
		}

		void TextSymbolGroup::RegularLabels::set(IList<int> ^value)
		{
			_regularLabels = value;
		}

		IList<int> ^TextSymbolGroup::SelectedLabels::get()
		{
			return _selectedLabels;
		}

		void TextSymbolGroup::SelectedLabels::set(IList<int> ^value)
		{
			_selectedLabels = value;
		}

		ILabelSymbolizer ^TextSymbolGroup::SelectionSymbolizer::get()
		{
			return _selectionSymbolizer;
		}

		void TextSymbolGroup::SelectionSymbolizer::set(ILabelSymbolizer ^value)
		{
			_selectionSymbolizer = value;
		}

		ILabelSymbolizer ^TextSymbolGroup::Symbolizer::get()
		{
			return _symbolizer;
		}

		void TextSymbolGroup::Symbolizer::set(ILabelSymbolizer ^value)
		{
			_symbolizer = value;
		}

		void TextSymbolGroup::OnCopy(Descriptor ^copy)
		{
			LegendItem::OnCopy(copy);

			TextSymbolGroup ^tsg = dynamic_cast<TextSymbolGroup^>(copy);
			List<int> ^selectedLabels = gcnew List<int>();
			for each (int value in _selectedLabels)
			{
				selectedLabels->Add(value);
			}
			tsg->SelectedLabels = selectedLabels;
			List<int> ^unselectedLabels = gcnew List<int>();
			for each (int value in _regularLabels)
			{
				unselectedLabels->Add(value);
			}
			tsg->RegularLabels = unselectedLabels;


		}

		void TextSymbolGroup::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			Brush ^b = gcnew SolidBrush(_symbolizer->FontColor);
			g->DrawString("Label", _symbolizer->GetFont(), b, gcnew PointF(safe_cast<float>(box->Left), safe_cast<float>(box->Top)));
			delete b;
		}
	}
}
