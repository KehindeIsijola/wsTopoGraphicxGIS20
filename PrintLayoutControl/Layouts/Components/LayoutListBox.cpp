#include "LayoutListBox.h"
#include "LayoutControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Layout::Elements;
namespace TopoGraphicxGIS
{
	namespace Layout
	{

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutListBox::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutListBox::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			if (value == nullptr)
			{
				return;
			}
			_layoutControl = value;
			_layoutControl->SelectionChanged += gcnew System::EventHandler(this, &LayoutListBox::_layoutControl_SelectionChanged);
			_layoutControl->ElementsChanged += gcnew System::EventHandler(this, &LayoutListBox::_layoutControl_ElementsChanged);
			RefreshList();
		}

		LayoutListBox::LayoutListBox()
		{
			InitializeComponent();
			_suppressSelectionChange = false;
			_lbxItems->DrawItem += gcnew DrawItemEventHandler(this, &LayoutListBox::lbxItems_DrawItem);
		}

		void LayoutListBox::lbxItems_DrawItem(Object ^sender, DrawItemEventArgs ^e)
		{
			if (e->Index == -1)
			{
				return;
			}
			Rectangle ^outer = gcnew Rectangle(e->Bounds.X, e->Bounds.Y, e->Bounds->Width, e->Bounds->Height);
			SolidBrush ^textBrush;
			if ((e->State & DrawItemState::Selected) == DrawItemState::Selected)
			{
				e->Graphics.FillRectangle(SystemBrushes::Highlight, outer);
				textBrush = gcnew SolidBrush(Color::White);
			}
			else
			{
				textBrush = gcnew SolidBrush(Color::Black);
				e->Graphics.FillRectangle(Brushes::White, outer);
			}
			Rectangle ^thumbRect = gcnew Rectangle(outer->X + 3, outer->Y + 3, 32, 32);
			e->Graphics.FillRectangle(Brushes::White, thumbRect);
			if ((dynamic_cast<LayoutElement^>(_lbxItems->Items[e->Index]))->ThumbNail != nullptr)
			{
				e->Graphics.DrawImage((dynamic_cast<LayoutElement^>(_lbxItems->Items[e->Index]))->ThumbNail, thumbRect);
			}
			thumbRect->X--;
			thumbRect->Y--;
			thumbRect->Width++;
			thumbRect->Height++;
			e->Graphics.DrawRectangle(Pens::Black, thumbRect);

			SizeF ^TextSize = e->Graphics.MeasureString((dynamic_cast<LayoutElement^>(_lbxItems->Items[e->Index]))->Name, this->Font);
			Rectangle ^textRectangle = gcnew Rectangle(outer->X + 40, outer->Y, outer->Width - 40, outer->Height);
			StringFormat ^drawFormat = gcnew StringFormat();
			drawFormat->Alignment = StringAlignment::Near;
			drawFormat->FormatFlags = StringFormatFlags::NoWrap;
			drawFormat->LineAlignment = StringAlignment::Center;
			drawFormat->Trimming = StringTrimming::EllipsisCharacter;
			e->Graphics.DrawString((dynamic_cast<LayoutElement^>(_lbxItems->Items[e->Index]))->Name, this->Font, textBrush, textRectangle, drawFormat);

			//Little clean up code
			delete drawFormat;
			delete textBrush;
		}

		void LayoutListBox::InitializeComponent()
		{
			this->_lbxItems = gcnew System::Windows::Forms::ListBox();
			this->_btnPanel = gcnew System::Windows::Forms::Panel();
			this->_btnDown = gcnew System::Windows::Forms::Button();
			this->_btnUp = gcnew System::Windows::Forms::Button();
			this->_btnRemove = gcnew System::Windows::Forms::Button();
			this->_listPanel = gcnew System::Windows::Forms::Panel();
			this->_btnPanel->SuspendLayout();
			this->_listPanel->SuspendLayout();
			this->SuspendLayout();
			// 
			// _lbxItems
			// 
			this->_lbxItems->BorderStyle = System::Windows::Forms::BorderStyle::None;
			this->_lbxItems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_lbxItems->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->_lbxItems->FormattingEnabled = true;
			this->_lbxItems->ItemHeight = 38;
			this->_lbxItems->Location = gcnew System::Drawing::Point(0, 0);
			this->_lbxItems->Name = "_lbxItems";
			this->_lbxItems->SelectionMode = System::Windows::Forms::SelectionMode::MultiExtended;
			this->_lbxItems->Size = gcnew System::Drawing::Size(108, 228);
			this->_lbxItems->TabIndex = 0;
			this->_lbxItems->SelectedIndexChanged += gcnew System::EventHandler(this, &LayoutListBox::lbxItems_SelectedIndexChanged);
			// 
			// _btnPanel
			// 
			this->_btnPanel->Controls->Add(this->_btnDown);
			this->_btnPanel->Controls->Add(this->_btnUp);
			this->_btnPanel->Controls->Add(this->_btnRemove);
			this->_btnPanel->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->_btnPanel->Location = gcnew System::Drawing::Point(0, 232);
			this->_btnPanel->Name = "_btnPanel";
			this->_btnPanel->Size = gcnew System::Drawing::Size(108, 32);
			this->_btnPanel->TabIndex = 1;
			// 
			// _btnDown
			// 
			this->_btnDown->Image = TopoGraphicxGIS::Images::down;
			this->_btnDown->Location = gcnew System::Drawing::Point(32, 3);
			this->_btnDown->Name = "_btnDown";
			this->_btnDown->Size = gcnew System::Drawing::Size(26, 26);
			this->_btnDown->TabIndex = 3;
			this->_btnDown->UseVisualStyleBackColor = true;
			this->_btnDown->Click += gcnew System::EventHandler(this, &LayoutListBox::btnDown_Click);
			// 
			// _btnUp
			// 
			this->_btnUp->Image = TopoGraphicxGIS::Images::up;
			this->_btnUp->Location = gcnew System::Drawing::Point(3, 3);
			this->_btnUp->Name = "_btnUp";
			this->_btnUp->Size = gcnew System::Drawing::Size(26, 26);
			this->_btnUp->TabIndex = 2;
			this->_btnUp->UseVisualStyleBackColor = true;
			this->_btnUp->Click += gcnew System::EventHandler(this, &LayoutListBox::btnUp_Click);
			// 
			// _btnRemove
			// 
			this->_btnRemove->Anchor = (safe_cast<System::Windows::Forms::AnchorStyles^>((System::Windows::Forms::AnchorStyles::Top | System::Windows::Forms::AnchorStyles::Right)));
			this->_btnRemove->Image = TopoGraphicxGIS::Images::mnuLayerClear;
			this->_btnRemove->Location = gcnew System::Drawing::Point(79, 3);
			this->_btnRemove->Name = "_btnRemove";
			this->_btnRemove->Size = gcnew System::Drawing::Size(26, 26);
			this->_btnRemove->TabIndex = 1;
			this->_btnRemove->UseVisualStyleBackColor = true;
			this->_btnRemove->Click += gcnew System::EventHandler(this, &LayoutListBox::btnRemove_Click);
			// 
			// _listPanel
			// 
			this->_listPanel->BackColor = System::Drawing::Color::White;
			this->_listPanel->Controls->Add(this->_lbxItems);
			this->_listPanel->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_listPanel->Location = gcnew System::Drawing::Point(0, 0);
			this->_listPanel->Name = "_listPanel";
			this->_listPanel->Size = gcnew System::Drawing::Size(108, 232);
			this->_listPanel->TabIndex = 2;
			// 
			// LayoutListBox
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->_listPanel);
			this->Controls->Add(this->_btnPanel);
			this->Name = "LayoutListBox";
			this->Size = gcnew System::Drawing::Size(108, 264);
			this->KeyUp += gcnew System::Windows::Forms::KeyEventHandler(this, &LayoutListBox::LayoutListBox_KeyUp);
			this->_btnPanel->ResumeLayout(false);
			this->_listPanel->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void LayoutListBox::RefreshList()
		{
			_lbxItems->SuspendLayout();

			//We clear the old list
			_lbxItems->Items->Clear();

			//Updates the list of elements
			for each (LayoutElement ^le in _layoutControl->LayoutElements->ToArray())
			{
				_lbxItems->Items->Add(le);
				le->ThumbnailChanged += gcnew System::EventHandler(this, &LayoutListBox::le_ThumbnailChanged);
			}

			//Updates the selection list            
			for each (LayoutElement ^le in _layoutControl->SelectedLayoutElements->ToArray())
			{
				_lbxItems->SelectedItems->Add(le);
			}

			_lbxItems->ResumeLayout();
		}

		void LayoutListBox::le_ThumbnailChanged(Object ^sender, EventArgs ^e)
		{
			_lbxItems->Invalidate();
		}

		void LayoutListBox::_layoutControl_ElementsChanged(Object ^sender, EventArgs ^e)
		{
			if (_suppressSelectionChange == true)
			{
				return;
			}
			_suppressSelectionChange = true;
			RefreshList();
			_suppressSelectionChange = false;
		}

		void LayoutListBox::_layoutControl_SelectionChanged(Object ^sender, EventArgs ^e)
		{
			if (_suppressSelectionChange == true)
			{
				return;
			}
			_suppressSelectionChange = true;
			RefreshList();
			_suppressSelectionChange = false;
		}

		void LayoutListBox::lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			if (_suppressSelectionChange == true)
			{
				return;
			}
			_suppressSelectionChange = true;
			_layoutControl->SuspendLayout();
			_layoutControl->ClearSelection();
			_layoutControl->AddToSelection(gcnew List<LayoutElement^>(_lbxItems->SelectedItems.OfType<LayoutElement^>()));
			_layoutControl->ResumeLayout();
			_suppressSelectionChange = false;
		}

		void LayoutListBox::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->MoveSelectionDown();
		}

		void LayoutListBox::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->MoveSelectionUp();
		}

		void LayoutListBox::btnRemove_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->DeleteSelected();
		}

		void LayoutListBox::LayoutListBox_KeyUp(Object ^sender, KeyEventArgs ^e)
		{
			switch (e->KeyCode)
			{
				case Keys->Delete:
					_layoutControl->DeleteSelected();
					break;
				case Keys->F5:
					_layoutControl->RefreshElements();
					break;
				default:
					break;
			}
		}

		void LayoutListBox::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}
	}
}
