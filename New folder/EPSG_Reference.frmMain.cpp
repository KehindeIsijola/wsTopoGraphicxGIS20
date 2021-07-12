#include "EPSG_Reference.frmMain.h"
#include "frmMain.h"
#include "Properties/Resources.Designer.h"

namespace EPSG_Reference
{

const std::wstring frmMain::BTN_ZOOM_IN = L"btnZoomIn";
const std::wstring frmMain::BTN_ZOOM_OUT = L"btnZoomOut";
const std::wstring frmMain::BTN_ZOOM_PAN = L"btnPan";
const std::wstring frmMain::BTN_SELECT = L"btnSelect";
const std::wstring frmMain::BTN_CLEAR = L"btnClearExtents";

	frmMain::frmMain()
	{
		InitializeComponent();

		#if defined(UTILITIES)
			btnFillCountryByArea->Visible = true;
		#endif

		if (this->Initialize())
		{
			this->axMap1->ShowRedrawTime = false;
			this->axMap1->ShowVersionNumber = false;
			this->axMap1->MapResizeBehavior = MapWinGIS::tkResizeBehavior::rbClassic;
			this->axMap1->MouseMoveEvent += new AxMapWinGIS::_DMapEvents_MouseMoveEventHandler(axMap1_MouseMoveEvent);
			this->axMap1->SelectBoxFinal += new AxMapWinGIS::_DMapEvents_SelectBoxFinalEventHandler(axMap1_SelectBoxFinal);
			this->WindowState = FormWindowState::Normal;
			this->axMap1->ZoomToMaxExtents();

		}
	}

	bool frmMain::Initialize()
	{
		std::wstring path = FileSystem::getDirectoryName(Application::ExecutablePath) + LR"(\Projections\)";
		if (!FileSystem::directoryExists(path))
		{
			MessageBox::Show(L"EPSG Reference folder isn't found: " + path + L"\r\n" + L"Application is closing...");
			return false;
		}

		std::vector<std::wstring> files = Directory->GetFiles(path, L"*.db3");
		if (files.size() != 1)
		{
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
			MessageBox::Show(L"A single EPSG database is expected. " + files.size().ToString() + L" databases are found." + L"\r\n" + L"Path : " + path + L"\r\n" + L"Application is closing...");
			return false;
		}
		else
		{
			this->projectionTreeView1->Initialize(files[0], nullptr);
			int gcsCount, pcsCount;
			this->projectionTreeView1->RefreshList(gcsCount,pcsCount);
			this->UpdateStatusBar(gcsCount, pcsCount);
		}

		axMap1->LoadStateFromExeName(Application::ExecutablePath);
		return true;
	}

	void frmMain::toolStrip1_ItemClicked(std::any sender, ToolStripItemClickedEventArgs *e)
	{
		if (e->ClickedItem == nullptr)
		{
			return;
		}

		(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_ZOOM_IN]))->Checked = false;
		(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_ZOOM_OUT]))->Checked = false;
		(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_ZOOM_PAN]))->Checked = false;
		(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_SELECT]))->Checked = false;

//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//		switch (e.ClickedItem.Name.ToLower())
//ORIGINAL LINE: case "btnzoomin":
		if (e->ClickedItem->Name->ToLower() == L"btnzoomin")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmZoomIn;
				(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_ZOOM_IN]))->Checked = true;
		}
//ORIGINAL LINE: case "btnzoomout":
		else if (e->ClickedItem->Name->ToLower() == L"btnzoomout")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmZoomOut;
				(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_ZOOM_OUT]))->Checked = true;
		}
//ORIGINAL LINE: case "btnpan":
		else if (e->ClickedItem->Name->ToLower() == L"btnpan")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmPan;
				(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_ZOOM_PAN]))->Checked = true;
		}
//ORIGINAL LINE: case "btnselect":
		else if (e->ClickedItem->Name->ToLower() == L"btnselect")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmSelection;
				(static_cast<ToolStripButton*>(toolStrip1->Items[BTN_SELECT]))->Checked = true;
		}
//ORIGINAL LINE: case "btnclearextents":
		else if (e->ClickedItem->Name->ToLower() == L"btnclearextents")
		{
				axMap1->ClearBounds();
				axMap1->ClearCoordinateSystem();
				int gcsCount, pcsCount;
				projectionTreeView1->RefreshList(gcsCount, pcsCount);
				UpdateStatusBar(gcsCount, pcsCount);
		}
		else
		{
		}
	}

	void frmMain::UpdateStatusBar(int gcsCount, int pcsCount)
	{
		lblGCS->Text = L"Coordinate Systems: " + std::to_wstring(gcsCount);
		lblPCS->Text = L"Projections:  " + std::to_wstring(pcsCount);
		this->textBox1->Text = L"";
	}

	void frmMain::axMap1_SelectBoxFinal(std::any sender, AxMapWinGIS::_DMapEvents_SelectBoxFinalEvent *e)
	{
		if (axMap1->CursorMode != MapWinGIS::tkCursorMode::cmSelection)
		{
			return;
		}

		// converting projected coordinates
		double xMax, xMin, yMax, yMin;
		xMax = xMin = yMin = yMax = 0.0;
		axMap1->PixelToProj(e->left, e->bottom, xMin, yMin);
		axMap1->PixelToProj(e->right, e->top, xMax, yMax);


		MapWinGIS::Extents *ext = new MapWinGIS::Extents();
		ext->SetBounds(xMin, yMin, 0.0, xMax, yMax, 0.0);

		int gcsCount, pcsCount;

		BoundingBox tempVar(xMin, xMax, yMin, yMax);
		projectionTreeView1->RefreshList(&tempVar, gcsCount, pcsCount);

		axMap1->DrawSelectedBounds(ext);

		UpdateStatusBar(gcsCount, pcsCount);
	}

	void frmMain::axMap1_MouseMoveEvent(std::any sender, AxMapWinGIS::_DMapEvents_MouseMoveEvent *e)
	{
		double x = 0.0, y = 0.0;
		axMap1->PixelToProj(static_cast<double>(e->x), static_cast<double>(e->y), x, y);

		std::wstring format = L"#.000";
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
		std::wstring sx = (x < -180.000) ? L"<180.0" : (x > 180.0) ? L">180.0" : x.ToString(format);
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to 'ToString':
		std::wstring sy = (y < -90.0) ? L"<90.0" : (y > 90.0) ? L">90.0" : y.ToString(format);
		this->lblPosition->Text = StringHelper::formatSimple(L"X={0}; Y={1}", sx, sy);
	}

	void frmMain::projectionTreeView1_CoordinateSystemSelected(Territory *cs)
	{
		if (cs == nullptr)
		{
			return;
		}
		epsgCode = cs->Code;

		this->textBox1->SelectAll();
		this->textBox1->SelectionColor = Color::Black;

		std::wstring s;
		MapWinGIS::GeoProjection *proj = new MapWinGIS::GeoProjection();
		if (proj->ImportFromEPSG(cs->Code))
		{
			this->textBox1->ShowProjection(proj->ExportToWKT());
			proj->WriteToFile(L"projectionText.proj");
		}
		else
		{
			s = L"Failed to intitialize GEOProj";
		}



		axMap1->DrawCoordinateSystem(cs);
	}

	void frmMain::btnFillCountryByArea_Click(std::any sender, EventArgs *e)
	{
		OpenFileDialog *dlg = new OpenFileDialog();
		dlg->Filter = L"MS Access (*.mdb)|*.mdb";
		if (dlg->ShowDialog() == System::Windows::Forms::DialogResult::OK)
		{
			ProjectionDatabase *pd = new ProjectionDatabase();
			pd->FillCountryByArea(dlg->FileName);
		}
	}

	void frmMain::btnOk_Click(std::any sender, EventArgs *e)
	{
		int hWnd = MessageHelper::FindWindow(L"", L"TopoGraphicxGIS1 - TopoGraphicxGIS");

		if (hWnd != 0)
		{
			int wParam = 800;
			MessageHelper::sendWindowsStringMessage(hWnd, wParam, std::to_wstring(epsgCode));
		}

	}

	void frmMain::btnCancel_Click(std::any sender, EventArgs *e)
	{
		Close();

	}

	void frmMain::Dispose(bool disposing)
	{
		if (disposing && (components != nullptr))
		{
			delete components;
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose(disposing);
	}

	void frmMain::InitializeComponent()
	{
		this->components = new System::ComponentModel::Container();
		System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(frmMain::typeid);
		this->btnUpdateAreas = new System::Windows::Forms::Button();
		this->splitContainer1 = new System::Windows::Forms::SplitContainer();
		this->projectionTreeView1 = new MapWindow::Controls->Projections.ProjectionTreeView();
		this->splitContainer2 = new System::Windows::Forms::SplitContainer();
		this->axMap1 = new MapWindow::Controls->Projections.ProjectionMap();
		this->panel1 = new System::Windows::Forms::Panel();
		this->panel2 = new System::Windows::Forms::Panel();
		this->textBox1 = new MapWindow::Controls->Projections.ProjectionTextBox();
		this->btnSetExtents = new System::Windows::Forms::Button();
		this->toolStrip1 = new System::Windows::Forms::ToolStrip();
		this->btnZoomIn = new System::Windows::Forms::ToolStripButton();
		this->btnZoomOut = new System::Windows::Forms::ToolStripButton();
		this->btnPan = new System::Windows::Forms::ToolStripButton();
		this->toolStripSeparator1 = new System::Windows::Forms::ToolStripSeparator();
		this->btnSelect = new System::Windows::Forms::ToolStripButton();
		this->btnClearExtents = new System::Windows::Forms::ToolStripButton();
		this->toolStripSeparator2 = new System::Windows::Forms::ToolStripSeparator();
		this->btnFillCountryByArea = new System::Windows::Forms::ToolStripButton();
		this->statusStrip1 = new System::Windows::Forms::StatusStrip();
		this->lblPosition = new System::Windows::Forms::ToolStripStatusLabel();
		this->lblViewBounds = new System::Windows::Forms::ToolStripStatusLabel();
		this->lblSelection = new System::Windows::Forms::ToolStripStatusLabel();
		this->lblGCS = new System::Windows::Forms::ToolStripStatusLabel();
		this->lblPCS = new System::Windows::Forms::ToolStripStatusLabel();
		this->btnOk = new System::Windows::Forms::Button();
		this->btnCancel = new System::Windows::Forms::Button();
		(static_cast<System::ComponentModel::ISupportInitialize*>(this->splitContainer1))->BeginInit();
		this->splitContainer1->Panel1->SuspendLayout();
		this->splitContainer1->Panel2->SuspendLayout();
		this->splitContainer1->SuspendLayout();
		(static_cast<System::ComponentModel::ISupportInitialize*>(this->splitContainer2))->BeginInit();
		this->splitContainer2->Panel1->SuspendLayout();
		this->splitContainer2->Panel2->SuspendLayout();
		this->splitContainer2->SuspendLayout();
		(static_cast<System::ComponentModel::ISupportInitialize*>(this->axMap1))->BeginInit();
		this->panel1->SuspendLayout();
		this->panel2->SuspendLayout();
		this->toolStrip1->SuspendLayout();
		this->statusStrip1->SuspendLayout();
		this->SuspendLayout();
		// 
		// btnUpdateAreas
		// 
		this->btnUpdateAreas->Location = System::Drawing::Point(793, 406);
		this->btnUpdateAreas->Name = L"btnUpdateAreas";
		this->btnUpdateAreas->Size = System::Drawing::Size(90, 26);
		this->btnUpdateAreas->TabIndex = 6;
		this->btnUpdateAreas->Text = L"Update Areas";
		this->btnUpdateAreas->UseVisualStyleBackColor = true;
		this->btnUpdateAreas->Visible = false;
		// 
		// splitContainer1
		// 
		this->splitContainer1->Dock = System::Windows::Forms::DockStyle::Fill;
		this->splitContainer1->Location = System::Drawing::Point(0, 46);
		this->splitContainer1->Name = L"splitContainer1";
		// 
		// splitContainer1.Panel1
		// 
		this->splitContainer1->Panel1->Controls->Add(this->projectionTreeView1);
		// 
		// splitContainer1.Panel2
		// 
		this->splitContainer1->Panel2->Controls->Add(this->splitContainer2);
		this->splitContainer1->Size = System::Drawing::Size(686, 374);
		this->splitContainer1->SplitterDistance = 420;
		this->splitContainer1->TabIndex = 14;
		// 
		// projectionTreeView1
		// 
		this->projectionTreeView1->Dock = System::Windows::Forms::DockStyle::Fill;
		this->projectionTreeView1->ImageIndex = 0;
		this->projectionTreeView1->Location = System::Drawing::Point(0, 0);
		this->projectionTreeView1->Name = L"projectionTreeView1";
		this->projectionTreeView1->SelectedImageIndex = 0;
		this->projectionTreeView1->Size = System::Drawing::Size(420, 374);
		this->projectionTreeView1->TabIndex = 0;
		this->projectionTreeView1->CoordinateSystemSelected += new MapWindow::Controls->Projections.ProjectionTreeView.CoordinateSystemSelectedDelegate(this->projectionTreeView1_CoordinateSystemSelected);
		// 
		// splitContainer2
		// 
		this->splitContainer2->Dock = System::Windows::Forms::DockStyle::Fill;
		this->splitContainer2->Location = System::Drawing::Point(0, 0);
		this->splitContainer2->Name = L"splitContainer2";
		this->splitContainer2->Orientation = System::Windows::Forms::Orientation::Horizontal;
		// 
		// splitContainer2.Panel1
		// 
		this->splitContainer2->Panel1->Controls->Add(this->axMap1);
		// 
		// splitContainer2.Panel2
		// 
		this->splitContainer2->Panel2->Controls->Add(this->panel1);
		this->splitContainer2->Size = System::Drawing::Size(262, 374);
		this->splitContainer2->SplitterDistance = 235;
		this->splitContainer2->TabIndex = 15;
		// 
		// axMap1
		// 
		this->axMap1->Dock = System::Windows::Forms::DockStyle::Fill;
		this->axMap1->Enabled = true;
		this->axMap1->Location = System::Drawing::Point(0, 0);
		this->axMap1->Name = L"axMap1";
		this->axMap1->OcxState = (static_cast<System::Windows::Forms::AxHost::State*>(resources->GetObject(L"axMap1.OcxState")));
		this->axMap1->Size = System::Drawing::Size(262, 235);
		this->axMap1->TabIndex = 0;
		// 
		// panel1
		// 
		this->panel1->AutoSize = true;
		this->panel1->Controls->Add(this->panel2);
		this->panel1->Dock = System::Windows::Forms::DockStyle::Fill;
		this->panel1->Location = System::Drawing::Point(0, 0);
		this->panel1->Name = L"panel1";
		this->panel1->Size = System::Drawing::Size(262, 135);
		this->panel1->TabIndex = 14;
		// 
		// panel2
		// 
		this->panel2->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->panel2->Controls->Add(this->textBox1);
		this->panel2->Dock = System::Windows::Forms::DockStyle::Fill;
		this->panel2->Location = System::Drawing::Point(0, 0);
		this->panel2->Name = L"panel2";
		this->panel2->Size = System::Drawing::Size(262, 135);
		this->panel2->TabIndex = 1;
		// 
		// textBox1
		// 
		this->textBox1->BorderStyle = System::Windows::Forms::BorderStyle::None;
		this->textBox1->Dock = System::Windows::Forms::DockStyle::Fill;
		this->textBox1->Font = new System::Drawing::Font(L"Courier New", 9.75F, System::Drawing::FontStyle::Regular, System::Drawing::GraphicsUnit::Point, (static_cast<unsigned char>(204)));
		this->textBox1->Location = System::Drawing::Point(0, 0);
		this->textBox1->Name = L"textBox1";
		this->textBox1->Size = System::Drawing::Size(260, 133);
		this->textBox1->TabIndex = 1;
		this->textBox1->Text = L"";
		// 
		// btnSetExtents
		// 
		this->btnSetExtents->Location = System::Drawing::Point(793, 374);
		this->btnSetExtents->Name = L"btnSetExtents";
		this->btnSetExtents->Size = System::Drawing::Size(77, 26);
		this->btnSetExtents->TabIndex = 14;
		this->btnSetExtents->Text = L"Limit extents";
		this->btnSetExtents->UseVisualStyleBackColor = true;
		// 
		// toolStrip1
		// 
		this->toolStrip1->Items->AddRange({this->btnZoomIn, this->btnZoomOut, this->btnPan, this->toolStripSeparator1, this->btnSelect, this->btnClearExtents, this->toolStripSeparator2, this->btnFillCountryByArea});
		this->toolStrip1->Location = System::Drawing::Point(0, 0);
		this->toolStrip1->Name = L"toolStrip1";
		this->toolStrip1->Size = System::Drawing::Size(686, 46);
		this->toolStrip1->TabIndex = 15;
		this->toolStrip1->Text = L"toolStrip1";
		this->toolStrip1->ItemClicked += new System::Windows::Forms::ToolStripItemClickedEventHandler(this->toolStrip1_ItemClicked);
		// 
		// btnZoomIn
		// 
		this->btnZoomIn->Checked = true;
		this->btnZoomIn->CheckState = System::Windows::Forms::CheckState::Checked;
		this->btnZoomIn->Image = EPSG_Reference::Properties::Resources::getzoom_in();
		this->btnZoomIn->ImageScaling = System::Windows::Forms::ToolStripItemImageScaling::None;
		this->btnZoomIn->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->btnZoomIn->Name = L"btnZoomIn";
		this->btnZoomIn->Size = System::Drawing::Size(56, 43);
		this->btnZoomIn->Text = L"Zoom in";
		this->btnZoomIn->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageAboveText;
		// 
		// btnZoomOut
		// 
		this->btnZoomOut->Image = EPSG_Reference::Properties::Resources::getzoom_out();
		this->btnZoomOut->ImageScaling = System::Windows::Forms::ToolStripItemImageScaling::None;
		this->btnZoomOut->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->btnZoomOut->Name = L"btnZoomOut";
		this->btnZoomOut->Size = System::Drawing::Size(64, 43);
		this->btnZoomOut->Text = L"Zoom out";
		this->btnZoomOut->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageAboveText;
		// 
		// btnPan
		// 
		this->btnPan->Image = EPSG_Reference::Properties::Resources::getpan();
		this->btnPan->ImageScaling = System::Windows::Forms::ToolStripItemImageScaling::None;
		this->btnPan->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->btnPan->Name = L"btnPan";
		this->btnPan->Size = System::Drawing::Size(58, 43);
		this->btnPan->Text = L"Pan map";
		this->btnPan->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageAboveText;
		// 
		// toolStripSeparator1
		// 
		this->toolStripSeparator1->Name = L"toolStripSeparator1";
		this->toolStripSeparator1->Size = System::Drawing::Size(6, 46);
		// 
		// btnSelect
		// 
		this->btnSelect->Image = EPSG_Reference::Properties::Resources::getzoom_selection();
		this->btnSelect->ImageScaling = System::Windows::Forms::ToolStripItemImageScaling::None;
		this->btnSelect->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->btnSelect->Name = L"btnSelect";
		this->btnSelect->Size = System::Drawing::Size(70, 43);
		this->btnSelect->Text = L"Set bounds";
		this->btnSelect->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageAboveText;
		// 
		// btnClearExtents
		// 
		this->btnClearExtents->Image = EPSG_Reference::Properties::Resources::getzoom_extent();
		this->btnClearExtents->ImageScaling = System::Windows::Forms::ToolStripItemImageScaling::None;
		this->btnClearExtents->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->btnClearExtents->Name = L"btnClearExtents";
		this->btnClearExtents->Size = System::Drawing::Size(81, 43);
		this->btnClearExtents->Text = L"Clear bounds";
		this->btnClearExtents->TextImageRelation = System::Windows::Forms::TextImageRelation::ImageAboveText;
		// 
		// toolStripSeparator2
		// 
		this->toolStripSeparator2->Name = L"toolStripSeparator2";
		this->toolStripSeparator2->Size = System::Drawing::Size(6, 46);
		// 
		// btnFillCountryByArea
		// 
		this->btnFillCountryByArea->DisplayStyle = System::Windows::Forms::ToolStripItemDisplayStyle::Text;
		this->btnFillCountryByArea->Image = (static_cast<System::Drawing::Image*>(resources->GetObject(L"btnFillCountryByArea.Image")));
		this->btnFillCountryByArea->ImageTransparentColor = System::Drawing::Color::Magenta;
		this->btnFillCountryByArea->Name = L"btnFillCountryByArea";
		this->btnFillCountryByArea->Size = System::Drawing::Size(115, 43);
		this->btnFillCountryByArea->Text = L"Fill Area by Country";
		this->btnFillCountryByArea->Visible = false;
		this->btnFillCountryByArea->Click += new System::EventHandler(this->btnFillCountryByArea_Click);
		// 
		// statusStrip1
		// 
		this->statusStrip1->Items->AddRange({this->lblPosition, this->lblViewBounds, this->lblSelection, this->lblGCS, this->lblPCS});
		this->statusStrip1->Location = System::Drawing::Point(0, 420);
		this->statusStrip1->Name = L"statusStrip1";
		this->statusStrip1->Size = System::Drawing::Size(686, 24);
		this->statusStrip1->TabIndex = 16;
		this->statusStrip1->Text = L"statusStrip1";
		// 
		// lblPosition
		// 
		this->lblPosition->BorderSides = System::Windows::Forms::ToolStripStatusLabelBorderSides::Right;
		this->lblPosition->BorderStyle = System::Windows::Forms::Border3DStyle::Etched;
		this->lblPosition->Name = L"lblPosition";
		this->lblPosition->Size = System::Drawing::Size(77, 19);
		this->lblPosition->Text = L"X=0.0; Y=0.0";
		// 
		// lblViewBounds
		// 
		this->lblViewBounds->Name = L"lblViewBounds";
		this->lblViewBounds->Size = System::Drawing::Size(75, 19);
		this->lblViewBounds->Text = L"ViewBounds:";
		this->lblViewBounds->Visible = false;
		// 
		// lblSelection
		// 
		this->lblSelection->BorderSides = System::Windows::Forms::ToolStripStatusLabelBorderSides::Left;
		this->lblSelection->BorderStyle = System::Windows::Forms::Border3DStyle::Etched;
		this->lblSelection->Name = L"lblSelection";
		this->lblSelection->Size = System::Drawing::Size(105, 19);
		this->lblSelection->Text = L"Selection bounds:";
		this->lblSelection->Visible = false;
		// 
		// lblGCS
		// 
		this->lblGCS->BorderSides = System::Windows::Forms::ToolStripStatusLabelBorderSides::Right;
		this->lblGCS->BorderStyle = System::Windows::Forms::Border3DStyle::Etched;
		this->lblGCS->Name = L"lblGCS";
		this->lblGCS->Size = System::Drawing::Size(70, 19);
		this->lblGCS->Text = L"GCS count:";
		// 
		// lblPCS
		// 
		this->lblPCS->Name = L"lblPCS";
		this->lblPCS->Size = System::Drawing::Size(65, 19);
		this->lblPCS->Text = L"PCS count:";
		// 
		// btnOk
		// 
		this->btnOk->Location = System::Drawing::Point(599, 12);
		this->btnOk->Name = L"btnOk";
		this->btnOk->Size = System::Drawing::Size(75, 23);
		this->btnOk->TabIndex = 17;
		this->btnOk->Text = L"Ok";
		this->btnOk->UseVisualStyleBackColor = true;
		this->btnOk->Click += new System::EventHandler(this->btnOk_Click);
		// 
		// btnCancel
		// 
		this->btnCancel->Location = System::Drawing::Point(499, 12);
		this->btnCancel->Name = L"btnCancel";
		this->btnCancel->Size = System::Drawing::Size(75, 23);
		this->btnCancel->TabIndex = 18;
		this->btnCancel->Text = L"Close";
		this->btnCancel->UseVisualStyleBackColor = true;
		this->btnCancel->Click += new System::EventHandler(this->btnCancel_Click);
		// 
		// frmMain
		// 
		this->AutoScaleDimensions = System::Drawing::SizeF(6.0F, 13.0F);
		this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
		this->ClientSize = System::Drawing::Size(686, 444);
		this->Controls->Add(this->btnCancel);
		this->Controls->Add(this->btnOk);
		this->Controls->Add(this->btnUpdateAreas);
		this->Controls->Add(this->splitContainer1);
		this->Controls->Add(this->btnSetExtents);
		this->Controls->Add(this->toolStrip1);
		this->Controls->Add(this->statusStrip1);
		this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::Fixed3D;
		this->Icon = (static_cast<System::Drawing::Icon*>(resources->GetObject(L"$this.Icon")));
		this->Name = L"frmMain";
		this->ShowInTaskbar = false;
		this->Text = L"EPSG Coordinate System Reference";
		this->splitContainer1->Panel1->ResumeLayout(false);
		this->splitContainer1->Panel2->ResumeLayout(false);
		(static_cast<System::ComponentModel::ISupportInitialize*>(this->splitContainer1))->EndInit();
		this->splitContainer1->ResumeLayout(false);
		this->splitContainer2->Panel1->ResumeLayout(false);
		this->splitContainer2->Panel2->ResumeLayout(false);
		this->splitContainer2->Panel2->PerformLayout();
		(static_cast<System::ComponentModel::ISupportInitialize*>(this->splitContainer2))->EndInit();
		this->splitContainer2->ResumeLayout(false);
		(static_cast<System::ComponentModel::ISupportInitialize*>(this->axMap1))->EndInit();
		this->panel1->ResumeLayout(false);
		this->panel2->ResumeLayout(false);
		this->toolStrip1->ResumeLayout(false);
		this->toolStrip1->PerformLayout();
		this->statusStrip1->ResumeLayout(false);
		this->statusStrip1->PerformLayout();
		this->ResumeLayout(false);
		this->PerformLayout();

	}
}
