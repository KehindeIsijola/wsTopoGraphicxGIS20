#include "LayoutDocToolStrip.h"
#include "LayoutControl.h"
#include "LayoutZoomToolStrip.h"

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

		LayoutDocToolStrip::LayoutDocToolStrip()
		{
			InitializeComponent();
		}

		TopoGraphicxGIS::Layout::LayoutControl ^LayoutDocToolStrip::LayoutControl::get()
		{
			return _layoutControl;
		}

		void LayoutDocToolStrip::LayoutControl::set(TopoGraphicxGIS::Layout::LayoutControl ^value)
		{
			_layoutControl = value;
			if (_layoutControl == nullptr)
			{
				return;
			}
		}

		void LayoutDocToolStrip::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutZoomToolStrip::typeid);
			this->_btnNew = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnOpen = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnSave = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnSaveAs = gcnew System::Windows::Forms::ToolStripButton();
			this->_btnPrint = gcnew System::Windows::Forms::ToolStripButton();
			this->SuspendLayout();
			// 
			// _btnZoomIn
			// 
			this->_btnNew->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnNew->Image = Images::file_new;
			this->_btnNew->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnNew->Text = MessageStrings::LayoutMenuStripNew;
			this->_btnNew->Click += gcnew System::EventHandler(this, &LayoutDocToolStrip::_btnNew_Click);
			// 
			// _btnZoomOut
			// 
			this->_btnOpen->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnOpen->Image = Images::FolderOpen;
			this->_btnOpen->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnOpen->Text = MessageStrings::LayoutMenuStripOpen;
			this->_btnOpen->Click += gcnew System::EventHandler(this, &LayoutDocToolStrip::_btnOpen_Click);
			// 
			// _btnZoomFullExtent
			// 
			this->_btnSave->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnSave->Image = Images::save::ToBitmap();
			this->_btnSave->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnSave->Text = MessageStrings::LayoutMenuStripSave;
			this->_btnSave->Click += gcnew System::EventHandler(this, &LayoutDocToolStrip::_btnSave_Click);
			// 
			// _comboZoom
			// 
			this->_btnSaveAs->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnSaveAs->Image = Images::file_saveas;
			this->_btnSaveAs->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnSaveAs->Text = MessageStrings::LayoutMenuStripSaveAs;
			this->_btnSaveAs->Click += gcnew EventHandler(this, &LayoutDocToolStrip::_btnSaveAs_Click);

			this->_btnPrint->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Image;
			this->_btnPrint->Image = Images::printer;
			this->_btnPrint->Size = gcnew System::Drawing::Size(23, 22);
			this->_btnPrint->Text = MessageStrings::LayoutMenuStripPrint;
			this->_btnPrint->Click += gcnew EventHandler(this, &LayoutDocToolStrip::_btnPrint_Click);

			// 
			// LayoutToolStrip
			// 
			this->Items->AddRange(gcnew array<System::Windows::Forms::ToolStripItem^>(6) {this->_btnNew, this->_btnOpen, this->_btnSave, this->_btnSaveAs, gcnew ToolStripSeparator(), this->_btnPrint});
			this->ResumeLayout(false);

		}

		void LayoutDocToolStrip::_btnPrint_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->Print();
		}

		void LayoutDocToolStrip::_btnSaveAs_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->SaveLayout(true);
		}

		void LayoutDocToolStrip::_btnSave_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->SaveLayout(false);
		}

		void LayoutDocToolStrip::_btnNew_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->NewLayout(true);
		}

		void LayoutDocToolStrip::_btnOpen_Click(Object ^sender, EventArgs ^e)
		{
			_layoutControl->LoadLayout(true);
		}
	}
}
