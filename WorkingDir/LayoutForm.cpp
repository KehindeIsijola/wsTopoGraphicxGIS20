//====================================================================================================
//The Free Edition of C# to C++ Converter limits conversion output to 100 lines per file.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================

#include "LayoutForm.h"

namespace MapWindow
{
	namespace Forms
	{

		LayoutForm::LayoutForm()
		{
			InitializeComponent();
		}

		Map::Map *LayoutForm::getMapControl() const
		{
			return _layoutControl1->MapControl;
		}

		void LayoutForm::setMapControl(Map::Map *value)
		{
			_layoutControl1->MapControl = value;
		}

		void LayoutForm::Dispose(bool disposing)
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
			System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(LayoutForm::typeid);
			this->_toolStripContainer1 = new System::Windows::Forms::ToolStripContainer();
			this->_splitContainer1 = new System::Windows::Forms::SplitContainer();
			this->_layoutControl1 = new MapWindow::Layout->LayoutControl();
			this->_layoutDocToolStrip1 = new MapWindow::Layout->LayoutDocToolStrip();
			this->_layoutInsertToolStrip1 = new MapWindow::Layout->LayoutInsertToolStrip();
			this->_layoutListBox1 = new MapWindow::Layout->LayoutListBox();
			this->_layoutMapToolStrip1 = new MapWindow::Layout->LayoutMapToolStrip();
			this->_layoutMenuStrip1 = new MapWindow::Layout->LayoutMenuStrip();
			this->_layoutPropertyGrid1 = new MapWindow::Layout->LayoutPropertyGrid();
			this->_layoutZoomToolStrip1 = new MapWindow::Layout->LayoutZoomToolStrip();
			this->_splitContainer2 = new System::Windows::Forms::SplitContainer();
			this->_toolStripContainer1->ContentPanel.SuspendLayout();
			this->_toolStripContainer1->TopToolStripPanel.SuspendLayout();
			this->_toolStripContainer1->SuspendLayout();
			this->_splitContainer1->Panel1.SuspendLayout();
			this->_splitContainer1->Panel2.SuspendLayout();
			this->_splitContainer1->SuspendLayout();
			this->_splitContainer2->Panel1.SuspendLayout();
			this->_splitContainer2->Panel2.SuspendLayout();
			this->_splitContainer2->SuspendLayout();
			this->SuspendLayout();
			// 
			// _toolStripContainer1
			// 
			// 
			// _toolStripContainer1.ContentPanel
			// 
			this->_toolStripContainer1->ContentPanel.Controls->Add(this->_splitContainer1);
			this->_toolStripContainer1->ContentPanel->Size = new System::Drawing::Size(744, 498);
			this->_toolStripContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_toolStripContainer1->Location = new System::Drawing::Point(0, 24);
			this->_toolStripContainer1->Name = L"_toolStripContainer1";
			this->_toolStripContainer1->Size = new System::Drawing::Size(744, 523);
			this->_toolStripContainer1->TabIndex = 0;
			this->_toolStripContainer1->Text = L"toolStripContainer1";
			// 
			// _toolStripContainer1.TopToolStripPanel
			// 
			this->_toolStripContainer1->TopToolStripPanel.Controls->Add(this->_layoutDocToolStrip1);
			this->_toolStripContainer1->TopToolStripPanel.Controls->Add(this->_layoutInsertToolStrip1);
			this->_toolStripContainer1->TopToolStripPanel.Controls->Add(this->_layoutZoomToolStrip1);
			this->_toolStripContainer1->TopToolStripPanel.Controls->Add(this->_layoutMapToolStrip1);
			// 
			// _splitContainer1
			// 
			this->_splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_splitContainer1->Location = new System::Drawing::Point(0, 0);
			this->_splitContainer1->Name = L"_splitContainer1";
			// 
			// _splitContainer1.Panel1
			// 
			this->_splitContainer1->Panel1.Controls->Add(this->_layoutControl1);
			this->_splitContainer1->Panel1MinSize = 100;
			// 
			// _splitContainer1.Panel2
			// 
			this->_splitContainer1->Panel2.Controls->Add(this->_splitContainer2);
			this->_splitContainer1->Panel2MinSize = 100;
			this->_splitContainer1->Size = new System::Drawing::Size(744, 498);
			this->_splitContainer1->SplitterDistance = 540;
			this->_splitContainer1->TabIndex = 0;
			// 
			// _layoutControl1
			// 
			this->_layoutControl1->Cursor = System::Windows::Forms::Cursors::Default;
			this->_layoutControl1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_layoutControl1->DrawingQuality = System::Drawing::Drawing2D::SmoothingMode::HighQuality;
			this->_layoutControl1->Filename = L"";
			this->_layoutControl1->LayoutDocToolStrip = this->_layoutDocToolStrip1;
			this->_layoutControl1->LayoutInsertToolStrip = this->_layoutInsertToolStrip1;
			this->_layoutControl1->LayoutListBox = this->_layoutListBox1;
			this->_layoutControl1->LayoutMapToolStrip = this->_layoutMapToolStrip1;
			this->_layoutControl1->LayoutMenuStrip = this->_layoutMenuStrip1;
			this->_layoutControl1->LayoutPropertyGrip = this->_layoutPropertyGrid1;
			this->_layoutControl1->LayoutZoomToolStrip = this->_layoutZoomToolStrip1;
			this->_layoutControl1->Location = new System::Drawing::Point(0, 0);
			this->_layoutControl1->MapControl = nullptr;
			this->_layoutControl1->MapPanMode = false;
			this->_layoutControl1->Name = L"_layoutControl1";
			this->_layoutControl1->ShowMargin = false;
			this->_layoutControl1->Size = new System::Drawing::Size(540, 498);
			this->_layoutControl1->TabIndex = 0;
			this->_layoutControl1->Zoom = 0.3541667F;
			this->_layoutControl1->FilenameChanged += new System::EventHandler(this->layoutControl1_FilenameChanged);
			// 
			// _layoutDocToolStrip1
			// 
			this->_layoutDocToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutDocToolStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutDocToolStrip1->Location = new System::Drawing::Point(3, 0);
			this->_layoutDocToolStrip1->Name = L"_layoutDocToolStrip1";
			this->_layoutDocToolStrip1->Size = new System::Drawing::Size(131, 25);
			this->_layoutDocToolStrip1->TabIndex = 1;
			this->_layoutDocToolStrip1->Text = L"layoutDocToolStrip1";
			// 
			// _layoutInsertToolStrip1
			// 
			this->_layoutInsertToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutInsertToolStrip1->LayoutControl = this->_layoutControl1;
			this->_layoutInsertToolStrip1->Location = new System::Drawing::Point(134, 0);
			this->_layoutInsertToolStrip1->Name = L"_layoutInsertToolStrip1";
			this->_layoutInsertToolStrip1->Size = new System::Drawing::Size(171, 25);
			this->_layoutInsertToolStrip1->TabIndex = 2;
			// 
			// _layoutListBox1
			// 
			this->_layoutListBox1->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
			this->_layoutListBox1->Dock = System::Windows::Forms::DockStyle::Fill;
			this->_layoutListBox1->LayoutControl = this->_layoutControl1;
			this->_layoutListBox1->Location = new System::Drawing::Point(0, 0);
			this->_layoutListBox1->Name = L"_layoutListBox1";
			this->_layoutListBox1->Size = new System::Drawing::Size(200, 221);
			this->_layoutListBox1->TabIndex = 0;
			// 
			// _layoutMapToolStrip1
			// 
			this->_layoutMapToolStrip1->Dock = System::Windows::Forms::DockStyle::None;
			this->_layoutMapToolStrip1->Enabled = false;

//====================================================================================================
//End of the allowed output for the Free Edition of C# to C++ Converter.

//To purchase the Premium Edition, visit our website:
//https://www.tangiblesoftwaresolutions.com/order/order-csharp-to-cplus.html
//====================================================================================================
