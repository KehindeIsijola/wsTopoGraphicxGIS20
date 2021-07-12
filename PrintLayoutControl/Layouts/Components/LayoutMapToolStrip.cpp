#include "LayoutMapToolStrip.h"
#include "LayoutControl.h"
#include "LayoutZoomToolStrip.h"
#include "../Elements/LayoutMap.h"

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

		LayoutMapToolStrip::LayoutMapToolStrip()
		{
			InitializeComponent();
		}

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutMapToolStrip::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutMapToolStrip::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			_layoutControl = value;
			if (_layoutControl == nullptr)
			{
				return;
			}
		}

		void LayoutMapToolStrip::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip::typeid);
			this->_btnZoomIn = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnZoomOut = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnZoomFullExtent = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnZoomViewExtent = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnPan = gcnew System::Windows::Forms::ToolStripButton();
			this->SuspendLayout();
			// 
			// _btnZoomIn
			// 
			this->_btnZoomIn->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomIn->Image = Images::ZoomInMap;
			this->_btnZoomIn->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomIn->Name = "_btnZoomIn";
			this->_btnZoomIn->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomIn->Text = TopoGraphicxGIS::MessageStrings::LayoutMapToolStripZoomIn;
			this->_btnZoomIn->Click += gcnew System::EventHandler(this, &LayoutMapToolStrip::_btnZoomIn_Click);
			// 
			// _btnZoomOut
			// 
			this->_btnZoomOut->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomOut->Image = Images::ZoomOutMap;
			this->_btnZoomOut->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomOut->Name = "_btnZoomOut";
			this->_btnZoomOut->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomOut->Text = TopoGraphicxGIS::MessageStrings::LayoutMapToolStripZoomOut;
			this->_btnZoomOut->Click += gcnew System::EventHandler(this, &LayoutMapToolStrip::_btnZoomOut_Click);
			// 
			// _btnZoomFullExtent
			// 
			this->_btnZoomFullExtent->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomFullExtent->Image = Images::ZoomFullMap;
			this->_btnZoomFullExtent->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomFullExtent->Name = "_btnZoomFullExtent";
			this->_btnZoomFullExtent->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomFullExtent->Text = TopoGraphicxGIS::MessageStrings::LayoutMapToolStripMaxExtent;
			this->_btnZoomFullExtent->Click += gcnew System::EventHandler(this, &LayoutMapToolStrip::_btnZoomFullExtent_Click);
			// 
			// _btnZoomFullExtent
			// 
			this->_btnZoomViewExtent->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnZoomViewExtent->Image = Images::ZoomFullView;
			this->_btnZoomViewExtent->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnZoomViewExtent->Name = "_btnZoomViewExtent";
			this->_btnZoomViewExtent->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnZoomViewExtent->Text = TopoGraphicxGIS::MessageStrings::LayoutMapToolStripViewExtent;
			this->_btnZoomViewExtent->Click += gcnew EventHandler(this, &LayoutMapToolStrip::_btnZoomViewExtent_Click);
			// 
			// _btnPan
			// 
			this->_btnPan->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnPan->Image = Images::PanMap;
			this->_btnPan->CheckOnClick = true;
			this->_btnPan->Checked = false;
			this->_btnPan->ImageTransparentColor = System::Drawing::Color::Magenta;
			this->_btnPan->Name = "_btnZoomFullExtent";
			this->_btnPan->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnPan->Text = TopoGraphicxGIS::MessageStrings::LayoutMapToolStripPan;
			this->_btnPan->Click += gcnew EventHandler(this, &LayoutMapToolStrip::_btnPan_Click);
			// 
			// LayoutToolStrip
			// 
			this->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(5) {this->_btnZoomIn, this->_btnZoomOut, this->_btnZoomFullExtent, this->_btnZoomViewExtent, this->_btnPan});
			this->EnabledChanged += gcnew EventHandler(this, &LayoutMapToolStrip::LayoutMapToolStrip_EnabledChanged);
			this->Enabled = false;
			this->ResumeLayout(false);

		}

		void LayoutMapToolStrip::_btnZoomFullExtent_Click(Object ^sender, EventArgs ^e)
		{
			LayoutControl::ZoomFullExtentMap(dynamic_cast<Elements::LayoutMap^>(_layoutControl->SelectedLayoutElements[0]));
		}

		void LayoutMapToolStrip::_btnZoomIn_Click(Object ^sender, EventArgs ^e)
		{
			LayoutControl::ZoomInMap(dynamic_cast<Elements::LayoutMap^>(_layoutControl->SelectedLayoutElements[0]));
		}

		void LayoutMapToolStrip::_btnZoomOut_Click(Object ^sender, EventArgs ^e)
		{
			LayoutControl::ZoomOutMap(dynamic_cast<Elements::LayoutMap^>(_layoutControl->SelectedLayoutElements[0]));
		}

		void LayoutMapToolStrip::_btnPan_Click(Object ^sender, EventArgs ^e)
		{
			if (_btnPan->Checked == true)
			{
				_layoutControl->MapPanMode = true;
			}
			else
			{
				_layoutControl->MapPanMode = false;
			}
		}

		void LayoutMapToolStrip::LayoutMapToolStrip_EnabledChanged(Object ^sender, EventArgs ^e)
		{
			_btnPan->Checked = false;
		}

		void LayoutMapToolStrip::_btnZoomViewExtent_Click(Object ^sender, EventArgs ^e)
		{
			LayoutControl::ZoomFullViewExtentMap(dynamic_cast<Elements::LayoutMap^>(_layoutControl->SelectedLayoutElements[0]));
		}
	}
}
