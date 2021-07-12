#include "fmMain.h"

namespace EPSG_Reference
{
	using namespace MapWindow::Controls::Projections;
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
			this->axMap1.MouseMoveEvent += new AxMapWinGIS::_DMapEvents_MouseMoveEventHandler(axMap1_MouseMoveEvent);
			this->axMap1.SelectBoxFinal += new AxMapWinGIS::_DMapEvents_SelectBoxFinalEventHandler(axMap1_SelectBoxFinal);
			this->setWindowState(FormWindowState::Normal);
			this->axMap1.ZoomToMaxExtents();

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

		std::vector<std::wstring> files = Directory::GetFiles(path, L"*.db3");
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
			this->projectionTreeView1.RefreshList(gcsCount,pcsCount);
			this->UpdateStatusBar(gcsCount, pcsCount);
		}

		axMap1::LoadStateFromExeName(Application::ExecutablePath);
		return true;
	}

	void frmMain::toolStrip1_ItemClicked(std::any sender, ToolStripItemClickedEventArgs *e)
	{
		if (e->ClickedItem == nullptr)
		{
			return;
		}

		(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_ZOOM_IN]))->Checked = false;
		(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_ZOOM_OUT]))->Checked = false;
		(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_ZOOM_PAN]))->Checked = false;
		(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_SELECT]))->Checked = false;

//C# TO C++ CONVERTER NOTE: The following 'switch' operated on a string variable and was converted to C++ 'if-else' logic:
//		switch (e.ClickedItem.Name.ToLower())
//ORIGINAL LINE: case "btnzoomin":
		if (e->ClickedItem->Name->ToLower() == L"btnzoomin")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmZoomIn;
				(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_ZOOM_IN]))->Checked = true;
		}
//ORIGINAL LINE: case "btnzoomout":
		else if (e->ClickedItem->Name->ToLower() == L"btnzoomout")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmZoomOut;
				(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_ZOOM_OUT]))->Checked = true;
		}
//ORIGINAL LINE: case "btnpan":
		else if (e->ClickedItem->Name->ToLower() == L"btnpan")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmPan;
				(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_ZOOM_PAN]))->Checked = true;
		}
//ORIGINAL LINE: case "btnselect":
		else if (e->ClickedItem->Name->ToLower() == L"btnselect")
		{
				axMap1->CursorMode = MapWinGIS::tkCursorMode::cmSelection;
				(static_cast<ToolStripButton*>(toolStrip1::Items[BTN_SELECT]))->Checked = true;
		}
//ORIGINAL LINE: case "btnclearextents":
		else if (e->ClickedItem->Name->ToLower() == L"btnclearextents")
		{
				axMap1::ClearBounds();
				axMap1::ClearCoordinateSystem();
				int gcsCount, pcsCount;
				projectionTreeView1::RefreshList(gcsCount, pcsCount);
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
		if (axMap1::CursorMode != MapWinGIS::tkCursorMode::cmSelection)
		{
			return;
		}

		// converting projected coordinates
		double xMax, xMin, yMax, yMin;
		xMax = xMin = yMin = yMax = 0.0;
		axMap1::PixelToProj(e->left, e->bottom, xMin, yMin);
		axMap1::PixelToProj(e->right, e->top, xMax, yMax);


		MapWinGIS::Extents *ext = new MapWinGIS::Extents();
		ext->SetBounds(xMin, yMin, 0.0, xMax, yMax, 0.0);

		int gcsCount, pcsCount;

		BoundingBox tempVar(xMin, xMax, yMin, yMax);
		projectionTreeView1::RefreshList(&tempVar, gcsCount, pcsCount);

		axMap1::DrawSelectedBounds(ext);

		UpdateStatusBar(gcsCount, pcsCount);
	}

	void frmMain::axMap1_MouseMoveEvent(std::any sender, AxMapWinGIS::_DMapEvents_MouseMoveEvent *e)
	{
		double x = 0.0, y = 0.0;
		axMap1::PixelToProj(static_cast<double>(e->x), static_cast<double>(e->y), x, y);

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
			this->textBox1.ShowProjection(proj->ExportToWKT());
			proj->WriteToFile(L"projectionText.proj");
		}
		else
		{
			s = L"Failed to intitialize GEOProj";
		}



		axMap1::DrawCoordinateSystem(cs);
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

	bool MessageHelper::bringAppToFront(int hWnd)
	{
		return SetForegroundWindow(hWnd);
	}

	int MessageHelper::sendWindowsStringMessage(int hWnd, int wParam, const std::wstring &msg)
	{
		int result = 0;

		if (hWnd > 0)
		{
			std::vector<unsigned char> sarr = System::Text::Encoding::Default->GetBytes(msg);
			int len = sarr.size();
			COPYDATASTRUCT cds;
			cds.dwData = static_cast<std::any>(800);
			cds.lpData = msg;
			cds.cbData = len + 1;
			result = SendMessage(hWnd, WM_COPYDATA, wParam, cds);
		}

		return result;
	}

	int MessageHelper::sendWindowsMessage(int hWnd, int Msg, int wParam, int lParam)
	{
		int result = 0;

		if (hWnd > 0)
		{
			result = SendMessage(hWnd, Msg, wParam, lParam);
		}

		return result;
	}

	int MessageHelper::getWindowId(const std::wstring &className, const std::wstring &windowName)
	{
		return FindWindow(className, windowName);
	}
}