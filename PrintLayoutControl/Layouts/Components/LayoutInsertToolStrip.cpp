#include "LayoutInsertToolStrip.h"
#include "LayoutControl.h"
#include "LayoutZoomToolStrip.h"
#include "../Elements/LayoutLegend.h"
#include "../Elements/LayoutElement.h"
#include "../Elements/LayoutMap.h"
#include "../Elements/LayoutScaleBar.h"
#include "../Elements/LayoutText.h"
#include "../Elements/LayoutRectangle.h"
#include "../Elements/LayoutNorthArrow.h"
#include "../Elements/LayoutBitmap.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Linq;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Layout
	{

		LayoutInsertToolStrip::LayoutInsertToolStrip()
		{
			InitializeComponent();
		}

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutInsertToolStrip::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutInsertToolStrip::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			_layoutControl = value;
			if (_layoutControl == nullptr)
			{
				return;
			}
		}

		void LayoutInsertToolStrip::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip::typeid);
			this->_btnMap = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnText = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnRectangle = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnNorthArrow = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnBitmap = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnScaleBar = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnLegend = gcnew System::Windows::Forms::ToolStripButton();
			this->SuspendLayout();
			// 
			// _btnMap
			// 
			this->_btnMap->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnMap->Image = Images::map;
			this->_btnMap->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnMap->Text = MessageStrings::LayoutInsertToolStripMap;
			this->_btnMap->Click += gcnew System::EventHandler(this, &LayoutInsertToolStrip::_btnMap_Click);
			// 
			// _btnText
			// 
			this->_btnText->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnText->Image = Images::text;
			this->_btnText->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnText->Text = MessageStrings::LayoutInsertToolStripText;
			this->_btnText->Click += gcnew System::EventHandler(this, &LayoutInsertToolStrip::_btnText_Click);
			// 
			// _btnRectangle
			// 
			this->_btnRectangle->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnRectangle->Image = Images::Rectangle;
			this->_btnRectangle->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnRectangle->Text = MessageStrings::LayoutInsertToolStripRectangle;
			this->_btnRectangle->Click += gcnew System::EventHandler(this, &LayoutInsertToolStrip::_btnRectangle_Click);
			// 
			// _comboNorthArrow
			// 
			this->_btnNorthArrow->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnNorthArrow->Image = Images::NorthArrow;
			this->_btnNorthArrow->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnNorthArrow->Text = MessageStrings::LayoutInsertToolStripNorthArrow;
			this->_btnNorthArrow->Click += gcnew EventHandler(this, &LayoutInsertToolStrip::_btnNorthArrow_Click);

			//_Insert Scale bar
			this->_btnScaleBar->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnScaleBar->Image = Images::ScaleBar;
			this->_btnScaleBar->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnScaleBar->Text = MessageStrings::LayoutInsertMenuStripScaleBar;
			this->_btnScaleBar->Click += gcnew EventHandler(this, &LayoutInsertToolStrip::_btnScaleBar_Click);

			//_Insert Legend
			this->_btnLegend->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnLegend->Image = Images::Legend;
			this->_btnLegend->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnLegend->Text = MessageStrings::LayoutInsertMenuStripLegend;
			this->_btnLegend->Click += gcnew EventHandler(this, &LayoutInsertToolStrip::_btnLegend_Click);

			//_Insert Bitmap
			this->_btnBitmap->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnBitmap->Image = Images::Apple;
			this->_btnBitmap->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnBitmap->Text = MessageStrings::LayoutInsertToolStripBitmap;
			this->_btnBitmap->Click += gcnew EventHandler(this, &LayoutInsertToolStrip::_btnBitmap_Click);

			// 
			// LayoutToolStrip
			// 
			this->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(7) {this->_btnMap, this->_btnNorthArrow, this->_btnLegend, this->_btnScaleBar, this->_btnText, this->_btnRectangle, this->_btnBitmap});
			this->ResumeLayout(false);

		}

		void LayoutInsertToolStrip::_btnLegend_Click(Object ^sender, EventArgs ^e)
		{
			Elements::LayoutLegend ^lsb = dynamic_cast<Elements::LayoutLegend^>(_layoutControl->CreateLegendElement());
			List<Elements::LayoutElement^> ^mapElements = _layoutControl->LayoutElements->FindAll(gcnew System::Predicate<LayoutElement^>(this, &LayoutInsertToolStrip::AnonymousMethod1));
			if (mapElements->Count > 0)
			{
				lsb->Map = dynamic_cast<Elements::LayoutMap^>(mapElements[0]);
			}
			lsb->LayoutControl = _layoutControl;
			_layoutControl->AddElementWithMouse(lsb);
		}

		Object ^LayoutInsertToolStrip::AnonymousMethod1(Elements::LayoutElement ^o)
		{
			return (dynamic_cast<Elements::LayoutMap^>(o) != nullptr);
		}

		void LayoutInsertToolStrip::_btnScaleBar_Click(Object ^sender, EventArgs ^e)
		{
			Elements::LayoutScaleBar ^lsb = dynamic_cast<Elements::LayoutScaleBar^>(_layoutControl->CreateScaleBarElement());
			List<Elements::LayoutElement^> ^mapElements = _layoutControl->LayoutElements->FindAll(gcnew System::Predicate<LayoutElement^>(this, &LayoutInsertToolStrip::AnonymousMethod2));
			if (mapElements->Count > 0)
			{
				lsb->Map = dynamic_cast<Elements::LayoutMap^>(mapElements[0]);
			}
			lsb->LayoutControl = _layoutControl;
			_layoutControl->AddElementWithMouse(lsb);
		}

		Object ^LayoutInsertToolStrip::AnonymousMethod2(Elements::LayoutElement ^o)
		{
			return (dynamic_cast<Elements::LayoutMap^>(o) != nullptr);
		}

		void LayoutInsertToolStrip::_btnMap_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->AddElementWithMouse(_layoutControl->CreateMapElement());
		}

		void LayoutInsertToolStrip::_btnText_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->AddElementWithMouse(gcnew Layout->Elements.LayoutText());
		}

		void LayoutInsertToolStrip::_btnRectangle_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->AddElementWithMouse(gcnew Layout->Elements.LayoutRectangle());
		}

		void LayoutInsertToolStrip::_btnNorthArrow_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->AddElementWithMouse(gcnew Layout->Elements.LayoutNorthArrow());
		}

		void LayoutInsertToolStrip::_btnBitmap_Click(Object ^sender, EventArgs ^e)
		{
			OpenFileDialog ^ofd = gcnew OpenFileDialog();
			ofd->Filter = "Images (*.png, *.jpg, *.bmp, *.gif, *.tif)|*.png;*.jpg;*.bmp;*.gif;*.tif";
			ofd->FilterIndex = 1;
			ofd->CheckFileExists = true;
			if (ofd->ShowDialog() == DialogResult::OK)
			{
				Layout::Elements::LayoutBitmap ^newBitmap = gcnew Layout->Elements.LayoutBitmap();
				newBitmap->Size = gcnew System::Drawing::SizeF(100, 100);
				newBitmap->Filename = ofd->FileName;
				_layoutControl->AddElementWithMouse(newBitmap);
			}
		}
	}
}
