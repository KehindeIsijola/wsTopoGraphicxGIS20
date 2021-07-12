#include "SymbolizerCollectionControl.h"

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

		SymbolizerCollectionControl::SymbolizerCollectionControl()
		{
			InitializeComponent();
			_symbolizers = gcnew List<IFeatureSymbolizer^>();
			lbxItems->DrawItem += gcnew DrawItemEventHandler(this, &SymbolizerCollectionControl::lbxItems_DrawItem);
		}

		void SymbolizerCollectionControl::lbxItems_DrawItem(Object ^sender, DrawItemEventArgs ^e)
		{
			if (e->Index == -1)
			{
				return;
			}

			//prepare to draw the rectangle for symbol display and selection            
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

			//draw the symbolizer itself
			PointSymbolizer ^pointSym = dynamic_cast<PointSymbolizer^>(lbxItems->Items[e->Index]);
			if (pointSym != nullptr)
			{
				DrawPointSymbolizer(pointSym, e->Graphics, inner);
				return;
			}

			LineSymbolizer ^lineSym = dynamic_cast<LineSymbolizer^>(lbxItems->Items[e->Index]);
			if (lineSym != nullptr)
			{
				DrawLineSymbolizer(lineSym, e->Graphics, inner);
				return;
			}

			PolygonSymbolizer ^polySym = dynamic_cast<PolygonSymbolizer^>(lbxItems->Items[e->Index]);
			if (polySym != nullptr)
			{
				DrawPolygonSymbolizer(polySym, e->Graphics, inner);
				return;
			}

			//IFeatureSymbolizer sym = lbxItems.Items[e.Index] as IFeatureSymbolizer;
			//if (sym == null) return;
			//Matrix old = e.Graphics.Transform;
			//Matrix shift = e.Graphics.Transform;
			//Size2D size = _symbolizers.GetBoundingSize();
			//double scaleSize = 1;
			//if (_scaleMode == ScaleModes.Geographic || size.Height > 14)
			//{
			//    scaleSize = (ItemHeight - 6) / size.Height;
			//}
			//shift.Translate(e.Bounds.Left + e.Bounds.Width / 2, e.Bounds.Top + e.Bounds.Height / 2);
			////shift.Translate(-(float)(size.Width * scaleSize / 2), -(float)(size.Height * scaleSize / 2));
			//e.Graphics.Transform = shift;
			//sym.Draw(e.Graphics, scaleSize);
			//e.Graphics.Transform = old;
		}

		void SymbolizerCollectionControl::InitializeComponent()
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
			this->lbxItems->SelectedIndexChanged += gcnew System::EventHandler(this, &SymbolizerCollectionControl::lbxItems_SelectedIndexChanged);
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
			this->btnDown->Image = TopoGraphicxGIS::Resource1::down;
			this->btnDown->Location = gcnew System::Drawing::Point(77, 0);
			this->btnDown->Name = "btnDown";
			this->btnDown->Size = gcnew System::Drawing::Size(25, 25);
			this->btnDown->TabIndex = 3;
			this->btnDown->UseVisualStyleBackColor = true;
			this->btnDown->Click += gcnew System::EventHandler(this, &SymbolizerCollectionControl::btnDown_Click);
			// 
			// btnUp
			// 
			this->btnUp->Image = TopoGraphicxGIS::Resource1::up;
			this->btnUp->Location = gcnew System::Drawing::Point(52, 0);
			this->btnUp->Name = "btnUp";
			this->btnUp->Size = gcnew System::Drawing::Size(25, 25);
			this->btnUp->TabIndex = 2;
			this->btnUp->UseVisualStyleBackColor = true;
			this->btnUp->Click += gcnew System::EventHandler(this, &SymbolizerCollectionControl::btnUp_Click);
			// 
			// btnRemove
			// 
			this->btnRemove->Image = TopoGraphicxGIS::Resource1::mnuLayerClear;
			this->btnRemove->Location = gcnew System::Drawing::Point(26, 0);
			this->btnRemove->Name = "btnRemove";
			this->btnRemove->Size = gcnew System::Drawing::Size(25, 25);
			this->btnRemove->TabIndex = 1;
			this->btnRemove->UseVisualStyleBackColor = true;
			this->btnRemove->Click += gcnew System::EventHandler(this, &SymbolizerCollectionControl::btnRemove_Click);
			// 
			// btnAdd
			// 
			this->btnAdd->Image = TopoGraphicxGIS::Resource1::mnuLayerAdd;
			this->btnAdd->Location = gcnew System::Drawing::Point(0, 0);
			this->btnAdd->Name = "btnAdd";
			this->btnAdd->Size = gcnew System::Drawing::Size(25, 25);
			this->btnAdd->TabIndex = 0;
			this->btnAdd->UseVisualStyleBackColor = true;
			this->btnAdd->Click += gcnew System::EventHandler(this, &SymbolizerCollectionControl::btnAdd_Click);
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

		void SymbolizerCollectionControl::lbxItems_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			OnSelectedItemChanged();
		}

		void SymbolizerCollectionControl::OnSelectedItemChanged()
		{
			SelectedItemChanged(this, gcnew EventArgs());
		}

		void SymbolizerCollectionControl::RefreshList()
		{
			lbxItems->SuspendLayout();
			lbxItems->Items->Clear();
			for each (IFeatureSymbolizer ^sym in _symbolizers)
			{
				lbxItems->Items->Insert(0, sym);
			}
			lbxItems->ResumeLayout();
		}

		void SymbolizerCollectionControl::DrawLineSymbolizer(LineSymbolizer ^sym, Graphics ^g, Rectangle ^rect)
		{
			if (sym != nullptr)
			{
				g->FillRectangle(Brushes::White, rect);
				System::Drawing::Drawing2D::GraphicsPath ^gp = gcnew System::Drawing::Drawing2D::GraphicsPath();
				gp->AddLine(10, rect->Height / 2, rect->Width - 20, rect->Height / 2);
				for each (IStroke ^stroke in sym->Strokes)
				{
					stroke->DrawPath(g, gp, 1);
				}
				delete gp;
			}
		}

		void SymbolizerCollectionControl::DrawPointSymbolizer(PointSymbolizer ^sym, Graphics ^g, Rectangle ^rect)
		{
			if (sym != nullptr)
			{
				g->Clear(Color::White);
				Matrix ^shift = g->Transform;
				shift->Translate(rect->Width / 2, rect->Height / 2);
				g->Transform = shift;
				double scale = 1;
				if (sym->ScaleMode == ScaleModes::Geographic || sym->Size->Height > (rect->Height - 6))
				{
					scale = (rect->Height - 6) / sym->Size->Height;
				}
				sym->Draw(g, scale);
			}
		}

		void SymbolizerCollectionControl::DrawPolygonSymbolizer(PolygonSymbolizer ^sym, Graphics ^g, Rectangle ^rect)
		{
			if (sym != nullptr)
			{
				g->Clear(Color::White);
				Rectangle ^rect2 = gcnew Rectangle(5, 5, rect->Width - 10, rect->Height - 10);
				sym->Draw(g, rect2);
			}
		}

		int SymbolizerCollectionControl::ItemHeight::get()
		{
			return lbxItems->ItemHeight;
		}

		void SymbolizerCollectionControl::ItemHeight::set(int value)
		{
			lbxItems->ItemHeight = value;
		}

		ScaleModes ^SymbolizerCollectionControl::ScaleMode::get()
		{
			return _scaleMode;
		}

		void SymbolizerCollectionControl::ScaleMode::set(ScaleModes ^value)
		{
			_scaleMode = value;
		}

		IFeatureSymbolizer ^SymbolizerCollectionControl::SelectedSymbol::get()
		{
			if (lbxItems == nullptr)
			{
				return nullptr;
			}
			if (lbxItems->SelectedItem == nullptr)
			{
				return nullptr;
			}
			return dynamic_cast<IFeatureSymbolizer^>(lbxItems->SelectedItem);
		}

		void SymbolizerCollectionControl::SelectedSymbol::set(IFeatureSymbolizer ^value)
		{
			if (lbxItems == nullptr)
			{
				return;
			}
			lbxItems->SelectedItem = value;
		}

		IList<IFeatureSymbolizer^> ^SymbolizerCollectionControl::Symbols::get()
		{
			return _symbolizers;
		}

		void SymbolizerCollectionControl::Symbols::set(IList<IFeatureSymbolizer^> ^value)
		{
			_symbolizers = value;
			RefreshList();
		}

		void SymbolizerCollectionControl::btnAdd_Click(Object ^sender, EventArgs ^e)
		{
			OnAdd();
			RefreshList();
		}

		void SymbolizerCollectionControl::btnDown_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			IFeatureSymbolizer ^sym = dynamic_cast<IFeatureSymbolizer^>(lbxItems->SelectedItem);
			if (sym == nullptr)
			{
				return;
			}
			_symbolizers->DecreaseIndex<IFeatureSymbolizer^>(sym);
			RefreshList();
			lbxItems->SelectedItem = sym;
			OnOrderChanged();
		}

		void SymbolizerCollectionControl::btnRemove_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			IFeatureSymbolizer ^sym = dynamic_cast<IFeatureSymbolizer^>(lbxItems->SelectedItem);
			int index = _symbolizers->IndexOf(sym);
			_symbolizers->Remove(sym);
			RefreshList();
			if (_symbolizers->Count == 0)
			{
				return;
			}
			if (index >= _symbolizers->Count)
			{
				index -= 1;
			}
			lbxItems->SelectedIndex = index;
			OnRemoveClick();
		}

		void SymbolizerCollectionControl::btnUp_Click(Object ^sender, EventArgs ^e)
		{
			if (lbxItems->SelectedItem == nullptr)
			{
				return;
			}
			IFeatureSymbolizer ^sym = dynamic_cast<IFeatureSymbolizer^>(lbxItems->SelectedItem);
			if (sym == nullptr)
			{
				return;
			}
			_symbolizers->IncreaseIndex<IFeatureSymbolizer^>(sym);
			RefreshList();
			lbxItems->SelectedItem = sym;
			OnOrderChanged();
		}

		void SymbolizerCollectionControl::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void SymbolizerCollectionControl::OnAdd()
		{
			AddClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void SymbolizerCollectionControl::OnListChanged()
		{
			ListChanged(this, gcnew EventArgs());
		}

		void SymbolizerCollectionControl::OnRemoveClick()
		{
			RemoveClicked(this, gcnew EventArgs());
			OnListChanged();
		}

		void SymbolizerCollectionControl::OnOrderChanged()
		{
			OrderChanged(this, gcnew EventArgs());
			OnListChanged();
		}
	}
}
