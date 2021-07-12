#include "StrokeCollectionControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		StrokeCollectionControl::StrokeCollectionControl()
		{
			InitializeComponent();
			_strokes = gcnew List<IStroke^>();
			_lbxItems->DrawItem += LbxItemsDrawItem;
		}

		void StrokeCollectionControl::LbxItemsDrawItem(Object ^sender, DrawItemEventArgs ^e)
		{
			Rectangle ^outer = gcnew Rectangle(e->Bounds.X, e->Bounds.Y, e->Bounds->Width, e->Bounds->Height);
			if ((e->State & DrawItemState::Selected) == DrawItemState::Selected)
			{
				e->Graphics.FillRectangle(SystemBrushes::Highlight, outer);
			}
			else
			{
				Brush ^b = gcnew SolidBrush(BackColor);
				e->Graphics.FillRectangle(b, outer);
				delete b;
			}
			Rectangle ^inner = gcnew Rectangle(e->Bounds.X + 5, e->Bounds.Y + 1, e->Bounds->Width - 10, e->Bounds->Height - 3);
			e->Graphics.FillRectangle(Brushes::White, inner);
			e->Graphics.DrawRectangle(Pens::Black, inner);
			IStroke ^stroke = dynamic_cast<IStroke^>(_lbxItems->Items[e->Index]);
			if (stroke == nullptr)
			{
				return;
			}
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddLine(gcnew Point(e->Bounds.X + 10, e->Bounds.Y + e->Bounds->Height / 2), gcnew Point(e->Bounds->Width - 10, e->Bounds.Y + e->Bounds->Height / 2));
			stroke->DrawPath(e->Graphics, gp, 1);
			delete gp;
		}

		void StrokeCollectionControl::InitializeComponent()
		{
			this->_lbxItems = gcnew System::Windows::Forms::ListBox();
			this->_panel1 = gcnew System::Windows::Forms::Panel();
			this->_btnDown = gcnew System::Windows::Forms::Button();
			this->_btnUp = gcnew System::Windows::Forms::Button();
			this->_btnRemove = gcnew System::Windows::Forms::Button();
			this->_btnAdd = gcnew System::Windows::Forms::Button();
			this->_panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// _lbxItems
			// 
			this->_lbxItems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_lbxItems->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->_lbxItems->FormattingEnabled = true;
			this->_lbxItems->ItemHeight = 20;
			this->_lbxItems->Location = gcnew System::Drawing::Point(0, 0);
			this->_lbxItems->Name = "_lbxItems";
			this->_lbxItems->Size = gcnew System::Drawing::Size(108, 224);
			this->_lbxItems->TabIndex = 0;
			this->_lbxItems->SelectedIndexChanged += gcnew System::EventHandler(this, &StrokeCollectionControl::lbxItems_SelectedIndexChanged);
			// 
			// _panel1
			// 
			this->_panel1->Controls->Add(this->_btnDown);
			this->_panel1->Controls->Add(this->_btnUp);
			this->_panel1->Controls->Add(this->_btnRemove);
			this->_panel1->Controls->Add(this->_btnAdd);
			this->_panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->_panel1->Location = gcnew System::Drawing::Point(0, 237);
			this->_panel1->Name = "_panel1";
			this->_panel1->Size = gcnew System::Drawing::Size(108, 27);
			this->_panel1->TabIndex = 1;
			// 
			// _btnDown
			// 
			this->_btnDown->Image = TopoGraphicxGIS::Images::down;
			this->_btnDown->Location = gcnew System::Drawing::Point(77, 0);
			this->_btnDown->Name = "_btnDown";
			this->_btnDown->Size = gcnew System::Drawing::Size(25, 25);
			this->_btnDown->TabIndex = 3;
			this->_btnDown->UseVisualStyleBackColor = true;
			this->_btnDown->Click += gcnew System::EventHandler(this, &StrokeCollectionControl::btnDown_Click);
			// 
			// _btnUp
			// 
			this->_btnUp->Image = TopoGraphicxGIS::Images::up;
			this->_btnUp->Location = gcnew System::Drawing::Point(52, 0);
			this->_btnUp->Name = "_btnUp";
			this->_btnUp->Size = gcnew System::Drawing::Size(25, 25);
			this->_btnUp->TabIndex = 2;
			this->_btnUp->UseVisualStyleBackColor = true;
			this->_btnUp->Click += gcnew System::EventHandler(this, &StrokeCollectionControl::btnUp_Click);
			// 
			// _btnRemove
			// 
			this->_btnRemove->Image = TopoGraphicxGIS::Images::mnuLayerClear;
			this->_btnRemove->Location = gcnew System::Drawing::Point(26, 0);
			this->_btnRemove->Name = "_btnRemove";
			this->_btnRemove->Size = gcnew System::Drawing::Size(25, 25);
			this->_btnRemove->TabIndex = 1;
			this->_btnRemove->UseVisualStyleBackColor = true;
			this->_btnRemove->Click += gcnew System::EventHandler(this, &StrokeCollectionControl::btnRemove_Click);
			// 
			// _btnAdd
			// 
			this->_btnAdd->Image = TopoGraphicxGIS::Images::mnuLayerAdd;
			this->_btnAdd->Location = gcnew System::Drawing::Point(0, 0);
			this->_btnAdd->Name = "_btnAdd";
			this->_btnAdd->Size = gcnew System::Drawing::Size(25, 25);
			this->_btnAdd->TabIndex = 0;
			this->_btnAdd->UseVisualStyleBackColor = true;
			this->_btnAdd->Click += gcnew System::EventHandler(this, &StrokeCollectionControl::btnAdd_Click);
			// 
			// StrokeCollectionControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->_lbxItems);
			this->Controls->Add(this->_panel1);
			this->Name = "StrokeCollectionControl";
			this->Size = gcnew System::Drawing::Size(108, 264);
			this->_panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void StrokeCollectionControl::lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectedItemChanged();
		}

		void StrokeCollectionControl::OnSelectedItemChanged()
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void StrokeCollectionControl::RefreshList()
		{
			_lbxItems->SuspendLayout();
			_lbxItems->Items->Clear();
			for each (IStroke ^stroke in _strokes)
			{
				_lbxItems->Items->Insert(0, stroke);
			}
			_lbxItems->ResumeLayout();
		}

		IStroke ^StrokeCollectionControl::SelectedStroke::get()
		{
			if (_lbxItems == nullptr)
			{
				return nullptr;
			}
			if (_lbxItems->SelectedItem == nullptr)
			{
				return nullptr;
			}
			return dynamic_cast<IStroke^>(_lbxItems->SelectedItem);
		}

		void StrokeCollectionControl::SelectedStroke::set(IStroke ^value)
		{
			if (_lbxItems == nullptr)
			{
				return;
			}
			_lbxItems->SelectedItem = value;
		}

		IList<IStroke^> ^StrokeCollectionControl::Strokes::get()
		{
			return _strokes;
		}

		void StrokeCollectionControl::Strokes::set(IList<IStroke^> ^value)
		{
			_strokes = value;
			RefreshList();
		}

		void StrokeCollectionControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			OnAdd();
			RefreshList();
		}

		void StrokeCollectionControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (_lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			IStroke ^stroke = dynamic_cast<IStroke^>(_lbxItems->SelectedItem);
			if (stroke == nullptr)
			{
				return;
			}
			_strokes->DecreaseIndex(stroke);
			RefreshList();
			_lbxItems->SelectedItem = stroke;
			OnOrderChanged();
		}

		void StrokeCollectionControl::btnRemove_Click(Object ^sender, EventArgs ^e)
		{
			if (_lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			IStroke ^stroke = dynamic_cast<IStroke^>(_lbxItems->SelectedItem);
			int index = _strokes->IndexOf(stroke);
			_strokes->Remove(stroke);
			RefreshList();
			if (_strokes->Count == 0)
			{
				return;
			}
			if (index >= _strokes->Count)
			{
				index -= 1;
			}
			_lbxItems->SelectedIndex = index;
			OnRemoveClick();
		}

		void StrokeCollectionControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (_lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			IStroke ^stroke = dynamic_cast<IStroke^>(_lbxItems->SelectedItem);
			if (stroke == nullptr)
			{
				return;
			}
			_strokes->IncreaseIndex(stroke);
			RefreshList();
			_lbxItems->SelectedItem = stroke;
			OnOrderChanged();
		}

		void StrokeCollectionControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void StrokeCollectionControl::OnAdd()
		{
			AddClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void StrokeCollectionControl::OnListChanged()
		{
			ListChanged(this, gcnew EventArgs());
		}

		void StrokeCollectionControl::OnRemoveClick()
		{
			RemoveClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void StrokeCollectionControl::OnOrderChanged()
		{
			OrderChanged(this, gcnew EventArgs());
			OnListChanged();
		}
	}
}
