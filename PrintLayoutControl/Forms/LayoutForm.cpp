#include "LayoutForm.h"

using namespace System;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Forms
	{

		LayoutForm::LayoutForm()
		{
			InitializeComponent();
		}

		Map::Map ^LayoutForm::MapControl::get()
		{
			return _layoutControl1->MapControl;
		}

		void LayoutForm::MapControl::set(Map::Map ^value)
		{
			_layoutControl1->MapControl = value;
		}

		void LayoutForm::DisposeObject(bool disposing)
		{
			if (disposing && (components != nullptr))
			{
				delete components;
			}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//			base.Dispose(disposing);
		}

		void LayoutForm::InitializeComponent()
		{
			System::ComponentModel::ComponentResourceManager ^resources = gcnew System::ComponentModel::ComponentResourceManager(LayoutForm::typeid);
			this->_toolStripContainer1 = gcnew System::Windows::Forms::ToolStripContainer();
			this->_splitContainer1 = gcnew System::Windows::Forms::SplitContainer();
			this->_layoutControl1 = gcnew TopoGraphicxGIS::Layout->LayoutControl();
			this->_layoutDocToolStrip1 = gcnew TopoGraphicxGIS::Layout->LayoutDocToolStrip();
			this->_layoutInsertToolStrip1 = gcnew TopoGraphicxGIS::Layout->LayoutInsertToolStrip();
			this->_layoutListBox1 = gcnew TopoGraphicxGIS::Layout->LayoutListBox();
			this->_layoutMapToolStrip1 = gcnew TopoGraphicxGIS::Layout->LayoutMapToolStrip();
			this->_layoutMenuStrip1 = gcnew TopoGraphicxGIS::Layout->LayoutMenuStrip();
			this->_layoutPropertyGrid1 = gcnew TopoGraphicxGIS::Layout->LayoutPropertyGrid();
			this->_layoutZoomToolStrip1 = gcnew TopoGraphicxGIS::Layout->LayoutZoomToolStrip();
			this->_splitContainer2 = gcnew System::Windows::Forms::SplitContainer();
			this->_toolStripContainer1->ContentPanel->SuspendLayout();
			this->_toolStripContainer1->TopToolStripPanel->SuspendLayout();
			this->_toolStripContainer1->SuspendLayout();
			this->_splitContainer1->Panel1->SuspendLayout();
			this->_splitContainer1->Panel2->SuspendLayout();
			this->_splitContainer1->SuspendLayout();
			this->_splitContainer2->Panel1->SuspendLayout();
			this->_splitContainer2->Panel2->SuspendLayout();
			this->_splitContainer2->SuspendLayout();
			this->SuspendLayout();
			// 
			// _toolStripContainer1
			// 
			// 
			// _toolStripContainer1.ContentPanel
			// 
			this->_toolStripContainer1->ContentPanel->Controls->Add(this->_splitContainer1);
			this->_toolStripContainer1->ContentPanel->Size = System::Drawing::Size(744, 498);
			this->_toolStripContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_toolStripContainer1->Location = System::Drawing::Point(0, 24);
			this->_toolStripContainer1->Name = "_toolStripContainer1";
			this->_toolStripContainer1->Size = System::Drawing::Size(744, 523);
			this->_toolStripContainer1->TabIndex = 0;
			this->_toolStripContainer1->Text = "toolStripContainer1";
			// 
			// _toolStripContainer1.TopToolStripPanel
			// 
			this->_toolStripContainer1->TopToolStripPanel->Controls->Add(this->_layoutDocToolStrip1);
			this->_toolStripContainer1->TopToolStripPanel->Controls->Add(this->_layoutInsertToolStrip1);
			this->_toolStripContainer1->TopToolStripPanel->Controls->Add(this->_layoutZoomToolStrip1);
			this->_toolStripContainer1->TopToolStripPanel->Controls->Add(this->_layoutMapToolStrip1);
			// 
			// _splitContainer1
			// 
			this->_splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_splitContainer1->Location = System::Drawing::Point(0, 0);
			this->_splitContainer1->Name = "_splitContainer1";
			// 
			// _splitContainer1.Panel1
			// 
			this->_splitContainer1->Panel1->Controls->Add(this->_layoutControl1);
			this->_splitContainer1->Panel1MinSize = 100;
			// 
			// _splitContainer1.Panel2
			// 
			this->_splitContainer1->Panel2->Controls->Add(this->_splitContainer2);
			this->_splitContainer1->Panel2MinSize = 100;
			this->_splitContainer1->Size = System::Drawing::Size(744, 498);
			this->_splitContainer1->SplitterDistance = 540;
			this->_splitContainer1->TabIndex = 0;
			// 
			// _layoutControl1
			// 
			this->_layoutControl1->Cursor = System::Windows::Forms::Cursors::Default;
			this->_layoutControl1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_layoutControl1->DrawingQuality = System::Drawing::Drawing2D::SmoothingMode::HighQuality;
			this->_layoutControl1->Filename = "";
			this->_layoutControl1->LayoutDocToolStrip = this->_layoutDocToolStrip1;
			this->_layoutControl1->LayoutInsertToolStrip = this->_layoutInsertToolStrip1;
			this->_layoutControl1->LayoutListBox = this->_layoutListBox1;
			this->_layoutControl1->LayoutMapToolStrip = this->_layoutMapToolStrip1;
			this->_layoutControl1->LayoutMenuStrip = this->_layoutMenuStrip1;
			this->_layoutControl1->LayoutPropertyGrip = this->_layoutPropertyGrid1;
			this->_layoutControl1->LayoutZoomToolStrip = this->_layoutZoomToolStrip1;
			this->_layoutControl1->Location = System::Drawing::Point(0, 0);
			this->_layoutControl1->MapControl = nullptr;
			this->_layoutControl1->MapPanMode = false;
			this->_layoutControl1->Name = "_layoutControl1";
			this->_layoutControl1->ShowMargin = false;
			this->_layoutControl1->Size = System::Drawing::Size(540, 498);
			this->_layoutControl1->TabIndex = 0;
			this->_layoutControl1->Zoom = 0.3541667F;
			this->_layoutControl1->FilenameChanged += gcnew System::EventHandler(this, &LayoutForm::layoutControl1_FilenameChanged);
			// 
			// _layoutDocToolStrip1
			// 
			this->_layoutDocToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutDocToolStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutDocToolStrip1->Location = System::Drawing::Point(3, 0);
			this->_layoutDocToolStrip1->Name = "_layoutDocToolStrip1";
			this->_layoutDocToolStrip1->Size = System::Drawing::Size(131, 25);
			this->_layoutDocToolStrip1->TabIndex = 1;
			this->_layoutDocToolStrip1->Text = "layoutDocToolStrip1";
			// 
			// _layoutInsertToolStrip1
			// 
			this->_layoutInsertToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutInsertToolStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutInsertToolStrip1->Location = System::Drawing::Point(134, 0);
			this->_layoutInsertToolStrip1->Name = "_layoutInsertToolStrip1";
			this->_layoutInsertToolStrip1->Size = System::Drawing::Size(171, 25);
			this->_layoutInsertToolStrip1->TabIndex = 2;
			// 
			// _layoutListBox1
			// 
			this->_layoutListBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->_layoutListBox1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_layoutListBox1->LayoutControl = this->_layoutControl1;
			this->_layoutListBox1->Location = System::Drawing::Point(0, 0);
			this->_layoutListBox1->Name = "_layoutListBox1";
			this->_layoutListBox1->Size = System::Drawing::Size(200, 221);
			this->_layoutListBox1->TabIndex = 0;
			// 
			// _layoutMapToolStrip1
			// 
			this->_layoutMapToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutMapToolStrip1->Enabled = false;
			this->_layoutMapToolStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutMapToolStrip1->Location = System::Drawing::Point(469, 0);
			this->_layoutMapToolStrip1->Name = "_layoutMapToolStrip1";
			this->_layoutMapToolStrip1->Size = System::Drawing::Size(125, 25);
			this->_layoutMapToolStrip1->TabIndex = 4;
			// 
			// _layoutMenuStrip1
			// 
			this->_layoutMenuStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutMenuStrip1->Location = System::Drawing::Point(0, 0);
			this->_layoutMenuStrip1->Name = "_layoutMenuStrip1";
			this->_layoutMenuStrip1->Size = System::Drawing::Size(744, 24);
			this->_layoutMenuStrip1->TabIndex = 1;
			this->_layoutMenuStrip1->Text = "layoutMenuStrip1";
			this->_layoutMenuStrip1->CloseClicked += gcnew System::EventHandler(this, &LayoutForm::layoutMenuStrip1_CloseClicked);
			// 
			// _layoutPropertyGrid1
			// 
			this->_layoutPropertyGrid1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->_layoutPropertyGrid1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_layoutPropertyGrid1->LayoutControl = this->_layoutControl1;
			this->_layoutPropertyGrid1->Location = System::Drawing::Point(0, 0);
			this->_layoutPropertyGrid1->Name = "_layoutPropertyGrid1";
			this->_layoutPropertyGrid1->Size = System::Drawing::Size(200, 273);
			this->_layoutPropertyGrid1->TabIndex = 0;
			// 
			// _layoutZoomToolStrip1
			// 
			this->_layoutZoomToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutZoomToolStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutZoomToolStrip1->Location = System::Drawing::Point(309, 0);
			this->_layoutZoomToolStrip1->Name = "_layoutZoomToolStrip1";
			this->_layoutZoomToolStrip1->Size = System::Drawing::Size(156, 25);
			this->_layoutZoomToolStrip1->TabIndex = 3;
			// 
			// _splitContainer2
			// 
			this->_splitContainer2->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_splitContainer2->Location = System::Drawing::Point(0, 0);
			this->_splitContainer2->Name = "_splitContainer2";
			this->_splitContainer2->Orientation = System::Windows::Forms::Orientation::Horizontal;
			// 
			// _splitContainer2.Panel1
			// 
			this->_splitContainer2->Panel1->Controls->Add(this->_layoutListBox1);
			this->_splitContainer2->Panel1MinSize = 100;
			// 
			// _splitContainer2.Panel2
			// 
			this->_splitContainer2->Panel2->Controls->Add(this->_layoutPropertyGrid1);
			this->_splitContainer2->Panel2MinSize = 100;
			this->_splitContainer2->Size = System::Drawing::Size(200, 498);
			this->_splitContainer2->SplitterDistance = 221;
			this->_splitContainer2->TabIndex = 0;
			// 
			// LayoutForm
			// 
			this->ClientSize = System::Drawing::Size(744, 547);
			this->Controls->Add(this->_toolStripContainer1);
			this->Controls->Add(this->_layoutMenuStrip1);
			this->Icon = (safe_cast<System::Drawing::Icon^>(resources->GetObject("$this.Icon")));
			this->MinimumSize = System::Drawing::Size(450, 350);
			this->Name = "LayoutForm";
			this->StartPosition = System::Windows::Forms::FormStartPosition::CenterParent;
			this->Text = "TopoGraphicxGIS Print Layout";
			this->FormClosing += gcnew System::Windows::Forms::FormClosingEventHandler(this, &LayoutForm::LayoutForm_FormClosing);
			this->_toolStripContainer1->ContentPanel->ResumeLayout(false);
			this->_toolStripContainer1->TopToolStripPanel->ResumeLayout(false);
			this->_toolStripContainer1->TopToolStripPanel->PerformLayout();
			this->_toolStripContainer1->ResumeLayout(false);
			this->_toolStripContainer1->PerformLayout();
			this->_splitContainer1->Panel1->ResumeLayout(false);
			this->_splitContainer1->Panel2->ResumeLayout(false);
			this->_splitContainer1->ResumeLayout(false);
			this->_splitContainer2->Panel1->ResumeLayout(false);
			this->_splitContainer2->Panel2->ResumeLayout(false);
			this->_splitContainer2->ResumeLayout(false);
			this->ResumeLayout(false);
			this->PerformLayout();

		}

		void LayoutForm::layoutMenuStrip1_CloseClicked(Object ^sender, EventArgs ^e)
		{
			this->Close();
		}

		void LayoutForm::LayoutForm_FormClosing(Object ^sender, FormClosingEventArgs ^e)
		{
			_layoutControl1->ClearLayout();
		}

		void LayoutForm::layoutControl1_FilenameChanged(Object ^sender, EventArgs ^e)
		{
			if (this->_layoutControl1->Filename->Length > 0)
			{
				this->Text = "TopoGraphicxGIS Print Layout - " + System::IO::Path::GetFileName(this->_layoutControl1->Filename);
			}
			else
			{
				this->Text = "TopoGraphicxGIS Print Layout";
			}
		}
	}
}
