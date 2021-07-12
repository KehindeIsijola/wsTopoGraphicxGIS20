#include "Legend.h"
#include "Groups.h"
#include "Layers.h"
#include "Group.h"
#include "globals.h"
#include "Layer.h"
#include "Properties/Resources.Designer.h"

using namespace MapWindow::Interfaces;

namespace LegendControl
{

	bool Legend::getDisplayTilesGroup() const
	{
		return privateDisplayTilesGroup;
	}

	void Legend::setDisplayTilesGroup(bool value)
	{
		privateDisplayTilesGroup = value;
	}

	void Legend::FireLayerVisibleChanged(int Handle, bool NewState, bool &Cancel)
	{
		if (LayerVisibleChanged != nullptr)
		{
			for (auto listener : LayerVisibleChanged->listeners())
			{
				listener(Handle, NewState, Cancel);
			}
		}
	}

	void Legend::FireGroupPositionChanged(int Handle)
	{
		if (GroupPositionChanged != nullptr)
		{
			for (auto listener : GroupPositionChanged->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireGroupAdded(int Handle)
	{
		if (GroupAdded != nullptr)
		{
			for (auto listener : GroupAdded->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireGroupRemoved(int Handle)
	{
		if (GroupRemoved != nullptr)
		{
			for (auto listener : GroupRemoved->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerPositionChanged(int Handle)
	{
		if (LayerPositionChanged != nullptr)
		{
			for (auto listener : LayerPositionChanged->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerSelected(int Handle)
	{
		if (LayerSelected != nullptr)
		{
			for (auto listener : LayerSelected->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerAdded(int Handle)
	{
		if (LayerAdded != nullptr)
		{
			for (auto listener : LayerAdded->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerRemoved(int Handle)
	{
		if (LayerRemoved != nullptr)
		{
			for (auto listener : LayerRemoved->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLegendClick(MouseButtons button, Point Location)
	{
		if (LegendClick != nullptr)
		{
			for (auto listener : LegendClick->listeners())
			{
				listener(button, Location);
			}
		}
	}

	void Legend::FireGroupMouseUp(int Handle, MouseButtons button)
	{
		if (GroupMouseUp != nullptr)
		{
			for (auto listener : GroupMouseUp->listeners())
			{
				listener(Handle, button);
			}
		}
	}

	void Legend::FireGroupMouseDown(int Handle, MouseButtons button)
	{
		if (GroupMouseDown != nullptr)
		{
			for (auto listener : GroupMouseDown->listeners())
			{
				listener(Handle, button);
			}
		}
	}

	void Legend::FireGroupDoubleClick(int Handle)
	{
		if (GroupDoubleClick != nullptr)
		{
			for (auto listener : GroupDoubleClick->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerMouseUp(int Handle, MouseButtons button)
	{
		if (LayerMouseUp != nullptr)
		{
			for (auto listener : LayerMouseUp->listeners())
			{
				listener(Handle, button);
			}
		}
	}

	void Legend::FireLayerMouseDown(int Handle, MouseButtons button)
	{
		if (LayerMouseDown != nullptr)
		{
			for (auto listener : LayerMouseDown->listeners())
			{
				listener(Handle, button);
			}
		}
	}

	void Legend::FireTileLayerDoubleClick(int X, int Y)
	{
		if (TileLayerDoubleClick != nullptr)
		{
			for (auto listener : TileLayerDoubleClick->listeners())
			{
				listener(X, Y);
			}
		}
	}

	void Legend::FireLayerDoubleClick(int Handle)
	{
		if (LayerDoubleClick != nullptr)
		{
			for (auto listener : LayerDoubleClick->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireGroupCheckboxClicked(int Handle, VisibleStateEnum State)
	{
		if (nullptr != GroupCheckboxClicked)
		{
			for (auto listener : GroupCheckboxClicked->listeners())
			{
				listener(Handle, State);
			}
		}
	}

	void Legend::FireGroupExpandedChanged(int Handle, bool Expanded)
	{
		if (nullptr != GroupExpandedChanged)
		{
			for (auto listener : GroupExpandedChanged->listeners())
			{
				listener(Handle, Expanded);
			}
		}
	}

	void Legend::FireLayerCheckboxClicked(int Handle, bool NewState)
	{
		if (nullptr != LayerCheckboxClicked)
		{
			for (auto listener : LayerCheckboxClicked->listeners())
			{
				listener(Handle, NewState);
			}
		}
	}

	void Legend::FireLayerColorboxClicked(int Handle)
	{
		if (LayerColorboxClicked != nullptr)
		{
			for (auto listener : LayerColorboxClicked->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerCategoryClicked(int Handle, int Category)
	{
		if (LayerCategoryClicked != nullptr)
		{
			for (auto listener : LayerCategoryClicked->listeners())
			{
				listener(Handle, Category);
			}
		}
	}

	void Legend::FireLayerChartClicked(int Handle)
	{
		if (LayerChartClicked != nullptr)
		{
			for (auto listener : LayerChartClicked->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerChartFieldClicked(int Handle, int Field)
	{
		if (LayerChartFieldClicked != nullptr)
		{
			for (auto listener : LayerChartFieldClicked->listeners())
			{
				listener(Handle, Field);
			}
		}
	}

	void Legend::FireLayerLabelClicked(int Handle)
	{
		if (LayerLabelClicked != nullptr)
		{
			for (auto listener : LayerLabelClicked->listeners())
			{
				listener(Handle);
			}
		}
	}

	void Legend::FireLayerLabelCategoryClicked(int Handle, int Category)
	{
		if (LayerLabelCategoryClicked != nullptr)
		{
			for (auto listener : LayerLabelCategoryClicked->listeners())
			{
				listener(Handle, Category);
			}
		}
	}

	void Legend::FireLayerLabelsClicked(int Handle)
	{
		if (LayerLabelsClicked != nullptr)
		{
			for (auto listener : LayerLabelsClicked->listeners())
			{
				listener(Handle);
			}
		}
	}

	Legend::Legend()
	{
		// This call is required by the Windows.Forms Form Designer.
		InitializeComponent();

		m_GroupManager = new Groups(this);
		m_LayerManager = new Layers(this);

		m_LockCount = 0;
		m_SelectedLayerHandle = -1;
		m_SelectedGroupHandle = -1;
		m_Font = new Font(L"Arial", 8);
		m_BoldFont = new Font(L"Arial", 8, System::Drawing::FontStyle::Bold);
		m_SelectedColor = Color::FromArgb(255, 240, 240, 240);
		m_BoxLineColor = Color::Gray;
		m_showGroupFolders = true;
		//m_ToolTip = new ToolTip(components);
		setDisplayTilesGroup(false);
	}

	void Legend::Dispose(bool disposing)
	{
		if (disposing)
		{
			if (components != nullptr)
			{
				delete components;
			}
		}
//C# TO C++ CONVERTER NOTE: There is no explicit call to the base class destructor in C++:
//		base.Dispose(disposing);
	}

	void Legend::InitializeComponent()
	{
		this->components = new System::ComponentModel::Container();
		System::ComponentModel::ComponentResourceManager *resources = new System::ComponentModel::ComponentResourceManager(Legend::typeid);
		this->vScrollBar = new System::Windows::Forms::VScrollBar();
		this->Icons = new System::Windows::Forms::ImageList(this->components);
		this->SuspendLayout();
		// 
		// vScrollBar
		// 
		this->vScrollBar->Location = System::Drawing::Point(120, 44);
		this->vScrollBar->Name = L"vScrollBar";
		this->vScrollBar->Size = System::Drawing::Size(17, 232);
		this->vScrollBar->TabIndex = 0;
		this->vScrollBar->Scroll += new System::Windows::Forms::ScrollEventHandler(this->vScrollBar_Scroll);
		// 
		// Icons
		// 
		this->Icons->ImageStream = (static_cast<System::Windows::Forms::ImageListStreamer*>(resources->GetObject(L"Icons.ImageStream")));
		this->Icons->TransparentColor = System::Drawing::Color::Transparent;
		this->Icons->Images->SetKeyName(0, L"");
		this->Icons->Images->SetKeyName(1, L"");
		this->Icons->Images->SetKeyName(2, L"");
		this->Icons->Images->SetKeyName(3, L"");
		this->Icons->Images->SetKeyName(4, L"");
		this->Icons->Images->SetKeyName(5, L"");
		this->Icons->Images->SetKeyName(6, L"tag_blue.png");
		this->Icons->Images->SetKeyName(7, L"tag_gray.png");
		// 
		// Legend
		// 
		this->setBackColor(System::Drawing::Color::White);
		this->getControls()->Add(this->vScrollBar);
		this->setName(L"Legend");
		this->setSize(System::Drawing::Size(156, 336));
		this->DoubleClick += new System::EventHandler(this->Legend_DoubleClick);
		this->MouseMove += new System::Windows::Forms::MouseEventHandler(this->Legend_MouseMove);
		this->MouseDown += new System::Windows::Forms::MouseEventHandler(this->Legend_MouseDown);
		this->MouseUp += new System::Windows::Forms::MouseEventHandler(this->Legend_MouseUp);
		this->ResumeLayout(false);

	}

	bool Legend::getShowLabels() const
	{
		return m_ShowLabels;
	}

	void Legend::setShowLabels(bool value)
	{
		m_ShowLabels = value;
	}

	LegendControl::Groups *Legend::getGroups() const
	{
		return m_GroupManager;
	}

	LegendControl::Layers *Legend::getLayers() const
	{
		return m_LayerManager;
	}

	int Legend::AddGroup(const std::wstring &Name)
	{
		return AddGroup(Name, -1);
	}

	int Legend::AddGroup(const std::wstring &Name, int Position)
	{
		Group *grp = CreateGroup(Name, Position);
		if (grp == nullptr)
		{
			globals::LastError = L"Failed to create instance of class 'Group'";
			return INVALID_GROUP;
		}

		Redraw();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		FireGroupAdded(grp->getHandle());

		return grp->getHandle();
	}

	Color Legend::getSelectedColor() const
	{
		return m_SelectedColor;
	}

	void Legend::setSelectedColor(Color value)
	{
		m_SelectedColor = value;
	}

	bool Legend::getShowGroupFolders() const
	{
		return m_showGroupFolders;
	}

	void Legend::setShowGroupFolders(bool value)
	{
		m_showGroupFolders = value;
	}

	bool Legend::RemoveGroup(int Handle)
	{
		Group *grp = nullptr;
		bool LayerInGroupWasSelected = false;

		//if(IS_VALID_INDEX(m_GroupPositions,Handle) && m_GroupPositions[Handle] != INVALID_GROUP)
		if (IsValidGroup(Handle) == true)
		{
			int index = std::any_cast<int>(m_GroupPositions[Handle]);
			grp = std::any_cast<Group*>(m_AllGroups[index]);

			//remove any layers within the specified group
			while (grp->Layers->Count > 0)
			{
				int lyr = (static_cast<Layer*>(grp->Layers[0]))->getHandle();
				LayerInGroupWasSelected = LayerInGroupWasSelected || (m_SelectedLayerHandle == lyr);
				RemoveLayer(lyr);
				GC::Collect();
			}

			m_AllGroups->RemoveAt(index);
			UpdateGroupPositions();

			// Chris M 11/16/2006 don't just select nothing, could be
			// problematic. Instead intelligently select a new layer if possible.
			// FireLayerSelected(-1);
			if (LayerInGroupWasSelected)
			{
				m_SelectedLayerHandle = (m_Map->NumLayers > 0 ? m_Map->get_LayerHandle(m_Map->NumLayers - 1) : -1);

				FireLayerSelected(m_SelectedLayerHandle);
			}

			Redraw();

			//Christian Degrassi 2010-02-25: This fixes issue 1622
			FireGroupRemoved(Handle);
		}
		else
		{
			globals::LastError = L"Invalid Group Handle";
			return false;
		}
		return true;
	}

	bool Legend::RemoveLayer(int LayerHandle)
	{
		int GroupIndex, LayerIndex;
		Layer *lyr = FindLayerByHandle(LayerHandle, GroupIndex, LayerIndex);
		if (lyr == nullptr)
		{
			return false;
		}

		Group *grp = std::any_cast<Group*>(m_AllGroups[GroupIndex]);
		grp->Layers->RemoveAt(LayerIndex);

		m_Map->RemoveLayer(LayerHandle);

		if (LayerHandle == m_SelectedLayerHandle)
		{
			m_SelectedLayerHandle = m_Map->get_LayerHandle(m_Map->NumLayers - 1);

			FireLayerSelected(m_SelectedLayerHandle);
		}

		grp->RecalcHeight();
		Redraw();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		FireLayerRemoved(LayerHandle);

		return true;
	}

	void Legend::UpdateGroupPositions()
	{
		int grpCount = m_AllGroups->Count;
		int HandleCount = m_GroupPositions->Count;
		int i;

		//reset all positions
		for (i = 0; i < HandleCount; i++)
		{
			m_GroupPositions[i] = INVALID_GROUP;
		}

		//set valid group positions for existing groups
		for (i = 0; i < grpCount; i++)
		{
			m_GroupPositions[(std::any_cast<Group*>(m_AllGroups[i]))->Handle] = i;
		}
	}

	Group *Legend::CreateGroup(const std::wstring &caption, int Position)
	{
		Group *grp = new Group(this);
		if (caption.length() < 1)
		{
			grp->setText(L"New Group");
		}
		else
		{
			grp->setText(caption);
		}

		grp->m_Handle = m_GroupPositions->Count;
		m_GroupPositions->Add(INVALID_GROUP);

		if (Position < 0 || Position >= m_AllGroups->Count)
		{
			//put it at the top
			m_GroupPositions[grp->getHandle()] = m_AllGroups->Count;
			m_AllGroups->Add(grp);
		}
		else
		{
			//put it where they requested
			m_GroupPositions[grp->getHandle()] = Position;
			m_AllGroups->Insert(Position, grp);

			UpdateGroupPositions();
		}
		return grp;
	}

	void Legend::DrawBox(Graphics *DrawTool, Rectangle rect, Color LineColor)
	{
		Pen *pen;
		pen = new Pen(LineColor);

		DrawTool->DrawRectangle(pen, rect);
		pen = nullptr;
	}

	void Legend::DrawBox(Graphics *DrawTool, Rectangle rect, Color LineColor, Color BackColor)
	{
		Pen *pen;
		pen = new Pen(BackColor);
		DrawTool->FillRectangle(pen->Brush, rect);

		pen = new Pen(LineColor);

		DrawTool->DrawRectangle(pen, rect);
		pen = nullptr;
	}

	void Legend::SwapBuffers()
	{
		SwapBuffers(m_BackBuffer, m_FrontBuffer);
	}

	void Legend::SwapBuffers(Image *BackBuffer)
	{
		SwapBuffers(BackBuffer, m_FrontBuffer);
	}

	void Legend::SwapBuffers(Image *BackBuffer, Graphics *FrontBuffer)
	{
		try
		{
			// temporary: checking random property to be sure the object is valid
			float k = FrontBuffer->DpiX;
		}
		catch (const std::runtime_error &ex)
		{
			// We'll log the error.
			System::Diagnostics::Trace::WriteLine(ex.what());
			return;
		}

		FrontBuffer->DrawImage(BackBuffer, 0, 0);
		FrontBuffer->Flush(FlushIntention::Sync);
	}

	void Legend::SwapBuffers(Image *BackBuffer, Image *FrontBuffer)
	{
		Graphics *draw = Graphics::FromImage(FrontBuffer);
		draw->DrawImage(BackBuffer, 0, 0);
		draw->Flush(System::Drawing::Drawing2D::FlushIntention::Sync);
	}

	void Legend::DrawGroup(Graphics *DrawTool, Group *grp, Rectangle bounds, bool IsSnapshot)
	{
		int CurLeft = Constants::GRP_INDENT, CurWidth = bounds.Width - Constants::GRP_INDENT - Constants::ITEM_RIGHT_PAD, CurTop = bounds.Top, CurHeight = Constants::ITEM_HEIGHT;

		Rectangle rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

		CurLeft = Constants::GRP_INDENT + Constants::EXPAND_BOX_LEFT_PAD;
		CurTop = bounds.Top;
		bool DrawCheck = false;
		//Color BoxBackColor = Color.White;
		bool DrawGrayCheckbox = false;
		int GroupHeight = grp->getHeight();
		grp->Top = bounds.Top;

		if (grp->getVisibleState() == VisibleStateEnum::vsALL_VISIBLE || grp->getVisibleState() == VisibleStateEnum::vsPARTIAL_VISIBLE)
		{
			DrawCheck = true;
		}

		//draw the border if the group is the one that contains the selected layer and
		//the group is collapsed
		if (grp->getHandle() == m_SelectedGroupHandle && grp->getExpanded() == false && IsSnapshot == false)
		{
			rect = Rectangle(Constants::GRP_INDENT, CurTop, bounds.Width - Constants::GRP_INDENT - Constants::ITEM_RIGHT_PAD, Constants::ITEM_HEIGHT);
			DrawBox(DrawTool, rect, m_BoxLineColor, m_SelectedColor);
		}

		//draw the +- box if there are sub items
		if (grp->Layers->Count > 0 && IsSnapshot == false)
		{
			DrawExpansionBox(DrawTool, bounds.Top + Constants::EXPAND_BOX_TOP_PAD, Constants::GRP_INDENT + Constants::EXPAND_BOX_LEFT_PAD, grp->getExpanded());
		}

		if (grp->getVisibleState() == VisibleStateEnum::vsPARTIAL_VISIBLE)
		{
			DrawGrayCheckbox = true;
		}
		//BoxBackColor = Color.LightGray;

		if (IsSnapshot == false && grp->getExpanded() == true && grp->Layers->Count > 0 && getMap()->ShapeDrawingMethod != MapWinGIS::tkShapeDrawingMethod::dmNewSymbology)
		{
			int endY = grp->Top + Constants::ITEM_HEIGHT;

			Pen *BlackPen = new Pen(m_BoxLineColor);
			DrawTool->DrawLine(BlackPen, Constants::VERT_LINE_INDENT, bounds.Top + Constants::VERT_LINE_GRP_TOP_OFFSET, Constants::VERT_LINE_INDENT, endY);
		}

		CurLeft = Constants::GRP_INDENT;
		if (bounds.Width > 35 && IsSnapshot == false)
		{
			if (!grp->getStateLocked())
			{
				CurLeft = Constants::GRP_INDENT + Constants::CHECK_LEFT_PAD;
				DrawCheckBox(DrawTool, bounds.Top + Constants::CHECK_TOP_PAD, CurLeft, DrawCheck, DrawGrayCheckbox);
			}
		}

		CurLeft = Constants::GRP_INDENT + Constants::TEXT_LEFT_PAD;

		if (grp->getIcon() != nullptr && bounds.Width > 55)
		{
			//draw the icon
			DrawPicture(DrawTool, bounds.Right - Constants::ICON_RIGHT_PAD, CurTop + Constants::ICON_TOP_PAD, Constants::ICON_SIZE, Constants::ICON_SIZE, grp->getIcon());

			//set the boundaries for text so that the text and icon don't overlap
			if (IsSnapshot == true)
			{
				CurLeft = Constants::GRP_INDENT;
			}
			else
			{
				CurLeft = Constants::GRP_INDENT + Constants::TEXT_LEFT_PAD;
			}

			CurTop = bounds.Top + Constants::TEXT_TOP_PAD;
			CurWidth = bounds.Width - CurLeft - Constants::TEXT_RIGHT_PAD;
			CurHeight = Constants::TEXT_HEIGHT;
			rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);
		}
		else
		{
			//Bitmap bmp = LegendControl.Properties.Resources.folder1;
			//DrawPicture(DrawTool, bounds.Right - Constants.ICON_RIGHT_PAD, CurTop + Constants.ICON_TOP_PAD, Constants.ICON_SIZE, Constants.ICON_SIZE, bmp);

			if (IsSnapshot == true)
			{
				CurLeft = Constants::GRP_INDENT;
			}
			else
			{
				CurLeft = Constants::GRP_INDENT + Constants::TEXT_LEFT_PAD;
			}

			CurTop = bounds.Top + Constants::TEXT_TOP_PAD;
			CurWidth = bounds.Width - CurLeft - Constants::TEXT_RIGHT_PAD_NO_ICON;
			CurHeight = Constants::TEXT_HEIGHT;
			rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);
		}

		// group icon
		if (getMap()->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology && m_showGroupFolders)
		{
			int size = 16;
			Bitmap *bmp = grp->getExpanded() ? LegendControl::Properties::Resources::getfolder_open() : LegendControl::Properties::Resources::getfolder();
			rect.Offset(0, -2);
			DrawPicture(DrawTool, rect.Left, rect.Top, size, size, bmp);

			rect = Rectangle(rect.X + size + 3, rect.Y + 2, rect.Width - size, rect.Height);
		}

		// group name
		if (grp->getHandle() == m_SelectedGroupHandle && IsSnapshot == false)
		{
			DrawText(DrawTool, grp->getText(), rect, m_BoldFont);
		}
		else
		{
			DrawText(DrawTool, grp->getText(), rect, m_Font);
		}

		//set up the boundaries for drawing list items
		CurTop = bounds.Top + Constants::ITEM_HEIGHT;

		if (grp->getExpanded() || IsSnapshot == true)
		{
			int ItemCount;
			ItemCount = grp->Layers->Count;
			Layer *lyr = nullptr;
			int newLeft = bounds.X + Constants::LIST_ITEM_INDENT;
			int newWidth = bounds.Width - newLeft;
			rect = Rectangle(newLeft, CurTop, newWidth, bounds.Height - CurTop);

			Pen *pen = new Pen(this->m_BoxLineColor);

			//now draw each of the subitems
			for (int i = ItemCount - 1; i >= 0; i--)
			{
				lyr = static_cast<Layer*>(grp->Layers[i]);
				if (!lyr->getHideFromLegend())
				{
					//clipping
					if (rect.Top + lyr->getHeight() < this->getClientRectangle().Top && IsSnapshot == false)
					{
						//update the rectangle for the next layer
						rect.Y += lyr->getHeight();
						rect.Height -= lyr->getHeight();

						//Skip drawing this layer and move onto the next one
						continue;
					}

					DrawLayer(DrawTool, lyr, rect, IsSnapshot);

					bool drawLines = (m_Map->ShapeDrawingMethod != MapWinGIS::tkShapeDrawingMethod::dmNewSymbology);

					if (IsSnapshot == false && drawLines == true)
					{
						//draw sub-item vertical line
						if (i != 0 && !(static_cast<Layer*>(grp->Layers[i - 1]))->getHideFromLegend()) //not the last visible layer
						{
							DrawTool->DrawLine(pen, Constants::VERT_LINE_INDENT, lyr->Top, Constants::VERT_LINE_INDENT, lyr->Top + lyr->getHeight() + Constants::ITEM_PAD);
						}
						else //only draw down to box, not down to next item in list(since there is no next item)
						{
							DrawTool->DrawLine(pen, Constants::VERT_LINE_INDENT, lyr->Top, Constants::VERT_LINE_INDENT, static_cast<int>(lyr->Top + .55 * Constants::ITEM_HEIGHT));
						}

						//draw Horizontal line over to the Vertical Sub-lyr line
						CurTop = static_cast<int>(rect.Top + .5 * Constants::ITEM_HEIGHT);

						if ((lyr->ColorLegend == nullptr || lyr->ColorLegend->Count == 0) && (lyr->PointImageScheme == nullptr || lyr->PointImageScheme->getNumberItems() == 0))
						{

							// Color or image schemes do not exist with the layer

							// if the layer is selected
							if (lyr->getHandle() == m_SelectedLayerHandle)
							{
								DrawTool->DrawLine(pen, Constants::VERT_LINE_INDENT, CurTop, rect.Left + Constants::EXPAND_BOX_LEFT_PAD - 3, CurTop);
							}
							else
							{
								// if the layer is not selected
								DrawTool->DrawLine(pen, Constants::VERT_LINE_INDENT, CurTop, rect.Left + Constants::CHECK_LEFT_PAD, CurTop);
								//DrawTool.DrawLine(pen, Constants.VERT_LINE_INDENT, CurTop, rect.Left + Constants.EXPAND_BOX_LEFT_PAD, CurTop);
							}
						}
						//
						else
						{
							// There is color or image scheme with the layer

							// if the layer is selected
							if (lyr->getHandle() == m_SelectedLayerHandle)
							{
								DrawTool->DrawLine(pen, Constants::VERT_LINE_INDENT, CurTop, rect.Left + Constants::EXPAND_BOX_LEFT_PAD - 3, CurTop);
							}
							// if the layer is not selected
							else
							{
								DrawTool->DrawLine(pen, Constants::VERT_LINE_INDENT, CurTop, rect.Left + Constants::EXPAND_BOX_LEFT_PAD, CurTop);
							}
						}

						//set up the rectangle for the next layer
						rect.Y += lyr->getHeight();
						rect.Height -= lyr->getHeight();
					}
					else if (IsSnapshot == true)
					{
						rect.Y += lyr->CalcHeight(true);
						rect.Height -= lyr->CalcHeight(true);
					}
					else
					{
						rect.Y += lyr->CalcHeight(lyr->getExpanded());
						rect.Height -= lyr->CalcHeight(lyr->getExpanded());
					}

					if (rect.Top >= this->getClientRectangle().Bottom && IsSnapshot == false)
					{
						break;
					}
				}
			}
		}
	}

	void Legend::DrawText(Graphics *DrawTool, const std::wstring &text, Rectangle rect, Font *font, Color penColor)
	{
		Pen *pen = new Pen(penColor);
		DrawTool->DrawString(text, font, pen->Brush, rect);
	}

	void Legend::DrawText(Graphics *DrawTool, const std::wstring &text, Rectangle rect, Font *font)
	{
		DrawText(DrawTool, text, rect, font, Color::Black);
	}

	int Legend::getSelectedLayer() const
	{
		if (m_LayerManager == nullptr)
		{
			return 0;
		}
		return (m_LayerManager->getCount() == 0 ? -1 : m_SelectedLayerHandle);
	}

	void Legend::setSelectedLayer(int value)
	{
		int GroupIndex, LayerIndex;

		if (m_SelectedLayerHandle != value && FindLayerByHandle(value, GroupIndex, LayerIndex) != nullptr)
		{
			//only redraw if the selected layer is changing and the handle is valid
			m_SelectedLayerHandle = value;
			m_SelectedGroupHandle = (std::any_cast<Group*>(m_AllGroups[GroupIndex]))->Handle;

			FireLayerSelected(value);

			Redraw();
		}
	}

	int Legend::AddLayer(std::any newLayer, bool Visible, int TargetGroupHandle)
	{
		return AddLayer(newLayer, Visible, TargetGroupHandle, true);
	}

	int Legend::AddLayer(std::any newLayer, bool Visible, bool PlaceAboveCurrentlySelected)
	{
		int MapLayerHandle = AddLayer(newLayer, Visible);

		if (!PlaceAboveCurrentlySelected)
		{
			return MapLayerHandle;
		}

		if (getSelectedLayer() != -1 && PlaceAboveCurrentlySelected)
		{
			int addPos = 0;
			int addGrp = 0;
			addPos = getLayers()->PositionInGroup(getSelectedLayer()) + 1;
			addGrp = getLayers()->GroupOf(getSelectedLayer());
			getLayers()->MoveLayer(MapLayerHandle, addGrp, addPos);
			return MapLayerHandle;
		}

		return MapLayerHandle;
	}

	int Legend::AddLayer(std::any newLayer, bool Visible, int TargetGroupHandle, bool LegendVisible)
	{
		Group *grp = nullptr;

		if (m_Map == nullptr)
		{
			throw std::runtime_error("MapWinGIS.Map Object not yet set.  Set Map Property before adding layers");
		}

		m_Map->LockWindow(MapWinGIS::tkLockMode::lmLock);
		int MapLayerHandle = m_Map->AddLayer(newLayer, Visible);
		//newLayer = new Object();

		if (MapLayerHandle < 0)
		{
			m_Map->LockWindow(MapWinGIS::tkLockMode::lmUnlock);
			return MapLayerHandle;
		}

		if (m_AllGroups->Count == 0 || IsValidGroup(TargetGroupHandle) == false)
		{
			//we have to create or find a group to put this layer into
			if (m_AllGroups->Count == 0)
			{
				grp = CreateGroup(L"Data Layers", -1);
				m_GroupPositions[grp->getHandle()] = m_AllGroups->Count - 1;

				//Christian Degrassi 2010-02-25: This fixes issue 1622
				FireGroupAdded(grp->getHandle());
			}
			else
			{
				grp = std::any_cast<Group*>(m_AllGroups[m_AllGroups->Count - 1]);
			}
		}
		else
		{
			grp = std::any_cast<Group*>(m_AllGroups[std::any_cast<int>(m_GroupPositions[TargetGroupHandle])]);
		}

		Layer *lyr = CreateLayer(MapLayerHandle, newLayer);
		lyr->setHideFromLegend(!LegendVisible);

		grp->Layers->Add(lyr);
		grp->RecalcHeight();

		grp->UpdateGroupVisibility();

		// don't show preview for the large layer by default
		MapWinGIS::Shapefile *sf = (dynamic_cast<MapWinGIS::Shapefile*>(newLayer));


		if (LegendVisible)
		{
			m_SelectedGroupHandle = grp->getHandle();
			m_SelectedLayerHandle = MapLayerHandle;

			FireLayerSelected(MapLayerHandle);
		}

		m_Map->LockWindow(MapWinGIS::tkLockMode::lmUnlock);
		Redraw();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		FireLayerAdded(MapLayerHandle);

		return MapLayerHandle;
	}

	int Legend::AddLayer(std::any newLayer, bool Visible)
	{
		return AddLayer(newLayer, Visible, -1, true);
	}

	Layer *Legend::CreateLayer(int Handle, std::any newLayer)
	{
		Layer *lyr = new Layer(this);
		lyr->m_Handle = Handle;
		lyr->setType(GetLayerType(newLayer));
		if (lyr->getType() == eLayerType::Image)
		{
			lyr->HasTransparency = HasTransparency(newLayer);
		}
		return lyr;
	}

	System::Drawing::Bitmap *Legend::Snapshot()
	{
		return Snapshot(false, 200);
	}

	System::Drawing::Bitmap *Legend::Snapshot(int imgWidth)
	{
		return Snapshot(false, imgWidth);
	}

	System::Drawing::Bitmap *Legend::Snapshot(bool VisibleLayersOnly)
	{
		return Snapshot(VisibleLayersOnly, 200);
	}

	System::Drawing::Bitmap *Legend::Snapshot(bool VisibleLayersOnly, Font *useFont)
	{
		Font *o = m_Font;
		m_Font = useFont;
		Bitmap *b = Snapshot(VisibleLayersOnly, 200);
		m_Font = o;
		return b;
	}

	System::Drawing::Bitmap *Legend::Snapshot(bool VisibleLayersOnly, int imgWidth, Font *useFont)
	{
		Font *o = m_Font;
		m_Font = useFont;
		Bitmap *b = Snapshot(VisibleLayersOnly, imgWidth);
		m_Font = o;
		return b;
	}

	System::Drawing::Bitmap *Legend::Snapshot(bool VisibleLayersOnly, int imgWidth, Font *useFont, Color foreColor)
	{
		Color fore = this->getForeColor();
		this->setForeColor(foreColor);

		Font *o = m_Font;
		m_Font = useFont;

		Bitmap *b = nullptr;
		try
		{
			this->Lock();
			b = Snapshot(VisibleLayersOnly, imgWidth, useFont);

		}
//C# TO C++ CONVERTER TODO TASK: There is no native C++ equivalent to the exception 'finally' clause:
		finally
		{
			this->setForeColor(fore);
			m_Font = o;
			this->Unlock();
		}
		return b;
	}

	System::Drawing::Bitmap *Legend::Snapshot(bool VisibleLayersOnly, int imgWidth)
	{
		int imgHeight = 0; // = CalcTotalDrawHeight(true);
		Bitmap *bmp = nullptr; // = new Bitmap(imgWidth,imgHeight);
		Rectangle rect = Rectangle(0, 0, 0, 0);
		int GrpCount, i;
		Layer *lyr;
		int LyrHeight;

		bool expandedHeight = false;

		try
		{
			System::Drawing::Graphics *g;

			if (VisibleLayersOnly == true)
			{
				ArrayList *VisibleLayers = new ArrayList();

				//figure out how big the img needs to be in height
				for (i = m_LayerManager->getCount() - 1; i >= 0; i--)
				{
					lyr = m_LayerManager[i];
					if (lyr->getVisible() && !lyr->getHideFromLegend())
					{
						imgHeight += lyr->CalcHeight(expandedHeight) - 1;
						VisibleLayers->Add(lyr);
					}
				}

				imgHeight += Constants::ITEM_PAD;

				bmp = new Bitmap(imgWidth, imgHeight, this->CreateGraphics());
				g = Graphics::FromImage(bmp);
				g->Clear(this->getBackColor());

				if (VisibleLayers->Count > 0)
				{ //set up the boundaries for the first layer
					LyrHeight = (std::any_cast<Layer*>(VisibleLayers[0])).CalcHeight(expandedHeight);
					rect = Rectangle(2, 2, imgWidth - 4, LyrHeight - 1);
				}

				for (i = 0; i < VisibleLayers->Count; i++)
				{
					lyr = std::any_cast<Layer*>(VisibleLayers[i]);

					this->DrawLayer(g, lyr, rect, true);

					LyrHeight = lyr->CalcHeight(expandedHeight);

					rect.Y += LyrHeight - 1;
					rect.Height = LyrHeight;
				}
			}
			else
			{ //draw all layers
				GrpCount = m_GroupManager->getCount();
				Group *grp;
				int LyrCount;

				imgHeight = 0;

				//figure out how tall the image is going to need to be
				for (i = GrpCount - 1; i >= 0; i--)
				{
					grp = m_GroupManager[i];
					LyrCount = grp->Layers->Count;
					for (int j = LyrCount - 1; j >= 0; j--)
					{
						lyr = static_cast<Layer*>(grp->Layers[j]);
						if (!lyr->getHideFromLegend())
						{
							imgHeight += lyr->CalcHeight(expandedHeight) - 1;
						}
					}
				}

				imgHeight += Constants::ITEM_PAD;

				//create a new bitmap of the right size, then create a graphics object from the bitmap
				bmp = new Bitmap(imgWidth, imgHeight, this->CreateGraphics());
				g = Graphics::FromImage(bmp);
				g->Clear(this->getBackColor());

				rect = Rectangle(2, 2, imgWidth - 4, imgHeight - 1);

				//now draw the snapshot
				for (i = GrpCount - 1; i >= 0; i--)
				{
					grp = m_GroupManager[i];
					LyrCount = grp->Layers->Count;
					for (int j = LyrCount - 1; j >= 0; j--)
					{
						lyr = static_cast<Layer*>(grp->Layers[j]);
						if (!lyr->getHideFromLegend())
						{
							this->DrawLayer(g, lyr, rect, true);

							LyrHeight = lyr->CalcHeight(expandedHeight);

							rect.Y += LyrHeight - 1;
							rect.Height = LyrHeight;
						}
					}
				}
			}

			return bmp;
		}
		catch (const std::runtime_error &ex)
		{
			System::Diagnostics::Debug::Print(L"Error: Legend.Snaphot. " + ex.what());
			return nullptr;
		}
	}

	System::Drawing::Bitmap *Legend::LayerSnapshot(int LayerHandle)
	{
		return LayerSnapshot(LayerHandle, 200);
	}

	Bitmap *Legend::LayerSnapshot(int LayerHandle, int imgWidth)
	{
		if (getLayers()->IsValidHandle(LayerHandle) == false)
		{
			return nullptr;
		}

		Layer *lyr = getLayers()->ItemByHandle(LayerHandle);

		Bitmap *bmp;
		Graphics *g;
		int LyrHeight = lyr->CalcHeight(true);
		bmp = new Bitmap(imgWidth, LyrHeight);
		g = Graphics::FromImage(bmp);

		Rectangle rect = Rectangle(0, 0, imgWidth - 1, LyrHeight - 1);
		DrawLayer(g, lyr, rect, true);

		return bmp;
	}

	bool Legend::HasTransparency(std::any newLayer)
	{
		try
		{
			MapWinGIS::Image *img = dynamic_cast<MapWinGIS::Image*>(newLayer);
			if (img != nullptr)
			{
				if (img->UseTransparencyColor == true)
				{
					return true;
				}
			}
		}
		catch (const std::runtime_error &ex)
		{
			std::wstring str = ex.what();
		}

		return false;
	}

	eLayerType Legend::GetLayerType(std::any newLayer)
	{
		if (newLayer != nullptr)
		{
			if (dynamic_cast<MapWinGIS::Image*>(newLayer) != nullptr)
			{
				return eLayerType::Image;
			}
			else if (dynamic_cast<MapWinGIS::Shapefile*>(newLayer) != nullptr)
			{
				MapWinGIS::Shapefile *shpfile = std::any_cast<MapWinGIS::Shapefile*>(newLayer);
				if (shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_POINT || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_POINTM || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_POINTZ || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_MULTIPOINT || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_MULTIPOINTM || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_MULTIPOINTZ)
				{
					return eLayerType::PointShapefile;
				}
				else if (shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_POLYLINE || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_POLYLINEM || shpfile->ShapefileType == MapWinGIS::ShpfileType::SHP_POLYLINEZ)
				{
					return eLayerType::LineShapefile;
				}
				else
				{
					return eLayerType::PolygonShapefile;
				}
			}
		}
		return eLayerType::Invalid;
	}

	MapWinGIS::Map *Legend::getMap() const
	{
		return m_Map;
	}

	void Legend::setMap(MapWinGIS::Map *value)
	{
		m_Map = value;

		// adds tiles group; it should be added only after the refernce to the map is set
		if (this->tileGroup == nullptr && m_Map != nullptr)
		{
			tileGroup = new Group(this);
			tileGroup->setText(L"Tiles");
			Layer *l = this->CreateLayer(-1, nullptr);
			l->setType(eLayerType::Tiles);
			tileGroup->Layers->Add(l);
		}
	}

	bool Legend::IsValidGroup(int Handle)
	{
		if (Handle >= 0 && Handle < m_GroupPositions->Count)
		{
			if (std::any_cast<int>(m_GroupPositions[Handle]) >= 0)
			{
				return true;
			}
		}
		return false;
	}

	Layer *Legend::FindLayerByHandle(int Handle, int &GroupIndex, int &LayerIndex)
	{
		GroupIndex = -1;
		LayerIndex = -1;

		int GroupCount, ItemCount;
		GroupCount = m_AllGroups->Count;
		Group *grp;
		Layer *lyr;

		for (int i = 0; i < GroupCount; i++)
		{
			grp = std::any_cast<Group*>(m_AllGroups[i]);
			ItemCount = grp->Layers->Count;
			for (int j = 0; j < ItemCount; j++)
			{
				lyr = static_cast<Layer*>(grp->Layers[j]);
				if (lyr->getHandle() == Handle)
				{
					GroupIndex = i;
					LayerIndex = j;
					return lyr;
				}
			}
		}
		return nullptr;
	}

	Layer *Legend::FindLayerByHandle(int Handle)
	{
		int GroupIndex, LayerIndex;
		return FindLayerByHandle(Handle, GroupIndex, LayerIndex);
	}

	void Legend::DrawCheckBox(Graphics *DrawTool, int ItemTop, int ItemLeft, bool DrawCheck, bool DrawGrayBackground)
	{
		Image *icon;
		int index = 0;
		if (DrawCheck == true)
		{
			if (DrawGrayBackground == true)
			{
				index = cCheckedBoxGrayIcon;
			}
			else
			{
				index = cCheckedBoxIcon;
			}
		}
		else
		{
			if (DrawGrayBackground == true)
			{
				index = cUnCheckedBoxGrayIcon;
			}
			else
			{
				index = cUnCheckedBoxIcon;
			}
		}
		icon = Icons->Images[index];
		DrawPicture(DrawTool, ItemLeft, ItemTop, Constants::CHECK_BOX_SIZE, Constants::CHECK_BOX_SIZE, icon);
	}

	void Legend::DrawPicture(Graphics *DrawTool, int PicLeft, int PicTop, int PicWidth, int PicHeight, std::any picture)
	{
		if (picture == nullptr)
		{
			return;
		}

		System::Drawing::Drawing2D::SmoothingMode oldSM = DrawTool->SmoothingMode;
		DrawTool->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::HighQuality;

		Rectangle rect = Rectangle(PicLeft, PicTop, PicWidth, PicHeight);

		Icon *icon = nullptr;
		if (dynamic_cast<Icon*>(picture) != nullptr)
		{
			icon = std::any_cast<Icon*>(picture);
		}

		if (icon != nullptr)
		{
			DrawTool->DrawIcon(icon, rect);
		}
		else
		{
			//try casting it to an Image
			Image *img = nullptr;
			try
			{
				img = std::any_cast<Image*>(picture);
			}
			catch (const InvalidCastException &e1)
			{
			}

			if (img != nullptr)
			{
				DrawTool->DrawImage(img, rect);
			}
			else
			{
				MapWinGIS::Image *mwImg = nullptr;
				try
				{
					mwImg = std::any_cast<MapWinGIS::Image*>(picture);
				}
				catch (const InvalidCastException &e2)
				{
				}
				if (mwImg != nullptr)
				{
					try
					{
						img = System::Drawing::Image::FromHbitmap(std::any(mwImg->Picture->Handle));
						DrawTool->DrawImage(img, rect);
					}
					catch (const std::runtime_error &e3)
					{
					}
				}
				mwImg = nullptr;
			}
		}

		DrawTool->SmoothingMode = oldSM;
	}

	void Legend::DrawExpansionBox(Graphics *DrawTool, int ItemTop, int ItemLeft, bool Expanded)
	{
		int MidX, MidY;
		Rectangle rect;

		Pen *pen = new Pen(m_BoxLineColor, 1);

		rect = Rectangle(ItemLeft, ItemTop, Constants::EXPAND_BOX_SIZE, Constants::EXPAND_BOX_SIZE);

		//draw the border
		DrawBox(DrawTool, rect, m_BoxLineColor, Color::White);

		MidX = static_cast<int>(rect.Left + .5 * (rect.Width));
		MidY = static_cast<int>(rect.Top + .5 * (rect.Height));

		if (Expanded == false)
		{ //draw a + sign, indicating that there is more to be seen
			//draw the vertical part
			DrawTool->DrawLine(pen, MidX, ItemTop + 2, MidX, ItemTop + Constants::EXPAND_BOX_SIZE - 2);

			//draw the horizontal part
			DrawTool->DrawLine(pen, ItemLeft + 2, MidY, ItemLeft + Constants::EXPAND_BOX_SIZE - 2, MidY);
		}
		else
		{ //draw a - sign
			DrawTool->DrawLine(pen, ItemLeft + 2, MidY, ItemLeft + Constants::EXPAND_BOX_SIZE - 2, MidY);
		}
	}

	void Legend::Lock()
	{
		m_LockCount++;
	}

	void Legend::Unlock()
	{
		if (m_LockCount > 0)
		{
			m_LockCount--;
		}
		if (m_LockCount == 0)
		{
			Redraw();
		}
	}

	System::Drawing::Bitmap *Legend::SnapshotHQ(int LayerHandle, int Width, int Columns, const std::wstring &FontFamily, int MinFontSize, int MaxFontSize, bool UnderlineLayerTitles, bool BoldLayerTitles)
	{
		int CurLeft = 0, CurTop = 0;

		Layer *lyr = m_LayerManager->ItemByHandle(LayerHandle);
		Bitmap *b = new Bitmap(Width, 1000);

		// Establish the size of this image
		std::wstring TestString = m_Map->get_LayerName(lyr->getHandle()); // ...width estimate - start with layer name, move out to largest break caption
		std::any o = m_Map->GetColorScheme(lyr->getHandle());
		if (o != nullptr && dynamic_cast<MapWinGIS::GridColorScheme*>(o) != nullptr)
		{
			MapWinGIS::GridColorScheme *t = std::any_cast<MapWinGIS::GridColorScheme*>(o);
			for (int i = 0; i < t->NumBreaks; i++)
			{
				if (t->get_Break(i).Caption->Length > TestString.length())
				{
					TestString = t->get_Break(i).Caption;
				}
			}
		}
		else if (o != nullptr && dynamic_cast<MapWinGIS::ShapefileColorScheme*>(o) != nullptr)
		{
			MapWinGIS::ShapefileColorScheme *t = std::any_cast<MapWinGIS::ShapefileColorScheme*>(o);
			for (int i = 0; i < t->NumBreaks(); i++)
			{
				if (t->get_ColorBreak(i).Caption->Length > TestString.length())
				{
					TestString = t->get_ColorBreak(i).Caption;
				}
			}
		}

		Graphics *g = Graphics::FromImage(b);
		int currSize = MinFontSize;
		Font tempVar(FontFamily, currSize);
		SizeF estSize = g->MeasureString(StringHelper::toUpper(TestString), &tempVar);
		// Multicolumn sizing mode - font must fit in single column - if Cols > 1
		// If cols == 1, width/1 = width
		while (estSize.Width < ((Width / Columns) * .95)) // slight tolerance
		{
			if (currSize + 1 > MaxFontSize)
			{
				break;
			}
			currSize += 1;
			Font tempVar2(FontFamily, currSize);
			estSize = g->MeasureString(TestString, &tempVar2);
		}

		Font *f = new Font(FontFamily, currSize);
		int LineSpacing = static_cast<int>(estSize.Height * 0.25); // one quarter line height = spacing
		int boxSize = static_cast<int>(g->MeasureString(L"X", f).Width);

		// Recreate image with desired size
		int itemMultiplier = (std::max(1, lyr->ColorLegend->Count) / Columns);
		// Add in either the height of the breaks + spacig, or spacing + the one box for the color
		int newHeight = static_cast<int>(estSize.Height + (lyr->ColorLegend->Count > 1 ? (estSize.Height * 1.25 * (lyr->ColorLegend->Count)) : estSize.Height * 1.25));
		// Do we have multiple columns and enough legend items for it to matter?
		if (Columns > 1 && lyr->ColorLegend->Count > 1)
		{
			// Subtract off some height to account for multi column mode
			// Done with three temporary ints to make this more readible
			int MaxPerCol = static_cast<int>(std::ceil(static_cast<double>(lyr->ColorLegend->Count) / Columns));
			int SubtractPerExtraItem = static_cast<int>(estSize.Height * 1.25);
			int ExcessItemsPerCol = lyr->ColorLegend->Count - MaxPerCol;
			newHeight -= SubtractPerExtraItem * ExcessItemsPerCol;
		}
		estSize = SizeF(Width, newHeight);
		delete g;
		delete b;
		b = new Bitmap(static_cast<int>(estSize.Width), static_cast<int>(estSize.Height));
		g = Graphics::FromImage(b);

		// Layer Title
		Font tempVar3(f->FontFamily, f->Size, (BoldLayerTitles ? FontStyle::Bold : FontStyle::Regular) | (UnderlineLayerTitles ? FontStyle::Underline : FontStyle::Regular));
		g->DrawString(m_Map->get_LayerName(lyr->getHandle()), &tempVar3, Brushes::Black, CurLeft, CurTop);
		CurTop += static_cast<int>(g->MeasureString(m_Map->get_LayerName(lyr->getHandle()), f).Height) + LineSpacing;

		int ColumnCurTop = CurTop; // Layer name covers all columns of the legend
		int ItemsPerColumn = (lyr->ColorLegend->Count > 0 ? (static_cast<int>(std::floor((lyr->ColorLegend->Count / Columns) + 0.5))) : lyr->ColorLegend->Count);

		int LastColumnUsed = 1;

		// Draw a single symbol if there are no breaks
		if (lyr->ColorLegend->Count == 0)
		{
			DrawHQLayerSymbol(g, lyr, CurLeft + 4, CurTop, boxSize);
		}
		else
		{
			// Otherwise, draw the breaks into the columns
			long long NumBreaks = lyr->ColorLegend->Count;
			int CurrentColumn = 1;

			CurLeft = LineSpacing;

			for (int p = 0; p < NumBreaks; p++)
			{
				ColorInfo ci = static_cast<ColorInfo>(lyr->ColorLegend[p]);
				if (ci.IsTransparent == false)
				{
					if (lyr->getType() == eLayerType::Grid || lyr->getType() == eLayerType::Image)
					{
						DrawColorPatch(g, ci.StartColor, ci.EndColor, CurTop, CurLeft, boxSize, boxSize, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), false);
					}
					else
					{
						System::Drawing::Color sc = System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), ci.StartColor);
						System::Drawing::Color ec = System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), ci.EndColor);
						DrawColorPatch(g, sc, ec, CurTop, CurLeft, boxSize, boxSize, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), (m_Map->get_ShapeLayerLineWidth(lyr->getHandle()) != 0));
					}
				}
				else
				{
					DrawTransparentPatch(g, CurTop, CurLeft, boxSize, boxSize, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), (m_Map->get_ShapeLayerLineWidth(lyr->getHandle()) != 0));
				}

				// Old - Untrimmed to column width:
				// g.DrawString(ci.Caption, f, Brushes.Black, CurLeft + boxSize, CurTop);

				// New - Trimmed to column width:
				std::wstring ActualText = ci.Caption;
				while (g->MeasureString(ActualText, f).Width >= (Width / Columns) - LineSpacing - boxSize)
				{
					ActualText.erase(ActualText.length() - 1, 1);
				}
				g->DrawString(ActualText, f, Brushes::Black, CurLeft + boxSize, CurTop);

				LastColumnUsed = CurrentColumn;

				CurTop += boxSize + LineSpacing;
				if (p % ItemsPerColumn == 0 && p != 0) // Last one in this column
				{
					CurrentColumn += 1;
					CurTop = ColumnCurTop;
					CurLeft = ((Width / Columns) * (CurrentColumn - 1)) + LineSpacing;
				}
			}
		}

		delete g;

		if (LastColumnUsed < Columns)
		{
			// Image will be bigger than it needs to be. Shrink
			// it by columns - lastcolumnused
			System::Drawing::Bitmap *newB = new Bitmap(b->Width - ((Width / Columns) * (Columns - LastColumnUsed)), b->Height);
			Graphics *newG = Graphics::FromImage(newB);
			newG->DrawImageUnscaled(b, 1, 1);
			delete newG;
			return newB;
		}

		return b;
	}

	void Legend::DrawHQLayerSymbolBreaks(Graphics *g, int LayerHandle, int category, int CurTop, int CurLeft, int Width, int Height)
	{
		Layer *lyr = m_LayerManager->ItemByHandle(LayerHandle);
		ColorInfo ci = ColorInfo();
		if (lyr->ColorLegend->Count >= 1)
		{
			ci = static_cast<ColorInfo>(lyr->ColorLegend[category]);
		}
		else
		{
			ci.StartColor = globals::UintToColor(m_Map->get_ShapeLayerFillColor(lyr->getHandle()));
			ci.EndColor = globals::UintToColor(m_Map->get_ShapeLayerLineColor(lyr->getHandle()));
		}
		if (lyr->getType() == eLayerType::Grid || lyr->getType() == eLayerType::Image)
		{
			DrawColorPatch(g, ci.StartColor, ci.EndColor, CurTop, CurLeft, Width, Height, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), false);
		}
		else
		{
			System::Drawing::Color sc = System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), ci.StartColor);
			System::Drawing::Color ec = System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), ci.EndColor);
			DrawLayerSymbolHQ(g, lyr, CurLeft, CurTop, Width, sc, ec);
		}
	}

	void Legend::DrawHQLayerSymbol(Graphics *g, Layer *lyr, int Left, int Top, int Dimension)
	{
		//draw Layer Type symbol
		if (lyr->getIcon() == nullptr)
		{
			unsigned int Fill = 0, Line = 0;

			if (lyr->getType() == eLayerType::LineShapefile)
			{
				Fill = m_Map->get_ShapeLayerLineColor(lyr->getHandle());
			}
			else if (lyr->getType() == eLayerType::PointShapefile)
			{
				Fill = m_Map->get_ShapeLayerPointColor(lyr->getHandle());
			}
			else if (lyr->getType() == eLayerType::PolygonShapefile)
			{
				Fill = m_Map->get_ShapeLayerFillColor(lyr->getHandle());
				Line = m_Map->get_ShapeLayerLineColor(lyr->getHandle());
			}

			Color FillColor = globals::UintToColor(Fill);
			Color LineColor = globals::UintToColor(Line);
			DrawLayerSymbolHQ(g, lyr, Left, Top, Dimension, FillColor, LineColor);
		}
		else
		{
			DrawPicture(g, Left, Top, Dimension, Dimension, lyr->getIcon());
		}
	}

	void Legend::DrawLayerExt(Graphics *DrawTool, Layer *lyr, Rectangle bounds, bool IsSnapshot)
	{
	}

	void Legend::DrawLayer(Graphics *DrawTool, Layer *lyr, Rectangle bounds, bool IsSnapshot)
	{
		int CurLeft, CurTop, CurWidth, CurHeight;
		Rectangle rect;

		lyr->m_smallIconWasDrawn = false;
		lyr->Top = bounds.Top;
		lyr->Elements.clear();

		CurLeft = bounds.Left;
		CurTop = bounds.Top;
		CurWidth = bounds.Width - Constants::ITEM_RIGHT_PAD;
		CurHeight = lyr->getHeight();
		rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

		// ------------------------------------------------------
		//  drawing background (with selection if needed)
		// ------------------------------------------------------
		if (IsSnapshot == false)
		{
			CurLeft = bounds.Left;
			CurTop = bounds.Top;
			CurWidth = bounds.Width - Constants::ITEM_RIGHT_PAD;
			CurHeight = lyr->getHeight();
			rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

			if (lyr->getHandle() == m_SelectedLayerHandle && bounds.Width > 25)
			{
				// selects the title only
				if (m_Map->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology)
				{
					rect.Height = Constants::ITEM_HEIGHT;
				}
				else
				{
					rect.Height = CurHeight;
				}

				if (CurTop + rect.Height > 0 || CurTop < this->getClientRectangle().Height)
				{
					DrawBox(DrawTool, rect, m_BoxLineColor, m_SelectedColor);
				}
			}
		}
		else
		{
			CurLeft = bounds.Left;
			CurTop = bounds.Top;
			CurWidth = bounds.Width - 1;
			CurHeight = lyr->CalcHeight(true) - 1;
			rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

			DrawBox(DrawTool, rect, m_BoxLineColor, System::Drawing::Color::White);
			// MessageBox.Show("IsSnapshot");
		}

		// -------------------------------------------------------
		//  drawing checkbox
		// -------------------------------------------------------
		if (bounds.Width > 55 && IsSnapshot == false)
		{
			CurTop = bounds.Top + Constants::CHECK_TOP_PAD;
			CurLeft = bounds.Left + Constants::CHECK_LEFT_PAD;

			bool visible = true;
			if (m_Map->ShapeDrawingMethod != MapWinGIS::tkShapeDrawingMethod::dmNewSymbology)
			{
				visible = m_Map->get_LayerVisible(lyr->getHandle());
			}
			else
			{
				if (lyr->getUseDynamicVisibility())
				{
					visible = (m_Map->CurrentScale >= lyr->getMinVisibleScale()) && (m_Map->CurrentScale <= lyr->getMaxVisibleScale());
				}
				visible = visible && m_Map->get_LayerVisible(lyr->getHandle());
	#if defined(OCX_VERSION49)
				if (lyr->getType() == eLayerType::Tiles)
				{
					visible = m_Map->Tiles->Visible;
				}
	#endif
			}

			DrawCheckBox(DrawTool, CurTop, CurLeft, visible, lyr->getUseDynamicVisibility()); // draw a grey background if the layer is in dynamic visibility mode.
		}

		// ----------------------------------------------------------
		//    Drawing text
		// ----------------------------------------------------------
		SizeF textSize = SizeF(0.0f, 0.0f);
		if (bounds.Width > 60)
		{
			//draw text
	#if defined(OCX_VERSION49)
			std::wstring text = lyr->getType() == eLayerType::Tiles ? m_Map->Tiles.ProviderName : m_Map->get_LayerName(lyr->getHandle());
	#else
			std::wstring text = m_Map->get_LayerName(lyr->getHandle());
	#endif
			textSize = DrawTool->MeasureString(text, m_Font);

			if (IsSnapshot == true)
			{
				CurLeft = bounds.Left + Constants::CHECK_LEFT_PAD;
			}
			else
			{
				CurLeft = bounds.Left + Constants::TEXT_LEFT_PAD;
			}

			CurTop = bounds.Top + Constants::TEXT_TOP_PAD;
			//CurWidth = bounds.Width - CurLeft - Constants.TEXT_RIGHT_PAD;
			CurWidth = bounds.Width - Constants::TEXT_RIGHT_PAD - 27;
			CurHeight = Constants::TEXT_HEIGHT;

			rect = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);
			DrawText(DrawTool, text, rect, m_Font, this->getForeColor());

			LayerElement *el = new LayerElement(LayerElementType::Name, rect, text);
			lyr->Elements.push_back(el);
		}

		// -------------------------------------------------------------
		//    Drawing layer icon
		// -------------------------------------------------------------
		if (m_Map->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology)
		{
			if (bounds.Width > 60 && bounds.Right - CurLeft - 41 > textSize.Width) // -5 (offset)
			{
				int top = bounds.Top + Constants::ICON_TOP_PAD;
				int left = bounds.Right - 36;
				Image *icon;

				if (lyr->getIcon() != nullptr)
				{
					this->DrawPicture(DrawTool, left, CurTop, Constants::ICON_SIZE, Constants::ICON_SIZE, lyr->getIcon());
				}
				else if (lyr->getType() == eLayerType::Image)
				{
					icon = Icons->Images[cImageIcon];
					this->DrawPicture(DrawTool, left, top, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
				}
				else if (lyr->getType() == eLayerType::Grid)
				{
					icon = Icons->Images[cGridIcon];
					this->DrawPicture(DrawTool, left, top, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
				}
				else
				{
					// drawing shapefile symbology preview, but only in case the layer is collapsed
					if (!lyr->getExpanded())
					{
						lyr->m_smallIconWasDrawn = true;
						Rectangle iconBounds = Rectangle(left, top, Constants::ICON_SIZE, Constants::ICON_SIZE);

						// drawing category symbol
						std::any hdc = DrawTool->GetHdc();
						Color clr = (lyr->getHandle() == m_SelectedLayerHandle && bounds.Width > 25) ? m_SelectedColor : this->getBackColor();
						unsigned int backColor = static_cast<unsigned int>(ColorTranslator::ToOle(clr));

						MapWinGIS::Shapefile *sf = dynamic_cast<MapWinGIS::Shapefile*>(m_Map->get_GetObject(lyr->getHandle()));

						if (lyr->getType() == eLayerType::PointShapefile)
						{
							sf->DefaultDrawingOptions.DrawPoint(hdc, left, top, Constants::ICON_SIZE, Constants::ICON_SIZE, backColor);
						}
						else if (lyr->getType() == eLayerType::LineShapefile)
						{
							sf->DefaultDrawingOptions.DrawLine(hdc, left, top, Constants::ICON_SIZE - 1, Constants::ICON_SIZE - 1, false, Constants::ICON_SIZE, Constants::ICON_SIZE, backColor);
						}
						else if (lyr->getType() == eLayerType::PolygonShapefile)
						{
							sf->DefaultDrawingOptions.DrawRectangle(hdc, left, top, Constants::ICON_SIZE - 1, Constants::ICON_SIZE - 1, false, Constants::ICON_SIZE, Constants::ICON_SIZE, backColor);
						}

						DrawTool->ReleaseHdc(hdc);
					}
				}
			}

			if (bounds.Width > 60 && bounds.Right - CurLeft - 62 > textSize.Width)
			{
				MapWinGIS::Shapefile *sf = dynamic_cast<MapWinGIS::Shapefile*>(m_Map->get_GetObject(lyr->getHandle()));
				if (sf != nullptr)
				{
					int top = bounds.Top + Constants::ICON_TOP_PAD;
					int left = bounds.Right - 56;

					//Image icon = null;
					double scale = m_Map->CurrentScale;
					bool labelsVisible = sf->Labels->Count > 0 && sf->Labels->Visible && sf->Labels.Expression->Trim() != L"";
					labelsVisible &= scale >= sf->Labels.MinVisibleScale && scale <= sf->Labels.MaxVisibleScale;
					Image *icon = labelsVisible ? Icons->Images[cActiveLabelIcon] : Icons->Images[cDimmedLabelIcon];
					this->DrawPicture(DrawTool, left, top, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
				}
			}
		}
		else
		{
			if (bounds.Width > 60)
			{
				//draw Layer Type symbol
				if (lyr->getIcon() == nullptr)
				{
					unsigned int Fill = 0, Line = 0;

					if (lyr->getType() == eLayerType::LineShapefile)
					{
						Fill = m_Map->get_ShapeLayerLineColor(lyr->getHandle());
					}
					else if (lyr->getType() == eLayerType::PointShapefile)
					{
						Fill = m_Map->get_ShapeLayerPointColor(lyr->getHandle());
					}
					else if (lyr->getType() == eLayerType::PolygonShapefile)
					{
						Fill = m_Map->get_ShapeLayerFillColor(lyr->getHandle());
						Line = m_Map->get_ShapeLayerLineColor(lyr->getHandle());
					}

					CurTop = bounds.Top + Constants::ICON_TOP_PAD;
					CurLeft = bounds.Right - Constants::ICON_RIGHT_PAD;

					Color FillColor = globals::UintToColor(Fill);
					Color LineColor = globals::UintToColor(Line);
					DrawLayerSymbol(DrawTool, lyr->getType(), CurTop, CurLeft, FillColor, LineColor, lyr->getHandle());
				}
				else
				{
					CurTop = bounds.Top + Constants::ICON_TOP_PAD;
					CurLeft = bounds.Right - Constants::ICON_RIGHT_PAD;
					DrawPicture(DrawTool, CurLeft, CurTop, Constants::ICON_SIZE, Constants::ICON_SIZE, lyr->getIcon());
				}
			}
		}

		// -------------------------------------------------------------
		//    Drawing categories and expansion box for shapefiles
		// -------------------------------------------------------------
		if (m_Map->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology && (lyr->getType() == eLayerType::PointShapefile || lyr->getType() == eLayerType::LineShapefile || lyr->getType() == eLayerType::PolygonShapefile))
		{
			if (bounds.Width > 17 && IsSnapshot == false)
			{
				rect = Rectangle(bounds.Left, bounds.Top, bounds.Width - Constants::ITEM_RIGHT_PAD, bounds.Height);
				DrawExpansionBox(DrawTool, rect.Top + Constants::EXPAND_BOX_TOP_PAD, rect.Left + Constants::EXPAND_BOX_LEFT_PAD, lyr->getExpanded());
			}

			// drawing shapefile
			DrawShapefileCategories(DrawTool, lyr, bounds, IsSnapshot); // drawing of categories for the new symbology

			// drawing image
			//MapWinGIS.Image img = m_Map.get_GetObject(lyr.Handle) as MapWinGIS.Image;
		}
		else
		{
			// ----------------------------------------------------------
			//   Draw the expansion box and sub items (if they exist or if we're being forced)
			// ----------------------------------------------------------
			bool Handled = false;
			if (lyr->getExpanded() && lyr->ExpansionBoxCustomRenderFunction != nullptr)
			{
				lyr->ExpansionBoxCustomRenderFunction(lyr->getHandle(), Rectangle(bounds.Left + Constants::CHECK_LEFT_PAD, lyr->Top + Constants::ITEM_HEIGHT + Constants::EXPAND_BOX_TOP_PAD, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT - Constants::EXPAND_BOX_LEFT_PAD, bounds.Height - lyr->Top), DrawTool, Handled);
			}

			// Here, draw the + or - sign according to based on  layer.expanded property
			if (lyr->ExpansionBoxForceAllowed || lyr->ColorLegend->Count > 0 || (lyr->HatchingScheme != nullptr && lyr->HatchingScheme->NumHatches() > 0) || (lyr->PointImageScheme != nullptr && lyr->PointImageScheme->getNumberItems() > 0))
			{
				if (bounds.Width > 17 && IsSnapshot == false)
				{
					//SetRect(&LocalBounds, bounds.left + LIST_ITEM_INDENT,Top,bounds.right-ITEM_PAD,Top+lyr.Height);
					rect = Rectangle(bounds.Left, bounds.Top, bounds.Width - Constants::ITEM_RIGHT_PAD, bounds.Height);
					DrawExpansionBox(DrawTool, rect.Top + Constants::EXPAND_BOX_TOP_PAD, rect.Left + Constants::EXPAND_BOX_LEFT_PAD, lyr->getExpanded());
				}
			}

			// -------------------------------------------------------------
			//    Drawing old style legend
			// -------------------------------------------------------------
			int p = 0;
			if (!Handled && (lyr->ColorLegend->Count > 0 || lyr->getIcon() != nullptr || (lyr->PointImageScheme != nullptr && lyr->PointImageScheme->getNumberItems() > 0)))
			{
				if ((IsSnapshot == true || lyr->getExpanded() == true) && bounds.Width > 47)
				{
					//figure out if we can clip any of the breaks at the top
					if (bounds.Top + Constants::ITEM_HEIGHT < this->getClientRectangle().Top && IsSnapshot == false)
					{
						int Difference = this->getClientRectangle().Top - (bounds.Top + Constants::ITEM_HEIGHT);
						p = Difference / Constants::CS_ITEM_HEIGHT;
					}

					// Draw legends for point icon symbology
					if (lyr->PointImageScheme != nullptr && lyr->PointImageScheme->getNumberItems() > 0)
					{
						// Header Text
						if (lyr->PointImageFieldCaption != L"")
						{
							rect = Rectangle(bounds.Left + 7, bounds.Top + Constants::ITEM_HEIGHT + p * Constants::CS_ITEM_HEIGHT, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
							DrawText(DrawTool, lyr->PointImageFieldCaption, rect, m_Font, Color::Black);
						}

						rect = Rectangle(Constants::CS_PATCH_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT, rect.Width - Constants::CS_PATCH_LEFT_INDENT, lyr->CalcHeight(IsSnapshot));

						ArrayList *ItemNames = new ArrayList();
						ArrayList *ItemIndex = new ArrayList();
						for (auto de : lyr->PointImageScheme->getItems())
						{
							ItemNames->Add(de.Key);
							ItemIndex->Add(de.Value);
						}

						for (; p < lyr->PointImageScheme->getNumberItems(); p++)
						{
							int offset = p + (lyr->PointImageFieldCaption != L"" ? 1 : 0);
							std::any img = static_cast<MapWinGIS::Image*>(m_Map->get_UDPointImageListItem(lyr->m_Handle, static_cast<int>(ItemIndex[p])));

							DrawPicture(DrawTool, bounds.Left + Constants::CS_PATCH_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, 14, 14, img);
							rect = Rectangle(bounds.Left + Constants::CS_TEXT_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
							DrawText(DrawTool, std::any_cast<std::wstring>(ItemNames[p]), rect, m_Font, Color::Black);

							if (rect.Top >= this->getClientRectangle().Bottom && IsSnapshot == false)
							{
								break;
							}
						}
					}
					else // If there is color legend but not point icon symbolgies.
					{
						// Header Text
						if (lyr->ColorSchemeFieldCaption != L"")
						{
							rect = Rectangle(bounds.Left + 7, bounds.Top + Constants::ITEM_HEIGHT + p * Constants::CS_ITEM_HEIGHT, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);

							if (lyr->StippleSchemeFieldCaption != L"")
							{
								DrawText(DrawTool, L"Fill: " + lyr->ColorSchemeFieldCaption, rect, m_Font, Color::Black);
							}
							else
							{
								DrawText(DrawTool, lyr->ColorSchemeFieldCaption, rect, m_Font, Color::Black);
							}
						}
						rect = Rectangle(Constants::CS_PATCH_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT, rect.Width - Constants::CS_PATCH_LEFT_INDENT, lyr->CalcHeight(IsSnapshot));

						long long NumBreaks = lyr->ColorLegend->Count;

						for (; p < NumBreaks; p++)
						{
							int offset = p + (lyr->ColorSchemeFieldCaption != L"" ? 1 : 0);
							ColorInfo ci = static_cast<ColorInfo>(lyr->ColorLegend[p]);
							if (ci.IsTransparent == false)
							{
								if (lyr->getType() == eLayerType::Grid || lyr->getType() == eLayerType::Image)
								{
									DrawColorPatch(DrawTool, ci.StartColor, ci.EndColor, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Left + Constants::CS_PATCH_LEFT_INDENT, Constants::CS_PATCH_HEIGHT, Constants::CS_PATCH_WIDTH, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), true);
								}
								else
								{
									System::Drawing::Color sc = System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), ci.StartColor);
									System::Drawing::Color ec = System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), ci.EndColor);
									DrawColorPatch(DrawTool, sc, ec, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Left + Constants::CS_PATCH_LEFT_INDENT, Constants::CS_PATCH_HEIGHT, Constants::CS_PATCH_WIDTH, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), (m_Map->get_ShapeLayerLineWidth(lyr->getHandle()) != 0), lyr->getType());
								}
							}
							else
							{
								DrawTransparentPatch(DrawTool, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Left + Constants::CS_PATCH_LEFT_INDENT, Constants::CS_PATCH_HEIGHT, Constants::CS_PATCH_WIDTH, System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))), (m_Map->get_ShapeLayerLineWidth(lyr->getHandle()) != 0));
							}

							rect = Rectangle(bounds.Left + Constants::CS_TEXT_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
							DrawText(DrawTool, ci.Caption, rect, m_Font, Color::Black);

							if (rect.Top >= this->getClientRectangle().Bottom && IsSnapshot == false)
							{
								break;
							}
						}
					}
				}
			}

			if (!Handled && lyr->HatchingScheme != nullptr && lyr->HatchingScheme->NumHatches() > 0)
			{
				if ((IsSnapshot == true || lyr->getExpanded() == true) && bounds.Width > 47)
				{
					// Consider space for the caption above us
					int offset = p + (lyr->ColorSchemeFieldCaption != L"" ? 1 : 0);

					// Header Text
					if (lyr->StippleSchemeFieldCaption != L"")
					{
						rect = Rectangle(bounds.Left + 7, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);

						if (lyr->ColorSchemeFieldCaption != L"")
						{
							DrawText(DrawTool, L"Hatch: " + lyr->StippleSchemeFieldCaption, rect, m_Font, Color::Black);
						}
						else
						{
							DrawText(DrawTool, lyr->StippleSchemeFieldCaption, rect, m_Font, Color::Black);
						}
					}

					rect = Rectangle(Constants::CS_PATCH_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT, rect.Width - Constants::CS_PATCH_LEFT_INDENT, lyr->CalcHeight(IsSnapshot));
					long long NumBreaks = lyr->HatchingScheme->NumHatches();

					IDictionaryEnumerator *i = static_cast<IDictionaryEnumerator*>(lyr->HatchingScheme->GetHatchesEnumerator());
					while (i->MoveNext())
					{
						// Consider our caption plus the one above us
						offset = p + (lyr->ColorSchemeFieldCaption != L"" ? 1 : 0) + (lyr->StippleSchemeFieldCaption != L"" ? 1 : 0);

						Rectangle fillRect = Rectangle(bounds.Left + Constants::CS_PATCH_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, Constants::CS_PATCH_WIDTH, Constants::CS_PATCH_HEIGHT);
						Pen *pen = new Pen(System::Drawing::ColorTranslator::FromOle(static_cast<int>(m_Map->get_ShapeLayerLineColor(lyr->getHandle()))));

						//fill the rectangle with a gradient fill
						ShapefileFillStippleBreak *b = static_cast<ShapefileFillStippleBreak*>(i->Value);
						System::Drawing::Brush *brush;

						// 5/18/2010 DK - If brush color is close to white, it is invisible in legend
						// because the background color of the box is transparent (thus white).
						// Do something to prevent it.
						if (GetHatchStyle(b->Hatch) == System::Drawing::Drawing2D::HatchStyle::Max)
						{
							brush = new SolidBrush(Color::Transparent);
						}
						else
						{
							if (b->LineColor.GetBrightness() > 0.9)
							{
								brush = new System::Drawing::Drawing2D::HatchBrush(GetHatchStyle(b->Hatch), b->LineColor, Color::LightGray);
							}
							else
							{
								brush = new System::Drawing::Drawing2D::HatchBrush(GetHatchStyle(b->Hatch), b->LineColor, Color::Transparent);
							}
						}

						DrawTool->FillRectangle(brush, fillRect);
						DrawTool->DrawRectangle(pen, bounds.Left + Constants::CS_PATCH_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, Constants::CS_PATCH_WIDTH, Constants::CS_PATCH_HEIGHT);

						rect = Rectangle(bounds.Left + Constants::CS_TEXT_LEFT_INDENT, bounds.Top + Constants::ITEM_HEIGHT + offset * Constants::CS_ITEM_HEIGHT, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
						DrawText(DrawTool, b->Value, rect, m_Font, Color::Black);

						p++;

						if (rect.Top >= this->getClientRectangle().Bottom && IsSnapshot == false)
						{
							break;
						}
						i++;
					}
				}
			}
		}
	}

	void Legend::DrawShapefileCategories(Graphics *DrawTool, Layer *layer, Rectangle bounds, bool IsSnapshot)
	{
		if (layer->getType() != eLayerType::PointShapefile && layer->getType() != eLayerType::LineShapefile && layer->getType() != eLayerType::PolygonShapefile)
		{
			return;
		}

		if ((!layer->getExpanded()) || bounds.Width <= 47)
		{
			return;
		}

		MapWinGIS::Shapefile *sf = dynamic_cast<MapWinGIS::Shapefile*>(m_Map->get_GetObject(layer->getHandle()));

		int maxWidth = Constants::ICON_WIDTH;
		;
		if (layer->getType() == eLayerType::PointShapefile)
		{
			maxWidth = layer->get_MaxIconWidth(sf);
		}

		int top = bounds.Top + Constants::ITEM_HEIGHT + 2;

		// temp
		int val1;
		int height;
		val1 = (layer->get_CategoryHeight(sf->DefaultDrawingOptions) + 2); // default symbology

		//if (sf.Labels.Count == 0 || (!sf.Labels.Visible) || !this.ShowLabels)
		//{
		height = val1;
		//}
		//else
		//{
		//    string text = "Arizona";
		//    LabelStyle style = new LabelStyle(sf.Labels.Options);
		//    System.Drawing.Bitmap img = new System.Drawing.Bitmap(500, 200);
		//    Graphics g = Graphics.FromImage(img);
		//    Size size = style.MeasureString(g, text, 30);
		//    val2 = size.Height + 2;
		//    height = val1 > val2 ? val1 : val2;

		//    SmoothingMode oldMode = DrawTool.SmoothingMode;
		//    DrawTool.SmoothingMode = SmoothingMode.AntiAlias;

		//    int leftTemp = bounds.Left + Constants.TEXT_LEFT_PAD + maxWidth + 5;
		//    Rectangle textBounds = style.Draw(DrawTool, new Point(leftTemp, top), text, false, 30);

		//    DrawTool.SmoothingMode = oldMode;

		//    // storing rectangle
		//    LayerElement el = new LayerElement(LayerElementType.Label, textBounds, text);
		//    layer.Elements.Add(el);
		//}

		if (top + height > this->getClientRectangle().Top)
		{
			DrawShapefileCategory(DrawTool, sf->DefaultDrawingOptions, layer, bounds, top, L"", maxWidth, -1);
		}

		top += height;
		// end temp

		Rectangle rect = Rectangle();
		if (sf->Categories->Count > 0)
		{
			// categories caption
			std::wstring caption = sf->Categories->Caption;
			if (caption == L"")
			{
				caption = L"Categories";
			}
			int left = bounds.Left + Constants::TEXT_LEFT_PAD;
			if (!(top + Constants::TEXT_HEIGHT < 0))
			{
				rect = Rectangle(left, top, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
				DrawText(DrawTool, caption, rect, m_Font, this->getForeColor());
			}
			top += Constants::CS_ITEM_HEIGHT + 2;

			//figure out if we can clip any of the categories at the top
			int i = 0;
			MapWinGIS::ShapefileCategories *categories = sf->Categories;
			int numCategories = sf->Categories->Count;
			if (top < this->getClientRectangle().Top && IsSnapshot == false)
			{
				while (i < numCategories)
				{
					// for point categories height can be different
					top += layer->get_CategoryHeight(categories->get_Item(i).DrawingOptions);

					if (top < this->getClientRectangle().Top)
					{
						i++;
					}
					else
					{
						top -= layer->get_CategoryHeight(categories->get_Item(i).DrawingOptions); // this category should be drawn
						break;
					}
				}
			}

			// we shall draw symbology first and text second
			// symbology is drawn from ocx, so it's better to draw all categories at once
			// avoiding additional GetHDC calls
			std::any hdc = DrawTool->GetHdc();
			int topTemp = top;
			int startIndex = i;
			for (; i < categories->Count; i++)
			{
				MapWinGIS::ShapefileCategory *cat = categories->get_Item(i);
				MapWinGIS::ShapeDrawingOptions *options = cat->DrawingOptions;

				DrawShapefileCategorySymbology(DrawTool, options, layer, bounds, topTemp, maxWidth, i, hdc);

				topTemp += layer->get_CategoryHeight(options);
				if (topTemp >= this->getClientRectangle().Bottom && IsSnapshot == false) // stop drawing in case there are not visible
				{
					break;
				}
			}
			DrawTool->ReleaseHdc(hdc);

			// now when hdc is released, GDI+ can be used for the text
			i = startIndex;
			for (; i < categories->Count; i++)
			{
				MapWinGIS::ShapefileCategory *cat = categories->get_Item(i);
				MapWinGIS::ShapeDrawingOptions *options = cat->DrawingOptions;

				DrawShapefileCategoryText(DrawTool, options, layer, bounds, top, cat->Name, maxWidth, i);

				top += layer->get_CategoryHeight(options);
				if (top >= this->getClientRectangle().Bottom && IsSnapshot == false) // stop drawing in case there are not visible
				{
					break;
				}
			}
		}

		// charts
		if (sf->Charts->Count > 0 && sf->Charts.NumFields > 0 && sf->Charts->Visible)
		{
			// charts caption
			std::wstring caption = sf->Charts.Caption;
			if (caption == L"")
			{
				caption = L"Charts";
			}

			int left = bounds.Left + Constants::TEXT_LEFT_PAD;
			rect = Rectangle(left, top, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
			DrawText(DrawTool, caption, rect, m_Font, this->getForeColor());
			top += Constants::CS_ITEM_HEIGHT + 2;

			// storing bounds
			LayerElement *el = new LayerElement(LayerElementType::Charts, rect);
			layer->Elements.push_back(el);

			// preview
			std::any hdc = DrawTool->GetHdc();
			unsigned int backColor = static_cast<unsigned int>(ColorTranslator::ToOle(this->getBackColor()));

			left = bounds.Left + Constants::TEXT_LEFT_PAD;
			sf->Charts.DrawChart(hdc, left, top, true, backColor);
			top += sf->Charts.IconHeight + 2;
			DrawTool->ReleaseHdc(hdc);

			// storing bounds
			el = new LayerElement(LayerElementType::ChartField, rect);
			layer->Elements.push_back(el);

			// fields
			Color color = ColorTranslator::FromOle(static_cast<int>(sf->Charts.LineColor));
			Pen *pen = new Pen(color);

			for (int i = 0; i < sf->Charts.NumFields; i++)
			{
				rect = Rectangle(left, top, Constants::ICON_WIDTH, Constants::ICON_HEIGHT);
				color = ColorTranslator::FromOle(static_cast<int>(sf->Charts.get_Field(i).Color));
				SolidBrush *brush = new SolidBrush(color);
				DrawTool->FillRectangle(brush, rect);
				DrawTool->DrawRectangle(pen, rect);

				// storing bounds
				el = new LayerElement(LayerElementType::ChartField, rect, i);
				layer->Elements.push_back(el);

				rect = Rectangle(left + Constants::ICON_WIDTH + 5, top, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
				std::wstring name = sf->Charts.get_Field(i)->Name;
				DrawText(DrawTool, name, rect, m_Font, Color::Black);

				// storing bounds
				el = new LayerElement(LayerElementType::ChartFieldName, rect, name, i);
				layer->Elements.push_back(el);

				top += (Constants::CS_ITEM_HEIGHT + 2);
			}
		}
	}

	void Legend::DrawShapefileCategory(Graphics *DrawTool, MapWinGIS::ShapeDrawingOptions *options, LegendControl::Layer *layer, Rectangle bounds, int top, const std::wstring &name, int maxWidth, int index)
	{
		int categoryHeight = layer->get_CategoryHeight(options);
		int categoryWidth = layer->get_CategoryWidth(options);

		// drawing category symbol
		std::any hdc = DrawTool->GetHdc();
		unsigned int backColor = static_cast<unsigned int>(ColorTranslator::ToOle(this->getBackColor()));

		int left = bounds.Left + Constants::TEXT_LEFT_PAD;
		if (categoryWidth != Constants::ICON_WIDTH)
		{
			left -= ((categoryWidth - Constants::ICON_WIDTH) / 2);
		}

		if (layer->getType() == eLayerType::PointShapefile)
		{
			options->DrawPoint(hdc, left, top, categoryWidth + 1, categoryHeight + 1, backColor);
		}
		else if (layer->getType() == eLayerType::LineShapefile)
		{
			options->DrawLine(hdc, left, top, categoryWidth - 1, Constants::ICON_HEIGHT - 1, false, categoryWidth, categoryHeight, backColor);
		}
		else if (layer->getType() == eLayerType::PolygonShapefile)
		{
			options->DrawRectangle(hdc, left, top, categoryWidth - 1, Constants::ICON_HEIGHT - 1, false, categoryWidth, categoryHeight, backColor);
		}

		DrawTool->ReleaseHdc(hdc);

		if (categoryHeight > Constants::CS_ITEM_HEIGHT)
		{
			top += (categoryHeight - Constants::CS_ITEM_HEIGHT) / 2;
		}

		// drawing category name
		left = (bounds.Left + Constants::TEXT_LEFT_PAD + Constants::ICON_WIDTH / 2 + maxWidth / 2 + 5);

		Rectangle rect = Rectangle(left, top, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
		DrawText(DrawTool, name, rect, m_Font, Color::Black);
	}

	void Legend::DrawShapefileCategorySymbology(Graphics *DrawTool, MapWinGIS::ShapeDrawingOptions *options, LegendControl::Layer *layer, Rectangle bounds, int top, int maxWidth, int index, std::any hdc)
	{
		int categoryHeight = layer->get_CategoryHeight(options);
		int categoryWidth = layer->get_CategoryWidth(options);

		unsigned int backColor = static_cast<unsigned int>(ColorTranslator::ToOle(this->getBackColor()));

		int left = bounds.Left + Constants::TEXT_LEFT_PAD;
		if (categoryWidth != Constants::ICON_WIDTH)
		{
			left -= ((categoryWidth - Constants::ICON_WIDTH) / 2);
		}

		if (layer->getType() == eLayerType::PointShapefile)
		{
			options->DrawPoint(hdc, left, top, categoryWidth + 1, categoryHeight + 1, backColor);
		}
		else if (layer->getType() == eLayerType::LineShapefile)
		{
			options->DrawLine(hdc, left, top, categoryWidth - 1, Constants::ICON_HEIGHT - 1, false, categoryWidth, categoryHeight, backColor);
		}
		else if (layer->getType() == eLayerType::PolygonShapefile)
		{
			options->DrawRectangle(hdc, left, top, categoryWidth - 1, Constants::ICON_HEIGHT - 1, false, categoryWidth, categoryHeight, backColor);
		}

		if (categoryHeight > Constants::CS_ITEM_HEIGHT)
		{
			top += (categoryHeight - Constants::CS_ITEM_HEIGHT) / 2;
		}
	}

	void Legend::DrawShapefileCategoryText(Graphics *DrawTool, MapWinGIS::ShapeDrawingOptions *options, LegendControl::Layer *layer, Rectangle bounds, int top, const std::wstring &name, int maxWidth, int index)
	{
		int categoryHeight = layer->get_CategoryHeight(options);
		if (categoryHeight > Constants::CS_ITEM_HEIGHT)
		{
			top += (categoryHeight - Constants::CS_ITEM_HEIGHT) / 2;
		}

		// drawing category name
		int left = (bounds.Left + Constants::TEXT_LEFT_PAD + Constants::ICON_WIDTH / 2 + maxWidth / 2 + 5);

		Rectangle rect = Rectangle(left, top, bounds.Width - Constants::TEXT_RIGHT_PAD_NO_ICON - Constants::CS_TEXT_LEFT_INDENT, Constants::TEXT_HEIGHT);
		DrawText(DrawTool, name, rect, m_Font, this->getForeColor());
	}

	System::Drawing::Drawing2D::HatchStyle Legend::GetHatchStyle(MapWinGIS::tkFillStipple *stip)
	{
		switch (stip)
		{
			case MapWinGIS::tkFillStipple::fsDiagonalDownLeft:
				return System::Drawing::Drawing2D::HatchStyle::DarkDownwardDiagonal;
			case MapWinGIS::tkFillStipple::fsDiagonalDownRight:
				return System::Drawing::Drawing2D::HatchStyle::DarkUpwardDiagonal;
			case MapWinGIS::tkFillStipple::fsHorizontalBars:
				return System::Drawing::Drawing2D::HatchStyle::DarkHorizontal;
			case MapWinGIS::tkFillStipple::fsPolkaDot:
				return System::Drawing::Drawing2D::HatchStyle::OutlinedDiamond;
			case MapWinGIS::tkFillStipple::fsVerticalBars:
				return System::Drawing::Drawing2D::HatchStyle::DarkVertical;
			default:
				return System::Drawing::Drawing2D::HatchStyle::Max;
		}
	}

	void Legend::DrawLayerSymbolNew(Graphics *DrawTool, Layer *layer, int TopPos, int LeftPos)
	{
		System::Drawing::Drawing2D::SmoothingMode OldSmoothingMode;
		OldSmoothingMode = DrawTool->SmoothingMode;

		try
		{
			DrawTool->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			Image *icon;

			switch (layer->getType())
			{
				case eLayerType::Grid:
					icon = Icons->Images[cGridIcon];
					DrawPicture(DrawTool, LeftPos, TopPos, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
					break;
				case eLayerType::Image:
					icon = Icons->Images[cImageIcon];
					DrawPicture(DrawTool, LeftPos, TopPos, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
					break;
				default:
					MapWinGIS::Shapefile *sf = dynamic_cast<MapWinGIS::Shapefile*>(m_Map->get_GetObject(layer->getHandle()));
					if (sf == nullptr)
					{
						MessageBox::Show(L"Error: shapefile not set");
						return;
					}

					std::any hdc = DrawTool->GetHdc();

					unsigned int backColor = static_cast<unsigned int>(ColorTranslator::ToOle(this->getBackColor()));

					if (layer->getType() == eLayerType::PointShapefile)
					{
						sf->DefaultDrawingOptions.DrawPoint(hdc, LeftPos, TopPos, Constants::ICON_WIDTH, Constants::ICON_HEIGHT, backColor);
					}
					else if (layer->getType() == eLayerType::LineShapefile)
					{
						sf->DefaultDrawingOptions.DrawLine(hdc, LeftPos, TopPos, Constants::ICON_WIDTH - 1, Constants::ICON_SIZE - 1, false, Constants::ICON_WIDTH, Constants::ICON_HEIGHT, backColor);
					}
					else if (layer->getType() == eLayerType::PolygonShapefile)
					{
						sf->DefaultDrawingOptions.DrawRectangle(hdc, LeftPos, TopPos, Constants::ICON_WIDTH - 1, Constants::ICON_SIZE - 1, false, Constants::ICON_WIDTH, Constants::ICON_HEIGHT, backColor);
					}

					DrawTool->ReleaseHdc(hdc);
					break;
			}
		}
		catch (const std::runtime_error &ex)
		{
			std::wstring temp = ex.what();
		}

		DrawTool->SmoothingMode = OldSmoothingMode;
	}

	void Legend::DrawLayerSymbol(Graphics *DrawTool, eLayerType LayerType, int TopPos, int LeftPos, Color FillColor, Color OutlineColor, int LayerHandle)
	{
		System::Drawing::Drawing2D::SmoothingMode OldSmoothingMode;
		OldSmoothingMode = DrawTool->SmoothingMode;

		try
		{
			DrawTool->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			Image *icon;
			Pen *pen;

			switch (LayerType)
			{
				case eLayerType::Grid:
					icon = Icons->Images[cGridIcon];
					DrawPicture(DrawTool, LeftPos, TopPos, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
					break;
				case eLayerType::Image:
					icon = Icons->Images[cImageIcon];
					DrawPicture(DrawTool, LeftPos, TopPos, Constants::ICON_SIZE, Constants::ICON_SIZE, icon);
					break;
				case eLayerType::LineShapefile:
					pen = new Pen(FillColor, 2);

					OldSmoothingMode = DrawTool->SmoothingMode;
					DrawTool->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

					DrawTool->DrawLine(pen, LeftPos, TopPos + 8, LeftPos + 4, TopPos + 3);
					DrawTool->DrawLine(pen, LeftPos + 4, TopPos + 3, LeftPos + 9, TopPos + 10);
					DrawTool->DrawLine(pen, LeftPos + 9, TopPos + 10, LeftPos + 13, TopPos + 4);

					DrawTool->SmoothingMode = OldSmoothingMode;

					break;
				case eLayerType::PointShapefile:
				{
					pen = new Pen(FillColor);

					float offset;
					MapWinGIS::tkPointType *pntType;
					pntType = m_Map->get_ShapeLayerPointType(LayerHandle);
					std::vector<Point> pnts;

					switch (pntType)
					{
						case MapWinGIS::tkPointType::ptCircle:
							offset = static_cast<float>(.2 * Constants::ICON_SIZE);
							DrawTool->FillEllipse(pen->Brush, static_cast<float>(LeftPos) + offset, TopPos + offset, 7, 7);
							break;
						case MapWinGIS::tkPointType::ptDiamond:
							offset = static_cast<float>(.5 * Constants::ICON_SIZE);
							pnts = std::vector<Point>(4);

							//top
							pnts[0] = Point(static_cast<int>(LeftPos + offset), TopPos + 2);
							//left
							pnts[1] = Point(LeftPos + 2, static_cast<int>(TopPos + offset));
							//bottom
							pnts[2] = Point(static_cast<int>(LeftPos + offset), TopPos + Constants::ICON_SIZE - 3);
							//right
							pnts[3] = Point(LeftPos + Constants::ICON_SIZE - 3, static_cast<int>(TopPos + offset));

							DrawTool->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptSquare:
							offset = static_cast<float>(.25 * Constants::ICON_SIZE);
							DrawTool->FillRectangle(pen->Brush, static_cast<int>(LeftPos + offset), static_cast<int>(TopPos + offset), 6, 6);
							break;
						case MapWinGIS::tkPointType::ptTriangleDown:
							offset = static_cast<float>(.5 * Constants::ICON_SIZE);
							pnts = std::vector<Point>(3);

							//bottom middle
							pnts[0] = Point(static_cast<int>(LeftPos + offset), TopPos + Constants::ICON_SIZE - 3);
							//top right
							pnts[1] = Point(LeftPos + Constants::ICON_SIZE - 3, TopPos + 3);
							//top left
							pnts[2] = Point(static_cast<int>(LeftPos + 3), TopPos + 3);

							DrawTool->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptTriangleLeft:
							offset = static_cast<float>(.5 * Constants::ICON_SIZE);
							pnts = std::vector<Point>(3);

							//left middle
							pnts[0] = Point(LeftPos + 3, static_cast<int>(TopPos + offset));
							//top right
							pnts[1] = Point(LeftPos + Constants::ICON_SIZE - 3, TopPos + 3);
							//bottom right
							pnts[2] = Point(LeftPos + Constants::ICON_SIZE - 3, TopPos + Constants::ICON_SIZE - 3);

							DrawTool->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptTriangleRight:
							offset = static_cast<float>(.5 * Constants::ICON_SIZE);
							pnts = std::vector<Point>(3);

							//right middle
							pnts[0] = Point(LeftPos + Constants::ICON_SIZE - 3, static_cast<int>(TopPos + offset));
							//top left
							pnts[1] = Point(LeftPos + 3, TopPos + 3);
							//bottom left
							pnts[2] = Point(LeftPos + 3, TopPos + Constants::ICON_SIZE - 3);

							DrawTool->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptTriangleUp:
							offset = static_cast<float>(.5 * Constants::ICON_SIZE);
							pnts = std::vector<Point>(3);

							//top middle
							pnts[0] = Point(static_cast<int>(LeftPos + offset), TopPos + 3);
							//bottom right
							pnts[1] = Point(LeftPos + Constants::ICON_SIZE - 3, TopPos + Constants::ICON_SIZE - 3);
							//bottom left
							pnts[2] = Point(static_cast<int>(LeftPos + 3), TopPos + Constants::ICON_SIZE - 3);

							DrawTool->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptUserDefined:
						{
							std::any img = m_Map->get_UDPointType(LayerHandle);
							DrawPicture(DrawTool, LeftPos, TopPos, Constants::ICON_SIZE, Constants::ICON_SIZE, img);
							img = nullptr;
							break;
						}
					}
					break;
				}
				case eLayerType::PolygonShapefile:
				{
					bool DrawFill = m_Map->get_ShapeLayerDrawFill(LayerHandle);
					MapWinGIS::tkFillStipple *fillStyle = m_Map->get_ShapeLayerFillStipple(LayerHandle);

					Pen *FillPen;
					Pen *OutlinePen = new Pen(OutlineColor, 2);

					Rectangle rect = Rectangle(LeftPos + 1, TopPos + 1, Constants::ICON_SIZE - 2, Constants::ICON_SIZE - 2);

					if (DrawFill == true)
					{
						switch (fillStyle)
						{
							case MapWinGIS::tkFillStipple::fsNone:
								// Chris Michaelis 7/5/2007 - Changed this coloring to take into account transparency "paleness"
								FillPen = new Pen(System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(LayerHandle) * 255), FillColor));
								break;
							case MapWinGIS::tkFillStipple::fsDiagonalDownLeft:
								System::Drawing::Drawing2D::HatchBrush tempVar(System::Drawing::Drawing2D::HatchStyle::LightUpwardDiagonal, Color::Black, Color::White);
								FillPen = new Pen(&tempVar);
								break;
							case MapWinGIS::tkFillStipple::fsDiagonalDownRight:
								System::Drawing::Drawing2D::HatchBrush tempVar2(System::Drawing::Drawing2D::HatchStyle::LightDownwardDiagonal, Color::Black, Color::White);
								FillPen = new Pen(&tempVar2);
								break;
							case MapWinGIS::tkFillStipple::fsHorizontalBars:
								System::Drawing::Drawing2D::HatchBrush tempVar3(System::Drawing::Drawing2D::HatchStyle::LightHorizontal, Color::Black, Color::White);
								FillPen = new Pen(&tempVar3);
								break;
							case MapWinGIS::tkFillStipple::fsPolkaDot:
								System::Drawing::Drawing2D::HatchBrush tempVar4(System::Drawing::Drawing2D::HatchStyle::SmallCheckerBoard, Color::Black, Color::White);
								FillPen = new Pen(&tempVar4);
								break;
							case MapWinGIS::tkFillStipple::fsVerticalBars:
								System::Drawing::Drawing2D::HatchBrush tempVar5(System::Drawing::Drawing2D::HatchStyle::LightVertical, Color::Black, Color::White);
								FillPen = new Pen(&tempVar5);
								break;
							default:
								// Chris Michaelis 7/5/2007 - Changed this coloring to take into account transparency "paleness"
								FillPen = new Pen(System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(LayerHandle) * 255), FillColor));
								break;
						}

						DrawTool->FillRectangle(FillPen->Brush, rect);
					}
					else
					{
						//							Color HatchColor;
						//							globals.GetHSL(FillColor,out hue, out sat, out lum);
						//
						//							if(lum >= .75)
						//								HatchColor = globals.HSLtoColor(0f,0f,lum -.5f);
						//							else if (lum >= .5)
						//								HatchColor = globals.HSLtoColor(0f,0f,lum -.25f);
						//							else if (lum >= .25)
						//								HatchColor = globals.HSLtoColor(0f,0f,lum +.25f);
						//							else
						//								HatchColor = globals.HSLtoColor(0f,0f,lum +.5f);
						//
						//                          FillPen = new Pen(new System.Drawing.Drawing2D.HatchBrush(System.Drawing.Drawing2D.HatchStyle.LightUpwardDiagonal,HatchColor,FillColor));
						//							DrawTool.FillRectangle(FillPen.Brush,rect);
					}

					if (m_Map->get_ShapeLayerLineWidth(LayerHandle) > 0)
					{
						DrawTool->DrawRectangle(OutlinePen, rect);
					}

					break;
				}
			}
		}
		catch (const std::runtime_error &ex)
		{
			std::wstring temp = ex.what();
		}

		DrawTool->SmoothingMode = OldSmoothingMode;
	}

	void Legend::DrawLayerSymbolHQ(Graphics *g, Layer *lyr, int Left, int Top, int Dimension, Color FillColor, Color OutlineColor)
	{
		System::Drawing::Drawing2D::SmoothingMode OldSmoothingMode;
		OldSmoothingMode = g->SmoothingMode;

		try
		{
			g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;
			Image *icon;
			Pen *pen;

			switch (lyr->getType())
			{
				case eLayerType::Grid:
					icon = Icons->Images[cGridIcon];
					DrawPicture(g, Left, Top, Dimension, Dimension, icon);
					break;
				case eLayerType::Image:
					icon = Icons->Images[cImageIcon];
					DrawPicture(g, Left, Top, Dimension, Dimension, icon);
					break;
				case eLayerType::LineShapefile:
					pen = new Pen(FillColor, 2);

					OldSmoothingMode = g->SmoothingMode;
					g->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

					g->DrawLine(pen, Left, Top + (Dimension / 2), Left + (Dimension / 3), Top);
					g->DrawLine(pen, Left + (Dimension / 3), Top, static_cast<int>(Left + (Dimension * (2.0 / 3.0))), Top + Dimension);
					g->DrawLine(pen, static_cast<int>(Left + (Dimension * (2.0 / 3.0))), Top + Dimension, Left + Dimension, Top + (Dimension / 2));

					g->SmoothingMode = OldSmoothingMode;

					break;
				case eLayerType::PointShapefile:
				{
					pen = new Pen(FillColor);

					float offset;
					MapWinGIS::tkPointType *pntType;
					pntType = m_Map->get_ShapeLayerPointType(lyr->getHandle());
					std::vector<Point> pnts;

					switch (pntType)
					{
						case MapWinGIS::tkPointType::ptCircle:
							g->FillEllipse(pen->Brush, Left, Top, Dimension, Dimension);
							break;

						case MapWinGIS::tkPointType::ptDiamond:
							pnts = std::vector<Point>(4);

							//top
							pnts[0] = Point(Left, Top + (Dimension / 2));
							//left
							pnts[1] = Point(Left + (Dimension / 2), Top + Dimension);
							//bottom
							pnts[2] = Point(Left + Dimension, Top + (Dimension / 2));
							//right
							pnts[3] = Point(Left + (Dimension / 2), Top);

							g->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptSquare:
							g->FillRectangle(pen->Brush, Left, Top, Left + Dimension, Top + Dimension);
							break;
						case MapWinGIS::tkPointType::ptTriangleDown:
							offset = static_cast<float>(.5 * Constants::ICON_SIZE);
							pnts = std::vector<Point>(3);

							pnts[0] = Point(Left, Top);
							pnts[1] = Point(Left + (Dimension / 2), Top + Dimension);
							pnts[2] = Point(Left + Dimension, Top);

							g->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptTriangleLeft:
							pnts = std::vector<Point>(3);

							pnts[0] = Point(Left + Dimension, Top);
							pnts[1] = Point(Left, Top + (Dimension / 2));
							pnts[2] = Point(Left + Dimension, Top + Dimension);

							g->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptTriangleRight:
							pnts = std::vector<Point>(3);

							pnts[0] = Point(Left, Top);
							pnts[1] = Point(Left + Dimension, Top + (Dimension / 2));
							pnts[2] = Point(Left, Top + Dimension);

							g->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptTriangleUp:
							pnts = std::vector<Point>(3);

							pnts[0] = Point(Left, Top + Dimension);
							pnts[1] = Point(Left + (Dimension / 2), Top);
							pnts[2] = Point(Left + Dimension, Top + Dimension);

							g->FillPolygon(pen->Brush, pnts);
							pnts.clear();
							break;
						case MapWinGIS::tkPointType::ptUserDefined:
						{
							std::any img = m_Map->get_UDPointType(lyr->getHandle());
							DrawPicture(g, Left, Top, Dimension, Dimension, img);
							img = nullptr;
							break;
						}
					}
					break;
				}
				case eLayerType::PolygonShapefile:
				{
					bool DrawFill = m_Map->get_ShapeLayerDrawFill(lyr->getHandle());
					MapWinGIS::tkFillStipple *fillStyle = m_Map->get_ShapeLayerFillStipple(lyr->getHandle());

					Pen *FillPen;
					Pen *OutlinePen = new Pen(OutlineColor, 2);
					Rectangle rect = Rectangle(Left, Top, Dimension, Dimension);

					if (DrawFill == true)
					{
						switch (fillStyle)
						{
							case MapWinGIS::tkFillStipple::fsNone:
								FillPen = new Pen(System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), FillColor));
								break;
							case MapWinGIS::tkFillStipple::fsDiagonalDownLeft:
								System::Drawing::Drawing2D::HatchBrush tempVar(System::Drawing::Drawing2D::HatchStyle::LightUpwardDiagonal, Color::Black, Color::White);
								FillPen = new Pen(&tempVar);
								break;
							case MapWinGIS::tkFillStipple::fsDiagonalDownRight:
								System::Drawing::Drawing2D::HatchBrush tempVar2(System::Drawing::Drawing2D::HatchStyle::LightDownwardDiagonal, Color::Black, Color::White);
								FillPen = new Pen(&tempVar2);
								break;
							case MapWinGIS::tkFillStipple::fsHorizontalBars:
								System::Drawing::Drawing2D::HatchBrush tempVar3(System::Drawing::Drawing2D::HatchStyle::LightHorizontal, Color::Black, Color::White);
								FillPen = new Pen(&tempVar3);
								break;
							case MapWinGIS::tkFillStipple::fsPolkaDot:
								System::Drawing::Drawing2D::HatchBrush tempVar4(System::Drawing::Drawing2D::HatchStyle::SmallCheckerBoard, Color::Black, Color::White);
								FillPen = new Pen(&tempVar4);
								break;
							case MapWinGIS::tkFillStipple::fsVerticalBars:
								System::Drawing::Drawing2D::HatchBrush tempVar5(System::Drawing::Drawing2D::HatchStyle::LightVertical, Color::Black, Color::White);
								FillPen = new Pen(&tempVar5);
								break;
							default:
								// Chris Michaelis 7/5/2007 - Changed this coloring to take into account transparency "paleness"
								FillPen = new Pen(System::Drawing::Color::FromArgb(static_cast<int>(m_Map->get_ShapeLayerFillTransparency(lyr->getHandle()) * 255), FillColor));
								break;
						}

						g->FillRectangle(FillPen->Brush, rect);
					}

					if (m_Map->get_ShapeLayerLineWidth(lyr->getHandle()) > 0)
					{
						g->DrawRectangle(OutlinePen, rect);
					}

					break;
				}
			}
		}
		catch (const std::runtime_error &ex)
		{
			std::wstring temp = ex.what();
		}

		g->SmoothingMode = OldSmoothingMode;
	}

	void Legend::OnResize(System::EventArgs *e)
	{
		if (this->getWidth() > 0 && this->getHeight() > 0)
		{
			m_BackBuffer = new Bitmap(this->getWidth(), this->getHeight());
			m_Draw = Graphics::FromImage(m_BackBuffer);
			vScrollBar->Top = 0;
			vScrollBar->Height = this->getHeight();
			vScrollBar->Left = this->getWidth() - vScrollBar->Width;
		}
		this->Invalidate();
	}

	Group *Legend::FindClickedGroup(Point point, bool &InCheckbox, bool &InExpandbox)
	{
		//finds the group that was clicked, i.e. heading of group, not subitems
		InExpandbox = false;
		InCheckbox = false;

		int GroupCount = m_AllGroups->Count;
		Group *grp = nullptr;

		int CurLeft = 0, CurTop = 0, CurWidth = 0, CurHeight = 0;
		Rectangle bounds;

		GroupCount = m_AllGroups->Count;

		for (int i = 0; i <= GroupCount; i++)
		{
			grp = (i == GroupCount) ? this->tileGroup : std::any_cast<Group*>(m_AllGroups[i]);
			if (grp == nullptr)
			{
				continue;
			}

			//set group header bounds
			CurLeft = Constants::GRP_INDENT;
			CurWidth = this->getWidth() - Constants::GRP_INDENT - Constants::ITEM_RIGHT_PAD;
			CurTop = grp->Top;
			CurHeight = Constants::ITEM_HEIGHT;
			bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

			if (bounds.Contains(point) == true)
			{
				//we are in the group heading
				//now check to see if the click was in the expansion box
				//+- a little to make the hot spot a little more precise
				CurLeft = Constants::GRP_INDENT + Constants::EXPAND_BOX_LEFT_PAD + 1;
				CurWidth = Constants::EXPAND_BOX_SIZE - 1;
				CurTop = grp->Top + Constants::EXPAND_BOX_TOP_PAD + 1;
				CurHeight = Constants::EXPAND_BOX_SIZE - 1;
				bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

				if (bounds.Contains(point) == true)
				{
					//we are in the bounds for the expansion box
					//but only if there is an expansion box visible
					if (static_cast<int>(grp->Layers->Count) > 0)
					{
						InExpandbox = true;
					}
				}
				else
				{
					//now check to see if in the check box
					CurLeft = Constants::GRP_INDENT + Constants::CHECK_LEFT_PAD + 1;
					CurWidth = Constants::CHECK_BOX_SIZE - 1;
					CurTop = grp->Top + Constants::CHECK_TOP_PAD + 1;
					CurHeight = Constants::CHECK_BOX_SIZE - 1;
					bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);
					if (bounds.Contains(point) == true)
					{
						InCheckbox = true;
					}
				}
				return grp;
			}
		}
		return nullptr; //if we get to this point, no group item found
	}

	Layer *Legend::FindClickedLayer(Point point, bool &InCheckBox, bool &InExpansionBox)
	{
		ClickedElement *element = new ClickedElement();
		Layer *lyr = FindClickedLayer(point, element);
		InCheckBox = element->CheckBox;
		InExpansionBox = element->ExpansionBox;
		return lyr;
	}

	Layer *Legend::FindClickedLayer(Point point, ClickedElement *&Element)
	{
		int GroupCount = m_AllGroups->Count;
		int LayerCount;

		Element->Nullify();

		Layer *lyr = nullptr;
		Group *grp = nullptr;

		int CurLeft, CurTop, CurWidth, CurHeight;
		CurLeft = CurTop = CurWidth = CurHeight = 0;
		Rectangle bounds;

		for (int i = 0; i <= GroupCount; i++)
		{
			grp = i == GroupCount ? this->tileGroup : std::any_cast<Group*>(m_AllGroups[i]);
			if (grp == nullptr || grp->getExpanded() == false)
			{
				continue;
			}

			LayerCount = grp->Layers->Count;

			for (int j = 0; j < LayerCount; j++)
			{
				lyr = static_cast<Layer*>(grp->Layers[j]);

				//see if we are inside the current Layer
				CurLeft = Constants::LIST_ITEM_INDENT;
				CurTop = lyr->Top;
				CurWidth = this->getWidth() - CurLeft - Constants::ITEM_RIGHT_PAD;
				CurHeight = lyr->getHeight();
				bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

				if (bounds.Contains(point))
				{
					//we are inside the Layer boundaries,
					//but we need to narrow down the search
					Element->GroupIndex = i;

					//check to see if in the check box
					CurLeft = Constants::LIST_ITEM_INDENT + Constants::CHECK_LEFT_PAD + 1;
					CurTop = lyr->Top + Constants::CHECK_TOP_PAD + 1;
					CurWidth = Constants::CHECK_BOX_SIZE - 1;
					CurHeight = Constants::CHECK_BOX_SIZE - 1;
					bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

					if (bounds.Contains(point))
					{
						//we are in the check box
						Element->CheckBox = true;
						return lyr;
					}
					else
					{
						//check to see if we are in the expansion box for this item
						CurLeft = Constants::LIST_ITEM_INDENT + Constants::EXPAND_BOX_LEFT_PAD + 1;
						CurTop = lyr->Top + Constants::EXPAND_BOX_TOP_PAD + 1;
						CurWidth = Constants::EXPAND_BOX_SIZE;
						CurHeight = Constants::EXPAND_BOX_SIZE;
						bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

						if (m_Map->ShapeDrawingMethod != MapWinGIS::tkShapeDrawingMethod::dmNewSymbology || (lyr->getType() == eLayerType::Image || lyr->getType() == eLayerType::Grid || lyr->getType() == eLayerType::Tiles))
						{
							if (bounds.Contains(point) == true && (lyr->ColorLegend->Count > 0 || lyr->ExpansionBoxForceAllowed || (lyr->HatchingScheme != nullptr && lyr->HatchingScheme->NumHatches() > 0) || (lyr->PointImageScheme != nullptr && lyr->PointImageScheme->getNumberItems() > 0)))
							{
								//We are in the Expansion box
								Element->ExpansionBox = true;
								return lyr;
							}
							else
							{
								//we aren't in the checkbox or the expansion box
								return lyr;
							}
						}
						else if (m_Map->ShapeDrawingMethod == MapWinGIS::tkShapeDrawingMethod::dmNewSymbology)
						{

							if (bounds.Contains(point))
							{
								//We are in the Expansion box
								Element->ExpansionBox = true;
								return lyr;
							}
							else
							{
								if (!lyr->getExpanded() && (lyr->getType() == eLayerType::LineShapefile || lyr->getType() == eLayerType::PointShapefile || lyr->getType() == eLayerType::PolygonShapefile) && lyr->m_smallIconWasDrawn)
								{
									// layer icon (to the right from the caption)
									CurHeight = Constants::ICON_SIZE;
									CurWidth = Constants::ICON_SIZE;
									CurTop = lyr->Top + Constants::ICON_TOP_PAD;
									CurLeft = this->getWidth() - 36;
									if (this->vScrollBar->Visible)
									{
										CurLeft -= this->vScrollBar->Width;
									}

									bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);
									if (bounds.Contains(point))
									{
										Element->ColorBox = true;
										return lyr;
									}
								}

								// layer icon (to the right from the caption)
								if (lyr->getType() == eLayerType::LineShapefile || lyr->getType() == eLayerType::PointShapefile || lyr->getType() == eLayerType::PolygonShapefile)
								{
									CurHeight = Constants::ICON_SIZE;
									CurWidth = Constants::ICON_SIZE;
									CurTop = lyr->Top + Constants::ICON_TOP_PAD;
									CurLeft = this->getWidth() - 56;
									if (this->vScrollBar->Visible)
									{
										CurLeft -= this->vScrollBar->Width;
									}

									bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);
									if (bounds.Contains(point))
									{
										Element->LabelsIcon = true;
										return lyr;
									}
								}

								// check to see if we are in the default color box
								MapWinGIS::Shapefile *sf = dynamic_cast<MapWinGIS::Shapefile*>(m_Map->get_GetObject(lyr->getHandle()));

								CurHeight = lyr->get_CategoryHeight(sf->DefaultDrawingOptions);
								CurWidth = lyr->get_CategoryWidth(sf->DefaultDrawingOptions);
								CurTop = lyr->Top + Constants::ITEM_HEIGHT + 2;
								CurLeft = Constants::LIST_ITEM_INDENT + Constants::TEXT_LEFT_PAD;
								if (CurWidth != Constants::ICON_WIDTH)
								{
									CurLeft -= ((CurWidth - Constants::ICON_WIDTH) / 2);
								}
								bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

								if (bounds.Contains(point))
								{
									Element->ColorBox = true;
									return lyr;
								}
								else
								{
									// check to see if we are in the label
									CurHeight = lyr->get_CategoryHeight(sf->DefaultDrawingOptions);
									CurWidth = lyr->get_CategoryWidth(sf->DefaultDrawingOptions);
									CurTop = lyr->Top + Constants::ITEM_HEIGHT + 2;
									int maxWidth = lyr->get_MaxIconWidth(sf);
									CurLeft = bounds.Left + Constants::TEXT_LEFT_PAD + maxWidth + 5;
									bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

									if (bounds.Contains(point))
									{
										Element->Label = true;
										return lyr;
									}
									else
									{
										// categories
										CurLeft = Constants::LIST_ITEM_INDENT + Constants::TEXT_LEFT_PAD;
										CurTop = lyr->Top + Constants::ITEM_HEIGHT + 2; // name
										CurTop += CurHeight + 2; // default symbology

										if (sf->Categories->Count > 0)
										{
											CurTop += Constants::CS_ITEM_HEIGHT + 2; // categories caption

											for (int cat = 0; cat < sf->Categories->Count; cat++)
											{
												MapWinGIS::ShapeDrawingOptions *options = sf->Categories->get_Item(cat).DrawingOptions;
												CurWidth = lyr->get_CategoryWidth(options);
												CurHeight = lyr->get_CategoryHeight(options);
												bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

												CurTop += CurHeight;

												if (bounds.Contains(point))
												{
													Element->ColorBox = true;
													Element->CategoryIndex = cat;
													return lyr;
												}
											}
										}

										if (sf->Charts.NumFields > 0 && sf->Charts->Count > 0)
										{
											CurTop += Constants::CS_ITEM_HEIGHT + 2; // charts caption
											CurWidth = sf->Charts.IconWidth;
											CurHeight = sf->Charts.IconHeight;
											bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

											if (bounds.Contains(point))
											{
												Element->Charts = true;
												return lyr;
											}
											else
											{
												CurTop += (CurHeight + 2);
												CurHeight = Constants::ICON_HEIGHT;
												CurWidth = Constants::ICON_WIDTH;

												for (int fld = 0; fld < sf->Charts.NumFields; fld++)
												{
													bounds = Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

													if (bounds.Contains(point))
													{
														Element->Charts = true;
														Element->ChartFieldIndex = fld;
														//MessageBox.Show("Field selected: " + fld.ToString());
														return lyr;
													}

													CurTop += (Constants::CS_ITEM_HEIGHT + 2);
												}
											}
										}

										// nothing was hit
										return lyr;
									}
								}
							}
						}
					}
				}
			}
		}
		return nullptr;
	}

	bool Legend::getLocked() const
	{
		if (m_LockCount > 0)
		{
			return true;
		}
		else
		{
			return false;
		}
	}

	int Legend::getNumGroups() const
	{
		return this->m_AllGroups->Count;
	}

	void Legend::Redraw()
	{
		if (getLocked() == false)
		{
			//Application.DoEvents();
			this->Invalidate();
		}
	}

	void Legend::FullRedraw()
	{
		if (getLocked() == false)
		{
			//Application.DoEvents();
			this->Invalidate();
		}
	}

	void Legend::ClearLayers()
	{
		Group *grp = nullptr;
		int GrpCount = m_AllGroups->Count;

		for (int i = 0; i < GrpCount; i++)
		{
			grp = std::any_cast<Group*>(m_AllGroups[i]);
			grp->Layers->Clear();
		}
		m_Map->RemoveAllLayers();

		Redraw();

		FireLayerSelected(-1);
	}

	void Legend::ClearGroups()
	{
		ClearLayers();
		m_Map->RemoveAllLayers();
		m_AllGroups->Clear();

		//int count = m_GroupPositions.Count;
		//for(int i = 0; i < count; i++)
		//    m_GroupPositions[i] = INVALID_GROUP;

		//Christian Degrassi 2010-02-18: Fixes issue 0001572
		m_GroupPositions->Clear();

		Redraw();
	}

	int Legend::CalcTotalDrawHeight(bool UseExpandedHeight)
	{
		int i = 0, count = m_AllGroups->Count, retval = 0;

		if (UseExpandedHeight == true)
		{
			for (i = 0; i < count; i++)
			{
				getGroups()[i]->RecalcHeight();
				retval += getGroups()[i]->getExpandedHeight();
			}
		}
		else
		{
			for (i = 0; i < count; i++)
			{
				getGroups()[i]->RecalcHeight();
				retval += getGroups()[i]->getHeight() + Constants::ITEM_PAD;
			}
		}

		if (this->tileGroup != nullptr && getDisplayTilesGroup())
		{
			this->tileGroup->RecalcHeight();
			retval += this->tileGroup->getHeight() + Constants::ITEM_PAD;
		}

		return retval;
	}

	void Legend::RecalcItemPositions()
	{
		//this function calculates the top of each group and layer.
		//this is important because the click events use the stored top as
		//the way of figuring out if the item was clicked
		//and if the checkbox or expansion box was clicked

		int TotalHeight = CalcTotalDrawHeight(false);
		Group *grp;
		Layer *lyr;
		int CurTop = 0;

		if (vScrollBar->Visible == true)
		{
			CurTop = -vScrollBar->Value;
		}

		for (int i = m_AllGroups->Count - 1; i >= 0; i--)
		{
			grp = std::any_cast<Group*>(m_AllGroups[i]);
			grp->Top = CurTop;
			if (grp->getExpanded())
			{
				CurTop += Constants::ITEM_HEIGHT;
				for (int j = grp->Layers->Count - 1; j >= 0; j--)
				{
					lyr = static_cast<Layer*>(grp->Layers[j]);
					if (!lyr->getHideFromLegend())
					{
						lyr->Top = CurTop;

						CurTop += lyr->getHeight();
					}
				}
				CurTop += Constants::ITEM_PAD;
			}
			else
			{
				CurTop += grp->getHeight() + Constants::ITEM_PAD;
			}
		}
	}

	void Legend::DrawNextFrame()
	{
		if (getLocked() == false)
		{
			int TotalHeight = this->CalcTotalDrawHeight(false);
			Rectangle rect;
			if (TotalHeight > this->getHeight())
			{
				vScrollBar->Minimum = 0;
				vScrollBar->SmallChange = Constants::ITEM_HEIGHT;
				vScrollBar->LargeChange = this->getHeight();
				vScrollBar->Maximum = TotalHeight;

				if (vScrollBar->Visible == false)
				{
					vScrollBar->Value = 0;
					vScrollBar->Visible = true;
				}

				this->RecalcItemPositions();
				rect = Rectangle(0, -vScrollBar->Value, this->getWidth() - vScrollBar->Width, TotalHeight);
			}
			else
			{
				vScrollBar->Visible = false;
				rect = Rectangle(0, 0, this->getWidth(), this->getHeight());
			}

			m_Draw->Clear(Color::White);

			int NumGroups = m_AllGroups->Count;
			Group *grp = nullptr;

			for (int i = NumGroups - 1; i >= 0; i--)
			{
				grp = std::any_cast<Group*>(m_AllGroups[i]);
				if (rect.Top + grp->getHeight() >= this->getClientRectangle().Top)
				{
					this->DrawGroup(m_Draw, grp, rect, false);
				}

				rect.Y += grp->getHeight() + Constants::ITEM_PAD;

				if (rect.Top >= this->getClientRectangle().Bottom)
				{
					break;
				}
			}

			// drawing tiles
			if (getDisplayTilesGroup() && tileGroup != nullptr && rect.Top < this->getClientRectangle().Bottom)
			{
				this->DrawGroup(m_Draw, this->tileGroup, rect, false);
			}
		}
		this->SwapBuffers();
	}

	void Legend::OnPaint(System::Windows::Forms::PaintEventArgs *e)
	{
		// we don't want to paint when when statusbar visibility changed
		if (m_painting)
		{
			return;
		}

		m_FrontBuffer = e->Graphics;

		//			m_FrontBuffer.CompositingMode = System.Drawing.Drawing2D.CompositingMode.SourceCopy;
		//			m_FrontBuffer.CompositingQuality = System.Drawing.Drawing2D.CompositingQuality.HighSpeed;
		DrawNextFrame();
	}

	void Legend::OnPaintBackground(System::Windows::Forms::PaintEventArgs *e)
	{
		//do nothing, this helps us avoid flicker

		//if we don't override this function, then
		//the system will clear that background before
		//we draw, causing a flicker when resizing
	}

	void Legend::HandleLeftMouseDown(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		if (m_DragInfo->Dragging == true || m_DragInfo->MouseDown == true)
		{ //someting went wrong and the legend got locked but never got unlocked
			if (m_DragInfo->LegendLocked)
			{
				this->Unlock();
			}
			m_DragInfo->Reset();
		}

		Group *grp = nullptr;
		Layer *lyr = nullptr;
		Point pnt = Point(e->X, e->Y);

		m_DragInfo->Reset();

		bool InCheckBox = false, InExpandBox = false;

		grp = FindClickedGroup(pnt, InCheckBox, InExpandBox);
		if (grp != nullptr)
		{
			if (InCheckBox == true)
			{
				if (!grp->getStateLocked())
				{
					if (grp->getVisibleState() == VisibleStateEnum::vsALL_VISIBLE)
					{
						grp->setVisibleState(VisibleStateEnum::vsALL_HIDDEN);
					}
					else
					{
						grp->setVisibleState(VisibleStateEnum::vsALL_VISIBLE);
					}

					try
					{
						FireGroupCheckboxClicked(grp->getHandle(), grp->getVisibleState());
					}
					catch (...)
					{
						// We don't care about plug-in exceptions here
					}

					Redraw();

					if (grp->getHandle() < 0)
					{
						m_Map->Redraw();
					}
					return;
				}
			}
			else if (InExpandBox == true)
			{
				grp->setExpanded(!grp->getExpanded());
				FireGroupExpandedChanged(grp->getHandle(), grp->getExpanded());
				Redraw();
				return;
			}
			else
			{
				if (m_AllGroups->Count > 1 && grp->getHandle() >= 0)
				{
					m_DragInfo->StartGroupDrag(pnt.Y, std::any_cast<int>(m_GroupPositions[grp->getHandle()]));
				}
			}
			FireGroupMouseDown(grp->getHandle(), getMouseButtons()::Left);
			return;
		}

		// -------------------------------------------------------
		//      Selecting a layer
		// -------------------------------------------------------
		ClickedElement *element = new ClickedElement();

		lyr = FindClickedLayer(pnt, element);
		if (lyr != nullptr)
		{
			grp = lyr->getType() == eLayerType::Tiles ? tileGroup : std::any_cast<Group*>(m_AllGroups[element->GroupIndex]);

			if (element->CheckBox)
			{
		 #if defined(OCX_VERSION49)
				if (lyr->getType() == eLayerType::Tiles)
				{

					bool visible = !m_Map->Tiles->Visible;
					m_Map->Tiles->Visible = visible;
					grp->setVisibleState(visible ? VisibleStateEnum::vsALL_VISIBLE : VisibleStateEnum::vsALL_HIDDEN);
					m_Map->Redraw();
				}
				else
		 #endif
				{
					bool NewState = !m_Map->get_LayerVisible(lyr->getHandle());

					bool cancel = false;
					FireLayerVisibleChanged(lyr->getHandle(), NewState, cancel);
					if (cancel == true)
					{
						return;
					}

					m_Map->set_LayerVisible(lyr->getHandle(), NewState);

					grp->UpdateGroupVisibility();

					FireLayerCheckboxClicked(lyr->getHandle(), NewState);
					Redraw();
					return;
				}
			}
			else if (element->ExpansionBox)
			{
				lyr->setExpanded(!lyr->getExpanded());
				Redraw();
				return;
			}
			else if (element->ColorBox && element->CategoryIndex == -1)
			{
				// default symbology
				FireLayerColorboxClicked(lyr->getHandle());
				return;
			}
			else if (element->LabelsIcon)
			{
				this->FireLayerLabelsClicked(lyr->getHandle());
				return;
			}
			else if (element->ColorBox == true && element->CategoryIndex != -1)
			{
				// category symbology
				FireLayerCategoryClicked(lyr->getHandle(), element->CategoryIndex);
				Redraw();
				return;
			}
			else if (element->Charts && element->ChartFieldIndex == -1)
			{
				// default symbology
				FireLayerChartClicked(lyr->getHandle());
				Redraw();
				return;
			}
			else if (element->Charts == true && element->ChartFieldIndex != -1)
			{
				// category symbology
				FireLayerChartFieldClicked(lyr->getHandle(), element->ChartFieldIndex);
				Redraw();
				return;
			}
			else
			{
				//Christian Degrassi 2010-02-25: Removing this if() fixes issue 1580
				////just select the Layer
				//if (lyr.Handle != m_SelectedLayerHandle)
				//    FireLayerSelected(lyr.Handle);

				if (lyr->getType() == eLayerType::Tiles)
				{
					return;
				}

				setSelectedLayer(lyr->getHandle());

				if (m_AllGroups->Count > 1 || grp->Layers->Count > 1)
				{
					m_DragInfo->StartLayerDrag(pnt.Y, std::any_cast<int>(m_GroupPositions[grp->getHandle()]), grp->LayerPositionInGroup(lyr->getHandle()));
				}

				FireLayerMouseDown(lyr->getHandle(), getMouseButtons()::Left);
				return;
			}
		}

		FireLegendClick(getMouseButtons()::Left, pnt);

		Redraw();
	}

	void Legend::HandleRightMouseDown(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		Group *grp = nullptr;
		Layer *lyr = nullptr;

		Point pnt = Point(e->X, e->Y);

		bool InCheckBox = false, InExpandBox = false;
		grp = FindClickedGroup(pnt, InCheckBox, InExpandBox);
		if (grp != nullptr)
		{
			if (InCheckBox == false && InExpandBox == false)
			{
				FireGroupMouseDown(grp->getHandle(), getMouseButtons()::Right);
			}
			return;
		}

		ClickedElement *element = new ClickedElement();
		lyr = FindClickedLayer(pnt, element);
		if (lyr != nullptr)
		{
			if (element->CheckBox == false && element->ExpansionBox == false)
			{
				FireLayerMouseDown(lyr->getHandle(), getMouseButtons()::Right);
			}
			return;
		}
		FireLegendClick(getMouseButtons()::Right, pnt);
	}

	void Legend::HandleRightMouseUp(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		Group *grp = nullptr;
		Layer *lyr = nullptr;

		Point pnt = Point(e->X, e->Y);

		bool InCheckBox = false, InExpandBox = false;
		grp = FindClickedGroup(pnt, InCheckBox, InExpandBox);
		if (grp != nullptr)
		{
			if (InCheckBox == false && InExpandBox == false)
			{
				FireGroupMouseUp(grp->getHandle(), getMouseButtons()::Right);
			}
			return;
		}

		ClickedElement *element = new ClickedElement();

		lyr = FindClickedLayer(pnt, element);
		if (lyr != nullptr)
		{
			if (element->CheckBox == false && element->ExpansionBox == false)
			{
				FireLayerMouseUp(lyr->getHandle(), getMouseButtons()::Right);
			}
			return;
		}
	}

	void Legend::Legend_MouseDown(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		switch (e->Button)
		{
			case System::Windows::Forms::MouseButtons::Left:
				HandleLeftMouseDown(sender, e);
				break;
			case System::Windows::Forms::MouseButtons::Right:
				HandleRightMouseDown(sender, e);
				break;
		}
	}

	void Legend::HandleLeftMouseUp(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		this->setCapture(false);
		Point pnt = Point(e->X, e->Y);

		Layer *lyr = nullptr;
		Group *grp = nullptr;
		Group *TargetGroup = nullptr;

		m_DragInfo->MouseDown = false;

		if (m_DragInfo->Dragging == true)
		{
			if (m_DragInfo->LegendLocked == true)
			{
				m_DragInfo->LegendLocked = false;
				Unlock(); //unlock the legend
			}

			m_MidBuffer = nullptr;

			if (m_DragInfo->getDraggingLayer())
			{
				if (m_DragInfo->TargetGroupIndex != Constants::INVALID_INDEX)
				{
					TargetGroup = m_GroupManager[m_DragInfo->TargetGroupIndex];
					grp = std::any_cast<Group*>(m_AllGroups[m_DragInfo->DragGroupIndex]);

					int OldPos = 0, NewPos = 0, LayerHandle = -1, temp = 0;

					LayerHandle = grp->LayerHandle(m_DragInfo->DragLayerIndex);

					if (TargetGroup->getHandle() == grp->getHandle())
					{
						//movement within the same group

						FindLayerByHandle(LayerHandle, temp, OldPos);

						//we may have to adjust the new position if moving up in the group
						//because the way we are using TargetLayerIndex is marking things differently
						//than the moveLayer function expects it
						if (OldPos < m_DragInfo->TargetLayerIndex)
						{
							NewPos = m_DragInfo->TargetLayerIndex - 1;
						}
						else
						{
							NewPos = m_DragInfo->TargetLayerIndex;
						}
					}
					else
					{
						//movement from one group to another group
						NewPos = m_DragInfo->TargetLayerIndex;
					}

					MoveLayer(TargetGroup->getHandle(), LayerHandle, NewPos);
				}
			}
			else
			{ //we are dragging a group
				if (IsValidIndex(m_AllGroups, m_DragInfo->DragGroupIndex) == false)
				{
					m_DragInfo->Reset();
					return;
				}

				int grpHandle = (std::any_cast<Group*>(m_AllGroups[m_DragInfo->DragGroupIndex]))->Handle;

				//adjust the target group index because we are setting TargetGroupIndex
				//differently than the MoveGroup Function expects it
				if (m_DragInfo->DragGroupIndex < m_DragInfo->TargetGroupIndex)
				{
					m_DragInfo->TargetGroupIndex -= 1;
				}

				MoveGroup(grpHandle, m_DragInfo->TargetGroupIndex);
			}

			m_DragInfo->Reset();
			Redraw();
		}

		//are we completing a mouseup on a group?
		bool InCheck = false;
		bool InExpansion = false;
		grp = FindClickedGroup(pnt, InCheck, InExpansion);
		if (grp != nullptr && InCheck == false && (InExpansion == false || grp->Layers->Count == 0))
		{
			FireGroupMouseUp(grp->getHandle(), getMouseButtons()::Left);
			return;
		}

		InCheck = false;
		InExpansion = false;
		//now figure out if we are completing a mouseup on a layer
		lyr = FindClickedLayer(pnt, InCheck, InExpansion);
		if (lyr != nullptr && InCheck == false)
		{
			if (InExpansion == false)
			{
				FireLayerMouseUp(lyr->getHandle(), getMouseButtons()::Left);
				return;
			}
			else
			{
				if (lyr->ColorLegend->Count == 0)
				{
					//if the expansion box is hidden, then fire a mouse up
					FireLayerMouseUp(lyr->getHandle(), getMouseButtons()::Left);
					return;
				}
			}
		}

		//if no other mouseup event is send, then send the LegendMouseUp
		FireLegendClick(getMouseButtons()::Left, pnt);
	}

	bool Legend::IsValidIndex(ArrayList *list, int index)
	{
		if (index >= list->Count)
		{
			return false;
		}
		if (index < 0)
		{
			return false;
		}

		return true;
	}

	void Legend::UpdateMapLayerPositions()
	{
		int GrpCount = m_AllGroups->Count;
		int LyrCount;
		Layer *lyr = nullptr;
		Group *grp = nullptr;
		int lyrPosition;

		m_Map->LockWindow(MapWinGIS::tkLockMode::lmLock);
		for (int i = GrpCount - 1; i >= 0; i--)
		{
			grp = std::any_cast<Group*>(m_AllGroups[i]);
			LyrCount = grp->Layers->Count;
			for (int j = LyrCount - 1; j >= 0; j--)
			{
				lyr = static_cast<Layer*>(grp->Layers[j]);
				lyrPosition = m_Map->get_LayerPosition(lyr->getHandle());
				m_Map->MoveLayerBottom(lyrPosition);
			}
		}
		m_Map->LockWindow(MapWinGIS::tkLockMode::lmUnlock);
	}

	void Legend::Legend_MouseUp(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		if (e->Button == System::Windows::Forms::MouseButtons::Left)
		{
			HandleLeftMouseUp(sender, e);
		}
		if (e->Button == getMouseButtons()::Right)
		{
			HandleRightMouseUp(sender, e);
		}

		if (m_DragInfo->Dragging == true)
		{
			if (m_DragInfo->LegendLocked)
			{
				this->Unlock();
			}
			m_DragInfo->Reset();
		}
	}

	void Legend::Legend_MouseMove(std::any sender, System::Windows::Forms::MouseEventArgs *e)
	{
		if (m_DragInfo->MouseDown == true && std::abs(m_DragInfo->StartY - e->Y) > 10)
		{
			m_DragInfo->Dragging = true;
			if (m_DragInfo->LegendLocked == false)
			{
				Lock(); //lock the Legend
				m_DragInfo->LegendLocked = true;
			}
		}

		if (m_DragInfo->Dragging == true)
		{
			FindDropLocation(e->Y);
			DrawDragLine(m_DragInfo->TargetGroupIndex, m_DragInfo->TargetLayerIndex);
		}
		//			else
		//			{
		//				bool InCheck, InExpand;
		//				//show a tooltip if the mouse is over a layer
		//				Layer lyr = FindClickedLayer(new Point(e.X,e.Y),out InCheck, out InExpand);
		//				if(lyr != null)
		//				{
		//					m_ToolTip.AutoPopDelay = 5000;
		//					m_ToolTip.InitialDelay = 1000;
		//					m_ToolTip.ReshowDelay = 500;
		//					m_ToolTip.ShowAlways = false;
		//
		//					string caption = m_Map.get_LayerName(lyr.Handle);
		//
		//					m_ToolTip.SetToolTip(this,caption);
		//
		//				}
		//			}
	}

	void Legend::DrawDragLine(int GrpIndex, int LyrIndex)
	{
		int DrawY = 0;
		Group *grp = nullptr;

		if (m_DragInfo->Dragging)
		{
			if (IsValidIndex(m_AllGroups, GrpIndex) == true)
			{
				grp = std::any_cast<Group*>(m_AllGroups[GrpIndex]);
			}

			if (m_DragInfo->getDraggingLayer())
			{
				if (grp == nullptr)
				{
					return; //don't draw anything
				}

				int LayerCount = grp->Layers->Count;

				if (LyrIndex < 0 && LayerCount > 0)
				{ //the item goes at the bottom of the list
					DrawY = (static_cast<Layer*>(grp->Layers[0]))->Top + (static_cast<Layer*>(grp->Layers[0]))->getHeight();
				}
				if (LayerCount > LyrIndex && LyrIndex >= 0)
				{
					int ItemTop = (static_cast<Layer*>(grp->Layers[LyrIndex]))->Top;
					DrawY = ItemTop + (static_cast<Layer*>(grp->Layers[LyrIndex]))->getHeight();
				}
				else
				{ //the layer is to be placed at the top of the list
					DrawY = grp->Top + Constants::ITEM_HEIGHT;
				}
			}
			else
			{ //we are dragging a group
				if (GrpIndex < 0 || GrpIndex >= static_cast<int>(m_AllGroups->Count))
				{ //the mouse is either above the top layer or below the bottom layer
					if (GrpIndex < 0)
					{
						DrawY = (std::any_cast<Group*>(m_AllGroups[0]))->Top + (std::any_cast<Group*>(m_AllGroups[0]))->Height;
					}
					else
					{
						DrawY = (std::any_cast<Group*>(m_AllGroups[m_AllGroups->Count - 1]))->Top;
					}
				}
				else
				{
					//if(grp.Expanded == true)
					DrawY = grp->Top + grp->getHeight(); //CalcGroupHeight(grp);
					//else
					//	DrawY = grp.Top + grp.Height;//CalcGroupHeight(grp);
				}
			}

			m_FrontBuffer = this->CreateGraphics();
			if (m_MidBuffer == nullptr)
			{
				m_MidBuffer = new Bitmap(m_BackBuffer->Width, m_BackBuffer->Height, m_Draw);
			}

			Graphics *LocalDraw = Graphics::FromImage(m_MidBuffer);
			SwapBuffers(m_BackBuffer, LocalDraw);

			Pen *pen = static_cast<Pen*>(Pens::Gray->Clone());
			pen->Width = 3;

			//draw a horizontal line
			LocalDraw->DrawLine(pen, Constants::ITEM_PAD, DrawY, this->getWidth() - Constants::ITEM_RIGHT_PAD, DrawY);

			//draw the left vertical line
			LocalDraw->DrawLine(pen, Constants::ITEM_PAD, DrawY - 3, Constants::ITEM_PAD, DrawY + 3);

			//draw the right vertical line
			LocalDraw->DrawLine(pen, this->getWidth() - Constants::ITEM_RIGHT_PAD, DrawY - 3, this->getWidth() - Constants::ITEM_RIGHT_PAD, DrawY + 3);

			SwapBuffers(m_MidBuffer, m_FrontBuffer);
		}
	}

	void Legend::FindDropLocation(int YPosition)
	{
		m_DragInfo->TargetGroupIndex = Constants::INVALID_INDEX;
		m_DragInfo->TargetLayerIndex = Constants::INVALID_INDEX;

		int grpCount, itemCount;
		Group *grp = nullptr;
		Group *TopGroup = nullptr, *BottomGroup = nullptr, *TempGroup = nullptr;
		Layer *lyr = nullptr;
		int grpHeight;

		grpCount = m_AllGroups->Count;

		if (grpCount < 1)
		{
			return;
		}

		TopGroup = std::any_cast<Group*>(m_AllGroups[grpCount - 1]);
		BottomGroup = std::any_cast<Group*>(m_AllGroups[0]);

		if (m_DragInfo->getDraggingLayer() == true)
		{
			if (YPosition >= (BottomGroup->Top + BottomGroup->getHeight()))
			{ //the mouse is below the bottom layer, mark for drop at bottom
				m_DragInfo->TargetGroupIndex = 0;
				m_DragInfo->TargetLayerIndex = 0;

				return;
			}
			else if (YPosition <= TopGroup->Top)
			{ //the mouse is above the top layer, mark for drop at top
				m_DragInfo->TargetGroupIndex = grpCount - 1;
				m_DragInfo->TargetLayerIndex = TopGroup->Layers->Count;

				return;
			}

			//not the bottom or the top, so we must search for the correct one
			for (int i = grpCount - 1; i >= 0; i--)
			{
				grp = std::any_cast<Group*>(m_AllGroups[i]);

				grpHeight = grp->getHeight();

				//can we drop it at the top of the group?
				//if(YPosition <= grp.Top && YPosition < grp.Top+Constants.ITEM_HEIGHT)
				if (YPosition < grp->Top + Constants::ITEM_HEIGHT)
				{
					m_DragInfo->TargetLayerIndex = grp->Layers->Count;
					m_DragInfo->TargetGroupIndex = i;
					return;
				}
				else
				{
					itemCount = grp->Layers->Count;

					if (itemCount == 0)
					{
						//if(YPosition > grp.Top && YPosition <= grp.Top + grpHeight)
						if (YPosition > grp->Top && YPosition <= grp->Top + Constants::ITEM_HEIGHT)
						{
							m_DragInfo->TargetGroupIndex = i;
							m_DragInfo->TargetLayerIndex = Constants::INVALID_INDEX;
							return;
						}
					}
					else if (grp->getExpanded() == true)
					{
						for (int j = itemCount - 1; j >= 0; j--)
						{
							lyr = static_cast<Layer*>(grp->Layers[j]);
							if (YPosition <= (lyr->Top + lyr->getHeight()))
							{
								//drop before this item
								m_DragInfo->TargetGroupIndex = i;
								m_DragInfo->TargetLayerIndex = j;
								return;
							}
							if (j == 0)
							{
								//if this item is the bottom one, check to see if the item can be
								//dropped after this item
								if (i > 0) //if the group is not the bottom group
								{
									TempGroup = std::any_cast<Group*>(m_AllGroups[i - 1]);
									if (YPosition <= TempGroup->Top && YPosition > lyr->Top + lyr->getHeight())
									{
										m_DragInfo->TargetGroupIndex = i;
										m_DragInfo->TargetLayerIndex = 0;
										return;
									}
								}
								else
								{
									if (YPosition > lyr->Top + lyr->getHeight())
									{
										m_DragInfo->TargetGroupIndex = 0;
										m_DragInfo->TargetLayerIndex = 0;
									}
								}
							}
						}
					}
					else
					{ //the group is not expanded
						if (YPosition > grp->Top && YPosition < grp->Top + grpHeight)
						{
							m_DragInfo->TargetGroupIndex = i;
							m_DragInfo->TargetLayerIndex = grp->Layers->Count; //put the item at the top
						}
					}
				}
			}
		}
		else
		{ //we are dragging a group
			if (YPosition > (BottomGroup->Top + BottomGroup->getHeight()))
			{ //the mouse is below the bottom layer, mark for drop at bottom
				m_DragInfo->TargetGroupIndex = Constants::INVALID_INDEX;
				m_DragInfo->TargetLayerIndex = Constants::INVALID_INDEX;

				return;
			}
			else if (YPosition <= TopGroup->Top)
			{ //the mouse is above the top Group, mark for drop at top
				m_DragInfo->TargetGroupIndex = grpCount;
				m_DragInfo->TargetLayerIndex = Constants::INVALID_INDEX;
				return;
			}

			//we have to compare against all groups because we aren't at the top or bottom
			for (int i = grpCount - 1; i >= 0; i--)
			{
				grp = std::any_cast<Group*>(m_AllGroups[i]);

				if (YPosition < grp->Top + grp->getHeight())
				{
					m_DragInfo->TargetGroupIndex = i;
					return;
				}
			}
		}
	}

	void Legend::ChangeLayerPosition(int CurrentPositionInGroup, Group *SourceGroup, int TargetPositionInGroup, Group *DestinationGroup)
	{
		//Christian Degrassi 2010-03-12: Support method to fix issues 1642
		Layer *Lyr = nullptr;

		if (CurrentPositionInGroup < 0 || CurrentPositionInGroup >= SourceGroup->Layers->Count)
		{
			throw std::runtime_error("Invalid Layer Index");
		}

		Lyr = static_cast<Layer*>(SourceGroup->Layers[CurrentPositionInGroup]);
		SourceGroup->Layers->Remove(Lyr);

		if (TargetPositionInGroup >= DestinationGroup->Layers->Count)
		{
			DestinationGroup->Layers->Add(Lyr);
		}
		else if (TargetPositionInGroup <= 0)
		{
			DestinationGroup->Layers->Insert(0, Lyr);
		}
		else
		{
			DestinationGroup->Layers->Insert(TargetPositionInGroup, Lyr);
		}

		SourceGroup->RecalcHeight();
		SourceGroup->UpdateGroupVisibility();

		if (SourceGroup->getHandle() != DestinationGroup->getHandle())
		{
			DestinationGroup->RecalcHeight();
			DestinationGroup->UpdateGroupVisibility();

			m_SelectedGroupHandle = DestinationGroup->getHandle();
		}
	}

	bool Legend::MoveLayer(int TargetGroupHandle, int LayerHandle, int TargetPositionInGroup)
	{
		Group *SourceGroup = nullptr;
		Group *DestinationGroup = nullptr;
		//Layer Lyr = null;

		int SourceGroupIndex = 0;
		int CurrentPositionInGroup = 0;
		int OldMapPos;
		int NewMapPos;

		bool result = false;

		try
		{
			if (!m_LayerManager->IsValidHandle(LayerHandle))
			{
				throw std::runtime_error("Invalid Handle (LayerHandle)");
			}

			if (!IsValidGroup(TargetGroupHandle))
			{
				throw std::runtime_error("Invalid Handle (TargetGroupHandle)");
			}

			FindLayerByHandle(LayerHandle, SourceGroupIndex, CurrentPositionInGroup);

			SourceGroup = getGroups()[SourceGroupIndex];
			DestinationGroup = m_GroupManager->ItemByHandle(TargetGroupHandle);

			if (CurrentPositionInGroup != TargetPositionInGroup || SourceGroup->getHandle() != DestinationGroup->getHandle())
			{
				OldMapPos = m_Map->get_LayerPosition(LayerHandle);

				ChangeLayerPosition(CurrentPositionInGroup, SourceGroup, TargetPositionInGroup, DestinationGroup);
				UpdateMapLayerPositions();

				NewMapPos = m_Map->get_LayerPosition(LayerHandle);

				int CurHandle;
				int CurPos;
				int EndPos;

				CurPos = std::min(OldMapPos, NewMapPos);
				EndPos = std::max(OldMapPos, NewMapPos);

				while (CurPos <= EndPos)
				{
					CurHandle = m_Map->get_LayerHandle(CurPos);
					FireLayerPositionChanged(CurHandle);
					CurPos += 1;
				}

				Redraw();
			}

			result = true;
		}
		catch (const std::runtime_error &ex)
		{
			globals::LastError = ex.what();
			result = false;
		}

		return result;
	}

	bool Legend::MoveGroup(int GroupHandle, int NewPos)
	{
		if (IsValidGroup(GroupHandle))
		{
			int OldPos = std::any_cast<int>(m_GroupPositions[GroupHandle]);

			if (OldPos == NewPos)
			{
				return true;
			}

			Group *grp = m_GroupManager->ItemByHandle(GroupHandle);

			if (NewPos < 0)
			{
				NewPos = 0;
			}

			if (NewPos >= getNumGroups())
			{
				m_AllGroups->RemoveAt(OldPos);
				m_AllGroups->Add(grp);
			}
			else
			{
				m_AllGroups->RemoveAt(OldPos);
				m_AllGroups->Insert(NewPos, grp);
			}

			if (grp->Layers->Count > 0)
			{ //now we have to move the layers around
				UpdateMapLayerPositions();
			}

			UpdateGroupPositions();
			Redraw();

			FireGroupPositionChanged(grp->getHandle());
			return true;
		}
		else
		{
			globals::LastError = L"Invalid Group Handle";
			return false;
		}
	}

	void Legend::Legend_DoubleClick(std::any sender, System::EventArgs *e)
	{
		Group *grp = nullptr;
		Layer *lyr = nullptr;

		Point pnt = globals::GetCursorLocation();
		pnt = this->PointToClient(pnt);

		bool InCheckBox = false, InExpandBox = false;

		grp = FindClickedGroup(pnt, InCheckBox, InExpandBox);
		if (grp != nullptr)
		{
			if (InCheckBox == false && InExpandBox == false)
			{
				FireGroupDoubleClick(grp->getHandle());
			}
			return;
		}

		ClickedElement *element = new ClickedElement();

		lyr = FindClickedLayer(pnt, element);
		if (lyr != nullptr)
		{
			if (lyr->getType() == eLayerType::Tiles)
			{
				this->FireTileLayerDoubleClick(pnt.X, pnt.Y);
			}
			else if (element->CheckBox == false && element->ExpansionBox == false)
			{
				FireLayerDoubleClick(lyr->getHandle());
			}
			return;
		}
	}

	void Legend::DrawTransparentPatch(Graphics *DrawTool, int TopPos, int LeftPos, int BoxHeight, int BoxWidth, Color OutlineColor, bool DrawOutline)
	{
		Rectangle rect = Rectangle(LeftPos, TopPos, BoxWidth, BoxHeight);
		Pen *pen = new Pen(OutlineColor);

		//fill the rectangle with a diagonal hatch
		System::Drawing::Brush *brush = new System::Drawing::Drawing2D::HatchBrush(System::Drawing::Drawing2D::HatchStyle::LightUpwardDiagonal, m_BoxLineColor, Color::White);
		DrawTool->FillRectangle(brush, rect);

		if (DrawOutline)
		{
			DrawTool->DrawRectangle(pen, LeftPos, TopPos, BoxWidth, BoxHeight);
		}
		//			//draw the Top border
		//			DrawTool.DrawLine(pen,LeftPos,TopPos,LeftPos+BoxWidth,TopPos);
		//
		//			//draw the Left border
		//			DrawTool.DrawLine(pen,LeftPos,TopPos,LeftPos,TopPos+BoxHeight);
		//
		//			//draw the Bottom border
		//			DrawTool.DrawLine(pen,LeftPos,TopPos+BoxHeight,LeftPos+BoxWidth,TopPos+BoxHeight);
		//
		//			//draw the Right border
		//			DrawTool.DrawLine(pen,LeftPos+BoxWidth,TopPos,LeftPos+BoxWidth,TopPos+BoxHeight);
	}

	void Legend::DrawColorPatch(Graphics *DrawTool, Color StartColor, Color EndColor, int TopPos, int LeftPos, int BoxHeight, int BoxWidth, Color OutlineColor, bool DrawOutline)
	{
		DrawColorPatch(DrawTool, StartColor, EndColor, TopPos, LeftPos, BoxHeight, BoxWidth, OutlineColor, DrawOutline, eLayerType::Invalid);
	}

	void Legend::DrawColorPatch(Graphics *DrawTool, Color StartColor, Color EndColor, int TopPos, int LeftPos, int BoxHeight, int BoxWidth, Color OutlineColor, bool DrawOutline, eLayerType LayerType)
	{
		// Note - LayerType == invalid when we don't care :)

		if (LayerType == eLayerType::LineShapefile)
		{
			if (StartColor.A == 0)
			{
				StartColor = Color::FromArgb(255, StartColor);
			}
			Pen *pen = new Pen(StartColor, 2);

			System::Drawing::Drawing2D::SmoothingMode OldSmoothingMode = DrawTool->SmoothingMode;
			DrawTool->SmoothingMode = System::Drawing::Drawing2D::SmoothingMode::AntiAlias;

			DrawTool->DrawLine(pen, LeftPos, TopPos + 8, LeftPos + 4, TopPos + 3);
			DrawTool->DrawLine(pen, LeftPos + 4, TopPos + 3, LeftPos + 9, TopPos + 10);
			DrawTool->DrawLine(pen, LeftPos + 9, TopPos + 10, LeftPos + 13, TopPos + 4);

			DrawTool->SmoothingMode = OldSmoothingMode;
		}
		else
		{
			Rectangle rect = Rectangle(LeftPos, TopPos, BoxWidth, BoxHeight);
			Pen *pen = new Pen(OutlineColor);

			//fill the rectangle with a gradient fill
			System::Drawing::Brush *brush = new System::Drawing::Drawing2D::LinearGradientBrush(rect, StartColor, EndColor, System::Drawing::Drawing2D::LinearGradientMode::Horizontal);
			DrawTool->FillRectangle(brush, rect);

			if (DrawOutline)
			{
				DrawTool->DrawRectangle(pen, LeftPos, TopPos, BoxWidth, BoxHeight);
			}
		}
	}

	void Legend::vScrollBar_Scroll(std::any sender, System::Windows::Forms::ScrollEventArgs *e)
	{
		VScrollBar *sbar = std::any_cast<VScrollBar*>(sender);
		sbar->Value = e->NewValue;
		Redraw();
	}

	void Legend::OnMouseWheel(System::Windows::Forms::MouseEventArgs *e)
	{
		if (vScrollBar->Visible == true)
		{
			int StepSize;
			int MaxSize = vScrollBar->Maximum - this->getHeight();

			StepSize = vScrollBar->SmallChange;
			if (e->Delta >= 0)
			{
				StepSize *= -1;
			}

			if (vScrollBar->Value + StepSize < 0)
			{
				vScrollBar->Value = 0;
			}
			else if (vScrollBar->Value + StepSize > MaxSize)
			{
				vScrollBar->Value = MaxSize + 1;
			}
			else
			{
				vScrollBar->Value += StepSize;
			}
			Redraw();
		}
	}

	void ClickedElement::Nullify()
	{
		ColorBox = false;
		CheckBox = false;
		ExpansionBox = false;
		Charts = false;
		Label = false;
		ChartFieldIndex = -1;
		CategoryIndex = -1;
		GroupIndex = -1;
	}

	LayerElement::LayerElement(LayerElementType type, int top, int left, int width, int height)
	{
		ElementType = type;
		Top = top;
		Left = left;
		Width = width;
		Height = height;
	}

	LayerElement::LayerElement(LayerElementType type, Rectangle rect, const std::wstring &text, int index)
	{
		ElementType = type;
		Top = rect.Top;
		Left = rect.Left;
		Width = rect.Width;
		Height = rect.Height;
		Index = index;
	}

	LayerElement::LayerElement(LayerElementType type, Rectangle rect) : LayerElement(type, rect, L"", -1)
	{
	}

	LayerElement::LayerElement(LayerElementType type, Rectangle rect, int index) : LayerElement(type, rect, L"", index)
	{
	}

	LayerElement::LayerElement(LayerElementType type, Rectangle rect, const std::wstring &text) : LayerElement(type, rect, text, -1)
	{
	}
}
