#include "SymbolCollectionControl.h"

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

		SymbolCollectionControl::SymbolCollectionControl()
		{
			InitializeComponent();
			_symbols = gcnew List<ISymbol^>();
			lbxItems->DrawItem += gcnew DrawItemEventHandler(this, &SymbolCollectionControl::lbxItems_DrawItem);
		}

		void SymbolCollectionControl::lbxItems_DrawItem(Object ^sender, DrawItemEventArgs ^e)
		{
			if (e->Index == -1)
			{
				return;
			}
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
			ISymbol ^stroke = dynamic_cast<ISymbol^>(lbxItems->Items[e->Index]);
			if (stroke == nullptr)
			{
				return;
			}
			Matrix ^old = e->Graphics.Transform;
			Matrix ^shift = e->Graphics.Transform;
			Size2D ^size = _symbols->GetBoundingSize();
			double scaleSize = 1;
			if (_scaleMode == ScaleModes::Geographic || size->Height > 14)
			{
				scaleSize = (ItemHeight - 6) / size->Height;
			}
			shift->Translate(e->Bounds->Left + e->Bounds->Width / 2, e->Bounds->Top + e->Bounds->Height / 2);
			//shift.Translate(-(float)(size.Width * scaleSize / 2), -(float)(size.Height * scaleSize / 2));
			e->Graphics->Transform = shift;
			stroke->Draw(e->Graphics, scaleSize);
			e->Graphics->Transform = old;
		}

		void SymbolCollectionControl::InitializeComponent()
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
			this->lbxItems->SelectedIndexChanged += gcnew System::EventHandler(this, &SymbolCollectionControl::lbxItems_SelectedIndexChanged);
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
			this->btnDown->Click += gcnew System::EventHandler(this, &SymbolCollectionControl::btnDown_Click);
			// 
			// btnUp
			// 
			this->btnUp->Image = TopoGraphicxGIS::Images::up;
			this->btnUp->Location = gcnew System::Drawing::Point(52, 0);
			this->btnUp->Name = "btnUp";
			this->btnUp->Size = gcnew System::Drawing::Size(25, 25);
			this->btnUp->TabIndex = 2;
			this->btnUp->UseVisualStyleBackColor = true;
			this->btnUp->Click += gcnew System::EventHandler(this, &SymbolCollectionControl::btnUp_Click);
			// 
			// btnRemove
			// 
			this->btnRemove->Image = TopoGraphicxGIS::Images::mnuLayerClear;
			this->btnRemove->Location = gcnew System::Drawing::Point(26, 0);
			this->btnRemove->Name = "btnRemove";
			this->btnRemove->Size = gcnew System::Drawing::Size(25, 25);
			this->btnRemove->TabIndex = 1;
			this->btnRemove->UseVisualStyleBackColor = true;
			this->btnRemove->Click += gcnew System::EventHandler(this, &SymbolCollectionControl::btnRemove_Click);
			// 
			// btnAdd
			// 
			this->btnAdd->Image = TopoGraphicxGIS::Images::mnuLayerAdd;
			this->btnAdd->Location = gcnew System::Drawing::Point(0, 0);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = gcnew System::Drawing::Size(25, 25);
			this->btnAdd->TabIndex = 0;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &SymbolCollectionControl::btnAdd_Click);
			// 
			// SymbolCollectionControl
			// 
			this->AutoScaleDimensions = gcnew System::Drawing::SizeF(6.0F, 13.0F);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->Controls->Add(this->lbxItems);
			this->Controls->Add(this->panel1);
			this->Name = "SymbolCollectionControl";
			this->Size = gcnew System::Drawing::Size(108, 264);
			this->panel1->ResumeLayout(false);
			this->ResumeLayout(false);

		}

		void SymbolCollectionControl::lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectedItemChanged();
		}

		void SymbolCollectionControl::OnSelectedItemChanged()
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void SymbolCollectionControl::RefreshList()
		{
			lbxItems->SuspendLayout();
			lbxItems->Items->Clear();
			for each (ISymbol ^stroke in _symbols)
			{
				lbxItems->Items->Insert(0, stroke);
			}
			lbxItems->ResumeLayout();
		}

		int SymbolCollectionControl::ItemHeight::get()
		{
			return lbxItems->ItemHeight;
		}

		void SymbolCollectionControl::ItemHeight::set(int value)
		{
			lbxItems->ItemHeight = value;
		}

		ScaleModes ^SymbolCollectionControl::ScaleMode::get()
		{
			return _scaleMode;
		}

		void SymbolCollectionControl::ScaleMode::set(ScaleModes ^value)
		{
			_scaleMode = value;
		}

		ISymbol ^SymbolCollectionControl::SelectedSymbol::get()
		{
			if (lbxItems == nullptr)
			{
				return nullptr;
			}
			if (lbxItems->SelectedItem == nullptr)
			{
				return nullptr;
			}
			return dynamic_cast<ISymbol^>(lbxItems->SelectedItem);
		}

		void SymbolCollectionControl::SelectedSymbol::set(ISymbol ^value)
		{
			if (lbxItems == nullptr)
			{
				return;
			}
			lbxItems->SelectedItem = value;
		}

		IList<ISymbol^> ^SymbolCollectionControl::Symbols::get()
		{
			return _symbols;
		}

		void SymbolCollectionControl::Symbols::set(IList<ISymbol^> ^value)
		{
			_symbols = value;
			RefreshList();
		}

		void SymbolCollectionControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			OnAdd();
			RefreshList();
		}

		void SymbolCollectionControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			ISymbol ^stroke = dynamic_cast<ISymbol^>(lbxItems->SelectedItem);
			if (stroke == nullptr)
			{
				return;
			}
			_symbols->DecreaseIndex<ISymbol^>(stroke);
			RefreshList();
			lbxItems->SelectedItem = stroke;
			OnOrderChanged();
		}

		void SymbolCollectionControl::btnRemove_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			ISymbol ^stroke = dynamic_cast<ISymbol^>(lbxItems->SelectedItem);
			int index = _symbols->IndexOf(stroke);
			_symbols->Remove(stroke);
			RefreshList();
			if (_symbols->Count == 0)
			{
				return;
			}
			if (index >= _symbols->Count)
			{
				index -= 1;
			}
			lbxItems->SelectedIndex = index;
			OnRemoveClick();
		}

		void SymbolCollectionControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			ISymbol ^stroke = dynamic_cast<ISymbol^>(lbxItems->SelectedItem);
			if (stroke == nullptr)
			{
				return;
			}
			_symbols->IncreaseIndex<ISymbol^>(stroke);
			RefreshList();
			lbxItems->SelectedItem = stroke;
			OnOrderChanged();
		}

		void SymbolCollectionControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void SymbolCollectionControl::OnAdd()
		{
			AddClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void SymbolCollectionControl::OnListChanged()
		{
			ListChanged(this, gcnew EventArgs());
		}

		void SymbolCollectionControl::OnRemoveClick()
		{
			RemoveClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void SymbolCollectionControl::OnOrderChanged()
		{
			OrderChanged(this, gcnew EventArgs());
			OnListChanged();
		}
	}
}
