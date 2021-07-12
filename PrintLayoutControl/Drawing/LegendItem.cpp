#include "LegendItem.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace System::Xml::Serialization;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		LegendItem::LegendItem()
		{
			 Configure();
		}

		void LegendItem::Configure()
		{
			_isSelected = false;
			_isExpanded = false;
			_legendSymbolMode = SymbolModes::Symbol;
			_legendSymbolSize = gcnew Size(16, 16);
			_isDragable = false;
			_legendType = LegendTypes::Symbol;

		}

		void LegendItem::OnCopy(Descriptor ^copy)
		{
			LegendItem ^myCopy = dynamic_cast<LegendItem^>(copy);
			if (myCopy != nullptr && myCopy->ItemChanged != nullptr)
			{
				for each (Delegate ^handler in myCopy->ItemChanged.GetInvocationList())
				{
					myCopy->ItemChanged -= safe_cast<EventHandler^>(handler);
				}
			}
			if (myCopy != nullptr && myCopy->RemoveItem != nullptr)
			{
				for each (Delegate ^handler in myCopy->RemoveItem.GetInvocationList())
				{
					myCopy->RemoveItem -= safe_cast<EventHandler^>(handler);
				}
			}
			Descriptor::OnCopy(copy);
		}

		bool LegendItem::CanReceiveItem(ILegendItem ^item)
		{
			if (LegendType == LegendTypes::Scheme)
			{
				if (item->LegendType == LegendTypes::Symbol)
				{
					return true;
				}
				return false;
			}
			if (LegendType == LegendTypes::Group)
			{
				if (item->LegendType == LegendTypes::Symbol)
				{
					return false;
				}
				if (item->LegendType == LegendTypes::Scheme)
				{
					return false;
				}
				return true;
			}
			if (LegendType == LegendTypes::Layer)
			{
				if (item->LegendType == LegendTypes::Symbol)
				{
					return true;
				}
				if (item->LegendType == LegendTypes::Scheme)
				{
					return true;
				}
				return false;
			}
			if (LegendType == LegendTypes::Symbol)
			{
				return false;
			}
			return false;
		}

		void LegendItem::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			// throw new NotImplementedException("This should be implemented in a sub-class");
			return;
		}

		void LegendItem::PrintLegendItem(Graphics ^g, Font ^font, Color ^fontColor, SizeF ^maxExtent)
		{
			String ^text = LegendText;
			if (text == nullptr)
			{
				ILegendItem ^parent = GetParentItem();
				if (parent != nullptr)
				{
					if (parent->LegendItems->Count() == 1)
					{
						// go ahead and use the layer name, but only if this is the only category and the legend text is null
						text = parent->LegendText;
					}
				}
			}
			// if LegendText is null, the measure string helpfully chooses a height that is 0, so use a fake text for height calc
			SizeF ^emptyString = g->MeasureString("Sample text", font);

			float h = emptyString->Height;
			float x = 0;
			bool drawBox = false;
			if (LegendSymbolMode == SymbolModes::Symbol)
			{
				drawBox = true;
				x = h * 2 + 4;
			}


			Brush ^b = gcnew SolidBrush(fontColor);
			StringFormat ^frmt = gcnew StringFormat();
			frmt->Alignment = StringAlignment::Near;
			frmt->Trimming = StringTrimming::EllipsisCharacter;
			float w = maxExtent->Width - x;
			g->DrawString(text, font, b, gcnew RectangleF(x, 2, w, h), frmt);
			if (drawBox)
			{
				LegendSymbol_Painted(g, gcnew Rectangle(2, 2, safe_cast<int>(x) - 4, safe_cast<int>(h)));
			}

			delete b;
		}

		void LegendItem::ResumeChangeEvent()
		{
			_itemChangedSuspend -= 1;
			if (_itemChangedSuspend == 0)
			{
				if (_changeOccured)
				{
					System::Diagnostics::Stopwatch ^sw = gcnew System::Diagnostics::Stopwatch();
					sw->Start();
					OnItemChanged();
					sw->Stop();
					System::Diagnostics::Debug::WriteLine("OnItemChanged time:" + sw->ElapsedMilliseconds);
				}
			}
			// Prevent forcing extra negatives.
			if (_itemChangedSuspend < 0)
			{
				_itemChangedSuspend = 0;
			}
		}

		void LegendItem::SuspendChangeEvent()
		{
			if (_itemChangedSuspend == 0)
			{
				_changeOccured = false;
			}
			_itemChangedSuspend += 1;
		}

		bool LegendItem::Checked::get()
		{
			return _checked;
		}

		void LegendItem::Checked::set(bool value)
		{
			_checked = value;
		}

		List<MenuItem^> ^LegendItem::ContextMenuItems::get()
		{
			return _menuItems;
		}

		void LegendItem::ContextMenuItems::set(List<MenuItem^> ^value)
		{
			_menuItems = value;
		}

		bool LegendItem::ChangesSuspended::get()
		{
			return (_itemChangedSuspend > 0);
		}

		bool LegendItem::IsDragable::get()
		{
			return _isDragable;
		}

		void LegendItem::IsDragable::set(bool value)
		{
			_isDragable = value;
		}

		bool LegendItem::IsExpanded::get()
		{
			return _isExpanded;
		}

		void LegendItem::IsExpanded::set(bool value)
		{
			_isExpanded = value;
		}

		bool LegendItem::IsSelected::get()
		{
			return _isSelected;
		}

		void LegendItem::IsSelected::set(bool value)
		{
			_isSelected = value;
		}

		IEnumerable<ILegendItem^> ^LegendItem::LegendItems::get()
		{
			return nullptr;
		}

		SymbolModes LegendItem::LegendSymbolMode::get()
		{
			return _legendSymbolMode;
		}

		void LegendItem::LegendSymbolMode::set(SymbolModes value)
		{
			_legendSymbolMode = value;
		}

		Size ^LegendItem::GetLegendSymbolSize()
		{
			 return _legendSymbolSize;
		}

		String ^LegendItem::LegendText::get()
		{
			return _legendText;
		}

		void LegendItem::LegendText::set(String ^value)
		{
			_legendText = value;
		}

		LegendTypes LegendItem::LegendType::get()
		{
			return _legendType;
		}

		void LegendItem::LegendType::set(LegendTypes value)
		{
			_legendType = value;
		}

		ILegendItem ^LegendItem::GetParentItem()
		{
			return _parentLegendItem;
		}

		void LegendItem::SetParentItem(ILegendItem ^value)
		{
			OnSetParentItem(value);
		}

		void LegendItem::OnSetParentItem(ILegendItem ^value)
		{
			_parentLegendItem = value;
		}

		void LegendItem::OnItemChanged()
		{
			OnItemChanged(this);
		}

		void LegendItem::OnItemChanged(Object ^sender)
		{
			if (_itemChangedSuspend > 0)
			{
				_changeOccured = true;
				return;
			}
			if (ItemChanged == nullptr)
			{
				return;
			}
			// Enable this to check and see if the event handlers are getting copied accidentally.
			//int count = ItemChanged.GetInvocationList().Count();
			//if (count > 1)
			//{
			//    System.Diagnostics.Debug.WriteLine(ToString() + " has " + count + " ItemChanged handlers.");
			//}
			ItemChanged(sender, gcnew EventArgs());
		}

		void LegendItem::OnRemoveItem()
		{
			RemoveItem(this, gcnew EventArgs());
		}

		bool LegendItem::IsLegendGroup::get()
		{
			return _isLegendGroup;
		}

		void LegendItem::IsLegendGroup::set(bool value)
		{
			_isLegendGroup = value;
		}
	}
}
