#include "DecorationCollectionControl.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::Drawing::Drawing2D;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		DecorationCollectionControl::DecorationCollectionControl()
		{
			InitializeComponent();
			_decorations = gcnew List<ILineDecoration^>();
			lbxItems->DrawItem += gcnew DrawItemEventHandler(this, &DecorationCollectionControl::lbxItems_DrawItem);
		}

		void DecorationCollectionControl::lbxItems_DrawItem(Object ^sender, DrawItemEventArgs ^e)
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
			ILineDecoration ^lineDecoration = dynamic_cast<ILineDecoration^>(lbxItems->Items[e->Index]);
			if (lineDecoration == nullptr)
			{
				return;
			}
			GraphicsPath ^gp = gcnew GraphicsPath();
			gp->AddLine(gcnew Point(e->Bounds.X + 10, e->Bounds.Y + e->Bounds->Height / 2), gcnew Point(e->Bounds->Width - 10, e->Bounds.Y + e->Bounds->Height / 2));
			lineDecoration->Draw(e->Graphics, gp, 1);
			delete gp;
		}

		void DecorationCollectionControl::InitializeComponent()
		{
			this->lbxItems = gcnew System::Windows::Forms::ListBox();
			this->panel1 = gcnew System::Windows::Forms::Panel();
			this->btnDown = gcnew System::Windows::Forms::Button();
			this->btnUp = gcnew System::Windows::Forms::Button();
			this->btnRemove = gcnew System::Windows::Forms::Button();
			this->btnAdd = gcnew System::Windows::Forms::Button();
			this->panel1->SuspendLayout();
			this->SuspendLayout();
			// 
			// lbxItems
			// 
			this->lbxItems->Dock = System::Windows::Forms::DockStyle::Fill;
			this->lbxItems->DrawMode = System::Windows::Forms::DrawMode::OwnerDrawFixed;
			this->lbxItems->FormattingEnabled = true;
			this->lbxItems->ItemHeight = 20;
			this->lbxItems->Location = gcnew System::Drawing::Point(0, 0);
			this->lbxItems->Name = "lbxItems";
			this->lbxItems->Size = gcnew System::Drawing::Size(108, 224);
			this->lbxItems->TabIndex = 0;
			this->lbxItems->SelectedIndexChanged += gcnew System::EventHandler(this, &DecorationCollectionControl::lbxItems_SelectedIndexChanged);
			// 
			// panel1
			// 
			this->panel1->Controls->Add(this->btnDown);
			this->panel1->Controls->Add(this->btnUp);
			this->panel1->Controls->Add(this->btnRemove);
			this->panel1->Controls->Add(this->btnAdd);
			this->panel1->Dock = System::Windows::Forms::DockStyle::Bottom;
			this->panel1->Location = gcnew System::Drawing::Point(0, 237);
			this->panel1->Name = "panel1";
			this->panel1->Size = gcnew System::Drawing::Size(108, 27);
			this->panel1->TabIndex = 1;
			// 
			// btnDown
			// 
			this->btnDown->Image = TopoGraphicxGIS::Images::down;
			this->btnDown->Location = gcnew System::Drawing::Point(77, 0);
			this->btnDown->Name = "btnDown";
			this->btnDown->Size = gcnew System::Drawing::Size(25, 25);
			this->btnDown->TabIndex = 3;
			this->btnDown->UseVisualStyleBackColor = true;
			this->btnDown->Click += gcnew System::EventHandler(this, &DecorationCollectionControl::btnDown_Click);
			// 
			// btnUp
			// 
			this->btnUp->Image = TopoGraphicxGIS::Images::up;
			this->btnUp->Location = gcnew System::Drawing::Point(52, 0);
			this->btnUp->Name = "btnUp";
			this->btnUp->Size = gcnew System::Drawing::Size(25, 25);
			this->btnUp->TabIndex = 2;
			this->btnUp->UseVisualStyleBackColor = true;
			this->btnUp->Click += gcnew System::EventHandler(this, &DecorationCollectionControl::btnUp_Click);
			// 
			// btnRemove
			// 
			this->btnRemove->Image = TopoGraphicxGIS::Images::mnuLayerClear;
			this->btnRemove->Location = gcnew System::Drawing::Point(26, 0);
			this->btnRemove->Name = "btnRemove";
			this->btnRemove->Size = gcnew System::Drawing::Size(25, 25);
			this->btnRemove->TabIndex = 1;
			this->btnRemove->UseVisualStyleBackColor = true;
			this->btnRemove->Click += gcnew System::EventHandler(this, &DecorationCollectionControl::btnRemove_Click);
			// 
			// btnAdd
			// 
			this->btnAdd->Image = TopoGraphicxGIS::Images::mnuLayerAdd;
			this->btnAdd->Location = gcnew System::Drawing::Point(0, 0);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = gcnew System::Drawing::Size(25, 25);
			this->btnAdd->TabIndex = 0;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &DecorationCollectionControl::btnAdd_Click);
			// 
			// DecorationCollectionControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->lbxItems);
			this->Controls->Add(this->panel1);
			this->Name = "DecorationCollectionControl";
			this->Size = gcnew System::Drawing::Size(108, 264);
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void DecorationCollectionControl::lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectedItemChanged();
		}

		void DecorationCollectionControl::OnSelectedItemChanged()
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void DecorationCollectionControl::RefreshList()
		{
			lbxItems->SuspendLayout();
			lbxItems->Items->Clear();
			for each (ILineDecoration ^lineDecoration in _decorations)
			{
				lbxItems->Items->Insert(0, lineDecoration);
			}
			lbxItems->ResumeLayout();
		}

		ILineDecoration ^DecorationCollectionControl::SelectedDecoration::get()
		{
			if (lbxItems == nullptr)
			{
				return nullptr;
			}
			if (lbxItems->SelectedItem == nullptr)
			{
				return nullptr;
			}
			return dynamic_cast<ILineDecoration^>(lbxItems->SelectedItem);
		}

		void DecorationCollectionControl::SelectedDecoration::set(ILineDecoration ^value)
		{
			if (lbxItems == nullptr)
			{
				return;
			}
			lbxItems->SelectedItem = value;
		}

		IList<ILineDecoration^> ^DecorationCollectionControl::Decorations::get()
		{
			return _decorations;
		}

		void DecorationCollectionControl::Decorations::set(IList<ILineDecoration^> ^value)
		{
			_decorations = value;
			RefreshList();
		}

		void DecorationCollectionControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			OnAdd();
		}

		void DecorationCollectionControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			ILineDecoration ^lineDecoration = dynamic_cast<ILineDecoration^>(lbxItems->SelectedItem);
			if (lineDecoration == nullptr)
			{
				return;
			}
			_decorations->DecreaseIndex<ILineDecoration^>(lineDecoration);
			RefreshList();
			lbxItems->SelectedItem = lineDecoration;
			OnOrderChanged();
		}

		void DecorationCollectionControl::btnRemove_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			ILineDecoration ^lineDecoration = dynamic_cast<ILineDecoration^>(lbxItems->SelectedItem);
			int index = _decorations->IndexOf(lineDecoration);
			_decorations->Remove(lineDecoration);
			RefreshList();
			if (_decorations->Count == 0)
			{
				return;
			}
			if (index >= _decorations->Count)
			{
				index -= 1;
			}
			lbxItems->SelectedIndex = index;
			OnRemoveClick();
		}

		void DecorationCollectionControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			ILineDecoration ^lineDecoration = dynamic_cast<ILineDecoration^>(lbxItems->SelectedItem);
			if (lineDecoration == nullptr)
			{
				return;
			}
			_decorations->IncreaseIndex<ILineDecoration^>(lineDecoration);
			RefreshList();
			lbxItems->SelectedItem = lineDecoration;
			OnOrderChanged();
		}

		void DecorationCollectionControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void DecorationCollectionControl::OnAdd()
		{
			AddClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void DecorationCollectionControl::OnListChanged()
		{
			ListChanged(this, gcnew EventArgs());
		}

		void DecorationCollectionControl::OnRemoveClick()
		{
			RemoveClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void DecorationCollectionControl::OnOrderChanged()
		{
			OrderChanged(this, gcnew EventArgs());
			OnListChanged();
		}
	}
}
