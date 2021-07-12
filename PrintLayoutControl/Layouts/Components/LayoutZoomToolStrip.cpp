#include "LayoutZoomToolStrip.h"
#include "LayoutControl.h"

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

		LayoutZoomToolStrip::LayoutZoomToolStrip()
		{
			InitializeComponent();
		}

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutZoomToolStrip::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutZoomToolStrip::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			_layoutControl = value;
			if (_layoutControl == nullptr)
			{
				return;
			}
			_layoutControl->ZoomChanged += gcnew System::EventHandler(this, &LayoutZoomToolStrip::_layoutControl_ZoomChanged);
			_layoutControl_ZoomChanged(nullptr, nullptr);
		}

		void LayoutZoomToolStrip::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip::typeid);
			this->_btnZoomIn = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnZoomOut = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnZoomFullExtent = gcnew System::Windows::Forms::ToolStripButton();
			this->_comboZoom = gcnew System::Windows::Forms::ToolStripComboBox();
			this->SuspendLayout();
			// 
			// _btnZoomIn
			// 
			this->_btnZoomIn->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomIn->Image = Images::layout_zoom_in::ToBitmap();
			this->_btnZoomIn->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomIn->Name = "_btnZoomIn";
			this->_btnZoomIn->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomIn->Text = TopoGraphicxGIS::MessageStrings::LayoutToolStripZoomIn;
			this->_btnZoomIn->Click += gcnew System::EventHandler(this, &LayoutZoomToolStrip::_btnZoomIn_Click);
			// 
			// _btnZoomOut
			// 
			this->_btnZoomOut->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomOut->Image = Images::layout_zoom_out::ToBitmap();
			this->_btnZoomOut->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomOut->Name = "_btnZoomOut";
			this->_btnZoomOut->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomOut->Text = TopoGraphicxGIS::MessageStrings::LayoutToolStripZoomOut;
			this->_btnZoomOut->Click += gcnew System::EventHandler(this, &LayoutZoomToolStrip::_btnZoomOut_Click);
			// 
			// _btnZoomFullExtent
			// 
			this->_btnZoomFullExtent->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomFullExtent->Image = Images::layout_zoom_full_extent::ToBitmap();
			this->_btnZoomFullExtent->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomFullExtent->Name = "_btnZoomFullExtent";
			this->_btnZoomFullExtent->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomFullExtent->Text = TopoGraphicxGIS::MessageStrings::LayoutToolStripZoomFull;
			this->_btnZoomFullExtent->Click += gcnew System::EventHandler(this, &LayoutZoomToolStrip::_btnZoomFullExtent_Click);
			// 
			// _comboZoom
			// 
			this->_comboZoom->Items->AddRange(gcnew array<System::Object^>(6) {"50%", "75%", "100%", "150%", "200%", "300%"});
			this->_comboZoom->Name = "_comboZoom";
			this->_comboZoom->Size = gcnew System::Drawing::Size(75, 21);
			this->_comboZoom->SelectedIndexChanged += gcnew System::EventHandler(this, &LayoutZoomToolStrip::_comboZoom_SelectedIndexChanged);
			this->_comboZoom->KeyPress += gcnew System::Windows::Forms::KeyPressEventHandler(this, &LayoutZoomToolStrip::_comboZoom_KeyPress);
			// 
			// LayoutToolStrip
			// 
			this->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(4) {this->_btnZoomIn, this->_btnZoomOut, this->_btnZoomFullExtent, this->_comboZoom});
			this->ResumeLayout(false);

		}

		void LayoutZoomToolStrip::_comboZoom_SelectedIndexChanged(Object ^sender, EventArgs ^e)
		{
			String ^input = _comboZoom->Text->Replace("%", "");
			_layoutControl->Zoom = Convert::ToInt32(input) / 100.0F;
		}

		void LayoutZoomToolStrip::_comboZoom_KeyPress(Object ^sender, KeyPressEventArgs ^e)
		{
			if (e->KeyChar == safe_cast<Char>(Keys->Enter))
			{
				try
				{
					String ^input = _comboZoom->Text->Replace("%","");
					float newZoom = Convert::ToInt32(input) / 100.0F;
					_layoutControl->Zoom = newZoom;
				}
				catch (...)
				{
					_comboZoom->Text = (_layoutControl->Zoom * 100).ToString() + "%";
				}
			}
		}

		void LayoutZoomToolStrip::_layoutControl_ZoomChanged(Object ^sender, EventArgs ^e)
		{
			_comboZoom->Text = String::Format("{0:0}", _layoutControl->Zoom * 100) + "%";
		}

		void LayoutZoomToolStrip::_btnZoomFullExtent_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ZoomFitToScreen();
		}

		void LayoutZoomToolStrip::_btnZoomIn_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ZoomIn();
		}

		void LayoutZoomToolStrip::_btnZoomOut_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->ZoomOut();
		}
	}
}
