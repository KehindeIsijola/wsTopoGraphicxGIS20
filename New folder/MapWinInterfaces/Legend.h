#pragma once

#include "LegendObjects.h"
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "stringhelper.h"
#include "tangible_event.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace LegendControl { class Groups; }
namespace LegendControl { class Layers; }
namespace LegendControl { class DragInfo; }
namespace LegendControl { class Group; }
namespace LegendControl { class Layer; }
namespace LegendControl { class ClickedElement; }

//********************************************************************************************************
//The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License");
//you may not use this file except in compliance with the License. You may obtain a copy of the License at
//http://www.mozilla.org/MPL/
//Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF
//ANY KIND, either express or implied. See the License for the specificlanguage governing rights and
//limitations under the License.
//
//The Original Code is MapWindow Open Source.
//
//The Initial Developer of this version of the Original Code is Daniel P. Ames using portions created by
//Utah State University and the Idaho National Engineering and Environmental Lab that were released as
//public domain in March 2004.
//
//Contributor(s): (Open source contributors should list themselves and their modifications here).
//
//Christian Degrassi 2010-02-25: Implemented LayerAdded/LayerRemoved GroupAdded/GroupRemoved Events
//Christian Degrassi 2010-03-12: Refactoring MoveLayer method to fix issue 1641
//Christian Degrassi 2010-03-12: Refactoring MoveLayer method to fix issues 1642, 1643
//********************************************************************************************************
using namespace MapWindow::Interfaces;

namespace LegendControl
{
//	#region "Event Delegate definitions"

	/// <summary>
	/// Handler for the event when a layer item is double clicked
	/// </summary>
	using TileLayerDoubleClick = std::function<void (int X, int Y)>;

	/// <summary>
	/// Handler for the event when a layer item is double clicked
	/// </summary>
	using LayerDoubleClick = std::function<void (int Handle)>;
	/// <summary>
	/// Handler for the event when a mouse down event occurs on a Layer item
	/// </summary>
	using LayerMouseDown = std::function<void (int Handle, MouseButtons button)>;

	/// <summary>
	/// Handler for the event when a Mouse up event occurs on a Layer item
	/// </summary>
	using LayerMouseUp = std::function<void (int Handle, MouseButtons button)>;

	/// <summary>
	/// Handler for the event when a new layer is selected
	/// </summary>
	using LayerSelected = std::function<void (int Handle)>;

	//Christian Degrassi 2010-02-25: This fixes issue 1622
	/// <summary>
	/// Handler for the event when a new layer is added
	/// </summary>
	using LayerAdded = std::function<void (int Handle)>;

	//Christian Degrassi 2010-02-25: This fixes issue 1622
	/// <summary>
	/// Handler for the event when a layer is removed
	/// </summary>
	using LayerRemoved = std::function<void (int Handle)>;

	/// <summary>
	/// Handler for the event when a Double Click Event Occurs on a Group
	/// </summary>
	using GroupDoubleClick = std::function<void (int Handle)>;

	/// <summary>
	/// Handler for the event when a Mouse down event occurs on a group
	/// </summary>
	using GroupMouseDown = std::function<void (int Handle, MouseButtons button)>;

	/// <summary>
	/// Handler for the event when a Mouse up event occurs on a group
	/// </summary>
	using GroupMouseUp = std::function<void (int Handle, MouseButtons button)>;

	/// <summary>
	/// Handler for the event when a Mouse click event occurs the control (not on a group nor a layer)
	/// </summary>
	using LegendClick = std::function<void (MouseButtons button, Point Location)>;

	/// <summary>
	/// Handler for the event when a Layer is moved
	/// </summary>
	using LayerPositionChanged = std::function<void (int Handle)>;

	/// <summary>
	/// Handler for the event when a layer's visibility changes due to a mouse click
	/// </summary>
	using LayerVisibleChanged = std::function<void (int Handle, bool NewState, bool &Cancel)>;

	/// <summary>
	/// Handler for the event when a Group (and all of its Layers) changes positions
	/// </summary>
	using GroupPositionChanged = std::function<void (int Handle)>;

	//Christian Degrassi 2010-02-25: This fixes issue 1622
	/// <summary>
	/// Handler for the event when a Group is Added
	/// </summary>
	using GroupAdded = std::function<void (int Handle)>;

	//Christian Degrassi 2010-02-25: This fixes issue 1622
	/// <summary>
	/// Handler for the event when a Group is Removed
	/// </summary>
	using GroupRemoved = std::function<void (int Handle)>;

	/// <summary>
	/// Handler for the event when a group's expaned property changes.
	/// </summary>
	using GroupExpandedChanged = std::function<void (int Handle, bool Expanded)>;

	/// <summary>
	/// Fired when a group checkbox is clicked
	/// </summary>
	/// <param name="Handle"></param>
	/// <param name="State"></param>
	using GroupCheckboxClicked = std::function<void (int Handle, VisibleStateEnum State)>;

	/// <summary>
	/// Delegate definition for ExpansionBoxCustomRenderFunction.
	/// </summary>
	/// <param name="Handle">The layer handle of the layer whose expanded area is being drawn.</param>
	/// <param name="Bounds">The bounds you're allowed to draw in. Note that HEIGHT is the maximum, you don't have to use it all; please set to what you used. GOH</param>
	/// <param name="G">The graphics object you should draw with.</param>
	/// <param name="Handled">If you rendered an expansion box for this layer, set this to true!</param>
	using ExpansionBoxCustomRenderer = std::function<void (int Handle, System::Drawing::Rectangle Bounds, System::Drawing::Graphics *&G, bool &Handled)>;

	/// <summary>
	/// Indicates how high your ExpansionBoxCustomRenderFunction will draw, so that
	/// other layer items can render around it.
	/// </summary>
	/// <param name="Handle">The layer handle being rendered/</param>
	/// <param name="CurrentWidth">The width of the area you will be allowed to draw in.</param>
	/// <param name="HeightToDraw">How high, based on the width, you plan to draw. This must be exact to look good!</param>
	/// <param name="Handled">If you handled this function call for this handle, set Handled to true.</param>
	using ExpansionBoxCustomHeight = std::function<void (int Handle, int CurrentWidth, int &HeightToDraw, bool &Handled)>;

	/// <summary>
	/// Fired when a layer checkbox is clicked
	/// </summary>
	/// <param name="Handle"></param>
	/// <param name="NewState"></param>
	using LayerCheckboxClicked = std::function<void (int Handle, bool NewState)>;

	/// <summary>
	/// Fired when layer colorbox is clicked
	/// </summary>
	/// <param name="Handle">Layer handle</param>
	using LayerColorboxClicked = std::function<void (int Handle)>;

	/// <summary>
	/// Fired when colorbox for one of the shapefiles categories is cliked
	/// </summary>
	/// <param name="Handle">Layer handle</param >
	/// <param name="Category">The index of category</param>
	using LayerCategoryClicked = std::function<void (int Handle, int Category)>;

	/// <summary>
	/// Fired when chart icon of the shapefile is clicked
	/// </summary>
	/// <param name="Handle">Layer handle</param>
	using LayerChartClicked = std::function<void (int Handle)>;

	/// <summary>
	/// Fired when one of the chart field of the shapefile is clicked
	/// </summary>
	/// <param name="Handle">Layer handle</param>
	/// <param name="FieldIndex">The index of field</param>
	using LayerChartFieldClicked = std::function<void (int Handle, int FieldIndex)>;

	/// <summary>
	/// Fired when label preview for layer is clicked
	/// </summary>
	/// <param name="Handle">Layer handle</param>
	using LayerLabelClicked = std::function<void (int Handle)>;

	/// <summary>
	/// Fired when label preview for particular label category is clicked
	/// </summary>
	/// <param name="Handle">Layer handle</param>
	/// <param name="Handle">Index of label category</param>
	using LayerLabelCategoryClicked = std::function<void (int Handle, int Category)>;

	/// <summary>
	/// Fired when labels icon for a layer is clicked
	/// </summary>
	/// <param name="Handle">Layer handle</param>
	using LayerLabelsEventArguments = std::function<void (int Handle)>;

//	#endregion "Event Delegate definitions"

	/// <summary>
	/// Summary description for Legend.
	/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [ToolboxBitmap("TangibleTempVerbatimOpenTagC:TangibleTempVerbatimBackslashDevTangibleTempVerbatimBackslashMapWindow4DevTangibleTempVerbatimBackslashMapWinInterfacesTangibleTempVerbatimBackslashMapWinLegend.icoTangibleTempVerbatimCloseTag")] public class Legend : System.Windows.Forms.UserControl
	class Legend : public System::Windows::Forms::UserControl
	{
	private:
		bool privateDisplayTilesGroup = false;

//		#region Member Variables

		static constexpr int INVALID_GROUP = -1;

		LegendControl::Groups *m_GroupManager;
		LegendControl::Layers *m_LayerManager;
		/// <summary>
		/// This variable is used internally to interact with the MapWinGIS.Map
		/// </summary>
	protected:
		MapWinGIS::Map *m_Map;

	private:
		Color m_SelectedColor;
		Color m_BoxLineColor;

		Image *m_BackBuffer;
		Image *m_MidBuffer;
		Graphics *m_FrontBuffer;
		bool m_showGroupFolders = false;

		/// <summary>
		/// List of all groups
		/// </summary>
	protected:
		ArrayList *m_AllGroups = new ArrayList();

		/// <summary>
		/// Group Position Lookup table (use Group Handle as index)
		/// </summary>
		ArrayList *m_GroupPositions = new ArrayList();
	private:
		Graphics *m_Draw = nullptr;
		DragInfo *m_DragInfo = new DragInfo();
		unsigned int m_LockCount = 0;
		int m_SelectedLayerHandle = 0;
		int m_SelectedGroupHandle = 0;
		System::Drawing::Font *m_Font;
		System::Drawing::Font *m_BoldFont;
		bool m_painting = false;

		static constexpr int cGridIcon = 0;
		static constexpr int cImageIcon = 1;
		static constexpr int cCheckedBoxIcon = 2;
		static constexpr int cUnCheckedBoxIcon = 3;
		static constexpr int cCheckedBoxGrayIcon = 4;
		System::Windows::Forms::VScrollBar *vScrollBar;
		System::Windows::Forms::ImageList *Icons;
		static constexpr int cUnCheckedBoxGrayIcon = 5;
		static constexpr int cActiveLabelIcon = 6;
		static constexpr int cDimmedLabelIcon = 7;

		bool m_ShowLabels = false;
		Group *tileGroup = nullptr;
	public:
		virtual ~Legend()
		{
			this->Dispose(true);

			delete m_GroupManager;
			delete m_LayerManager;
			delete m_Map;
			delete m_BackBuffer;
			delete m_MidBuffer;
			delete m_FrontBuffer;
			delete m_AllGroups;
			delete m_GroupPositions;
			delete m_Draw;
			delete m_DragInfo;
			delete m_Font;
			delete m_BoldFont;
			delete vScrollBar;
			delete Icons;
			delete tileGroup;
			delete components;
		}

		bool getDisplayTilesGroup() const;
		void setDisplayTilesGroup(bool value);

//		#endregion

//		#region "Events"

		/// <summary>
		/// Layer Double Click Event
		/// </summary>
		TangibleEvent<TileLayerDoubleClick> *TileLayerDoubleClick = new TangibleEvent<TileLayerDoubleClick>();

		/// <summary>
		/// Layer Double Click Event
		/// </summary>
		TangibleEvent<LayerDoubleClick> *LayerDoubleClick = new TangibleEvent<LayerDoubleClick>();
		/// <summary>
		/// Layer Mouse Down Click Event
		/// </summary>
		TangibleEvent<LayerMouseDown> *LayerMouseDown = new TangibleEvent<LayerMouseDown>();

		/// <summary>
		/// Layer Mouse Up Event
		/// </summary>
		TangibleEvent<LayerMouseUp> *LayerMouseUp = new TangibleEvent<LayerMouseUp>();

		/// <summary>
		/// Group Double Click Event
		/// </summary>
		TangibleEvent<GroupDoubleClick> *GroupDoubleClick = new TangibleEvent<GroupDoubleClick>();

		/// <summary>
		/// Group Mouse Down Event
		/// </summary>
		TangibleEvent<GroupMouseDown> *GroupMouseDown = new TangibleEvent<GroupMouseDown>();

		/// <summary>
		/// Group Mouse Up Event
		/// </summary>
		TangibleEvent<GroupMouseUp> *GroupMouseUp = new TangibleEvent<GroupMouseUp>();

		/// <summary>
		/// Legend was clicked event (not on Group, nor on Layer)
		/// </summary>
		TangibleEvent<LegendClick> *LegendClick = new TangibleEvent<LegendClick>();

		/// <summary>
		/// Selected Layer changed event
		/// </summary>
		TangibleEvent<LayerSelected> *LayerSelected = new TangibleEvent<LayerSelected>();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// Added Layer event
		/// </summary>
		TangibleEvent<LayerAdded> *LayerAdded = new TangibleEvent<LayerAdded>();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// Removed Layer event
		/// </summary>
		TangibleEvent<LayerRemoved> *LayerRemoved = new TangibleEvent<LayerRemoved>();

		/// <summary>
		/// Position of a layer has changed event
		/// </summary>
		TangibleEvent<LayerPositionChanged> *LayerPositionChanged = new TangibleEvent<LayerPositionChanged>();

		/// <summary>
		/// Position of a group has changed event
		/// </summary>
		TangibleEvent<GroupPositionChanged> *GroupPositionChanged = new TangibleEvent<GroupPositionChanged>();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// A Group has been added
		/// </summary>
		TangibleEvent<GroupAdded> *GroupAdded = new TangibleEvent<GroupAdded>();

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// A Group has been removed
		/// </summary>
		TangibleEvent<GroupRemoved> *GroupRemoved = new TangibleEvent<GroupRemoved>();

		/// <summary>
		/// The visibility of a layer has changed event
		/// </summary>
		TangibleEvent<LayerVisibleChanged> *LayerVisibleChanged = new TangibleEvent<LayerVisibleChanged>();

		/// <summary>
		/// Fires when the Group checkbox is clicked
		/// </summary>
		TangibleEvent<GroupCheckboxClicked> *GroupCheckboxClicked = new TangibleEvent<GroupCheckboxClicked>();

		/// <summary>
		/// Fires when the Expanded property of a group changes.
		/// </summary>
		TangibleEvent<GroupExpandedChanged> *GroupExpandedChanged = new TangibleEvent<GroupExpandedChanged>();

		/// <summary>
		/// Fires when the layer checkbox is clicked
		/// </summary>
		TangibleEvent<LayerCheckboxClicked> *LayerCheckboxClicked = new TangibleEvent<LayerCheckboxClicked>();

		/// <summary>
		/// Fires when layer colorbox is clicked
		/// </summary>
		TangibleEvent<LayerColorboxClicked> *LayerColorboxClicked = new TangibleEvent<LayerColorboxClicked>();

		/// <summary>
		/// Fires when one of the shapefile categories is clicked
		/// </summary>
		TangibleEvent<LayerCategoryClicked> *LayerCategoryClicked = new TangibleEvent<LayerCategoryClicked>();

		/// <summary>
		/// Fires when charts icon is clicked
		/// </summary>
		TangibleEvent<LayerChartClicked> *LayerChartClicked = new TangibleEvent<LayerChartClicked>();

		/// <summary>
		/// Fires when one of chart fields is clicked
		/// </summary>
		TangibleEvent<LayerChartFieldClicked> *LayerChartFieldClicked = new TangibleEvent<LayerChartFieldClicked>();

		/// <summary>
		/// Fired when label preview for layer is clicked
		/// </summary>
		TangibleEvent<LayerLabelClicked> *LayerLabelClicked = new TangibleEvent<LayerLabelClicked>();

		/// <summary>
		/// Fired when label preview for particular label category is clicked
		/// </summary>
		TangibleEvent<LayerLabelCategoryClicked> *LayerLabelCategoryClicked = new TangibleEvent<LayerLabelCategoryClicked>();

		/// <summary>
		/// Fired when labels icon for the layer is clicked
		/// </summary>
		TangibleEvent<LayerLabelsEventArguments> *LayerLabelsClicked = new TangibleEvent<LayerLabelsEventArguments>();

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
	protected:
		void FireLayerVisibleChanged(int Handle, bool NewState, bool &Cancel);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireGroupPositionChanged(int Handle);

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireGroupAdded(int Handle);

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireGroupRemoved(int Handle);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerPositionChanged(int Handle);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerSelected(int Handle);

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerAdded(int Handle);

		//Christian Degrassi 2010-02-25: This fixes issue 1622
		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerRemoved(int Handle);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLegendClick(MouseButtons button, Point Location);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireGroupMouseUp(int Handle, MouseButtons button);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireGroupMouseDown(int Handle, MouseButtons button);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireGroupDoubleClick(int Handle);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerMouseUp(int Handle, MouseButtons button);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerMouseDown(int Handle, MouseButtons button);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireTileLayerDoubleClick(int X, int Y);

		/// <summary>
		/// Sends event to any listeners
		/// </summary>
		void FireLayerDoubleClick(int Handle);

		/// <summary>
		/// Raise GroupCheckboxClicked event if any listeners are attached.
		/// </summary>
		void FireGroupCheckboxClicked(int Handle, VisibleStateEnum State);

		/// <summary>
		/// Raise GroupExpandedChanged event if any listeners are attached.
		/// </summary>
		void FireGroupExpandedChanged(int Handle, bool Expanded);

		/// <summary>
		/// Raise LayerCheckboxClicked event if any listeners are attached.
		/// </summary>
		void FireLayerCheckboxClicked(int Handle, bool NewState);

		/// <summary>
		/// Raises LayerColorboxClicked event if any listeners are attached
		/// </summary>
		void FireLayerColorboxClicked(int Handle);

		/// <summary>
		/// Raises LayerCategoryClicked event if any listeners are attached
		/// </summary>
		void FireLayerCategoryClicked(int Handle, int Category);

		/// <summary>
		/// Raises LayerChartClicked event if any listeners are attached
		/// </summary>
		void FireLayerChartClicked(int Handle);

		/// <summary>
		/// Raises LayerChartFieldClicked event if any listeners are attached
		/// </summary>
		void FireLayerChartFieldClicked(int Handle, int Field);

		/// <summary>
		/// Raises LayerLabelClicked event if any listeners are attached
		/// </summary>
		void FireLayerLabelClicked(int Handle);

		/// <summary>
		/// Raises LayerLabelClicked event if any listeners are attached
		/// </summary>
		void FireLayerLabelCategoryClicked(int Handle, int Category);

		/// <summary>
		/// Raises LayerLabelsClicked event if any listeners are attached
		/// </summary>
		void FireLayerLabelsClicked(int Handle);

//		#endregion "Events"

	private:
		System::ComponentModel::IContainer *components;

		/// <summary>
		/// This is the constructor for the <c>Legend</c> control.
		/// </summary>
	public:
		Legend();

		/// <summary>
		/// Destructor for the legend
		/// </summary>
		/// <param name="disposing"></param>
	private:
		void Dispose(bool disposing);

//		#region Component Designer generated code

		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent();

//		#endregion Component Designer generated code

		/// <summary>
		/// Toggles the layer preview visiblity in the legend
		/// </summary>
		/// <returns></returns>
	public:
		bool getShowLabels() const;
		void setShowLabels(bool value);

		/// <summary>
		/// Gets the Menu for manipulating Groups
		/// </summary>
		LegendControl::Groups *getGroups() const;

		/// <summary>
		/// Gets the Menu for manipulating Layers (without respect to groups)
		/// </summary>
		LegendControl::Layers *getLayers() const;

		/// <summary>
		/// Adds a group to the list of all groups
		/// </summary>
		/// <param name="Name">Caption shown in legend</param>
		/// <returns>Handle to the Group on success, -1 on failure</returns>
	protected:
		int AddGroup(const std::wstring &Name);

		/// <summary>
		/// Adds a group to the list of all groups
		/// </summary>
		/// <param name="Name">Caption shown in legend</param>
		/// <param name="Position">0-Based index of the new Group</param>
		/// <returns>Handle to the Group on success, -1 on failure</returns>
		int AddGroup(const std::wstring &Name, int Position);

		/// <summary>
		/// Gets or Sets the background color of the selected layer within the legend
		/// </summary>
	public:
		Color getSelectedColor() const;
		void setSelectedColor(Color value);

		/// <summary>
		/// Gets or Sets the background color of the selected layer within the legend
		/// </summary>
		bool getShowGroupFolders() const;
		void setShowGroupFolders(bool value);

		/// <summary>
		/// Removes a group from the list of groups
		/// </summary>
		/// <param name="Handle">Handle of the group to remove</param>
		/// <returns>True on success, False otherwise</returns>
	protected:
		bool RemoveGroup(int Handle);

		/// <summary>
		/// Removes a layer from the list of layers
		/// </summary>
		/// <param name="LayerHandle">Handle of layer to be removed</param>
		/// <returns>True on success, False otherwise</returns>
		bool RemoveLayer(int LayerHandle);

	private:
		void UpdateGroupPositions();

		Group *CreateGroup(const std::wstring &caption, int Position);

		void DrawBox(Graphics *DrawTool, Rectangle rect, Color LineColor);

		void DrawBox(Graphics *DrawTool, Rectangle rect, Color LineColor, Color BackColor);

		void SwapBuffers();

		void SwapBuffers(Image *BackBuffer);

		void SwapBuffers(Image *BackBuffer, Graphics *FrontBuffer);

		void SwapBuffers(Image *BackBuffer, Image *FrontBuffer);

		/// <summary>
		/// Draws a group onto a give graphics object (surface)
		/// </summary>
		/// <param name="DrawTool">Graphics object with which to draw</param>
		/// <param name="grp">Group to be drawn</param>
		/// <param name="bounds">Clipping boundaries for this group</param>
		/// <param name="IsSnapshot">Drawing is handled in special way if this is a Snapshot</param>
	protected:
		void DrawGroup(Graphics *DrawTool, Group *grp, Rectangle bounds, bool IsSnapshot);

	private:
		void DrawText(Graphics *DrawTool, const std::wstring &text, Rectangle rect, Font *font, Color penColor);

		void DrawText(Graphics *DrawTool, const std::wstring &text, Rectangle rect, Font *font);

		/// <summary>
		/// Gets or Sets the Selected layer within the legend
		/// </summary>
	public:
		int getSelectedLayer() const;

		void setSelectedLayer(int value);

		/// <summary>
		/// Adds a layer to the topmost Group
		/// </summary>
		/// <param name="newLayer">object to be added as new layer</param>
		/// <param name="Visible">Should this layer to be visible?</param>
		/// <param name="TargetGroupHandle">Handle of the group into which this layer should be added</param>
		/// <returns>Handle to the Layer on success, -1 on failure</returns>
	protected:
		int AddLayer(std::any newLayer, bool Visible, int TargetGroupHandle);

		/// <summary>
		/// Adds a layer to the map, optionally placing it above the currently selected layer (otherwise at top of layer list).
		/// </summary>
		/// <param name="newLayer">The object to add (must be a supported Layer type)</param>
		/// <param name="Visible">Whether or not the layer is visible upon adding it</param>
		/// <param name="PlaceAboveCurrentlySelected">Whether the layer should be placed above currently selected layer, or at top of layer list.</param>
		/// <returns>Handle of the newly added layer, -1 on failure</returns>
		int AddLayer(std::any newLayer, bool Visible, bool PlaceAboveCurrentlySelected);

		/// <summary>
		/// Adds a layer to the topmost Group
		/// </summary>
		/// <param name="newLayer">object to be added as new layer</param>
		/// <param name="Visible">Should this layer to be visible in the map?</param>
		/// <param name="TargetGroupHandle">Handle of the group into which this layer should be added</param>
		/// <param name="LegendVisible">Should this layer be visible in the legend?</param>
		/// <returns>Handle to the Layer on success, -1 on failure</returns>
		int AddLayer(std::any newLayer, bool Visible, int TargetGroupHandle, bool LegendVisible);

		/// <summary>
		/// Adds a layer to the topmost Group
		/// </summary>
		/// <param name="newLayer">object to be added as new layer</param>
		/// <param name="Visible">Should this layer to be visible?</param>
		/// <returns>Handle to the Layer on success, -1 on failure</returns>
		int AddLayer(std::any newLayer, bool Visible);

	private:
		Layer *CreateLayer(int Handle, std::any newLayer);

		/// <summary>
		/// Gets a snapshot of all layers within the legend
		/// </summary>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
	public:
		System::Drawing::Bitmap *Snapshot();

		/// <summary>
		/// Gets a snapshot of all layers within the legend
		/// </summary>
		/// <param name="imgWidth">Width in pixels of the desired Snapshot</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		System::Drawing::Bitmap *Snapshot(int imgWidth);

		/// <summary>
		/// Gets a snapshot of all layers within the legend
		/// </summary>
		/// <param name="VisibleLayersOnly">Only visible layers used in Snapshot?</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		System::Drawing::Bitmap *Snapshot(bool VisibleLayersOnly);

		/// <summary>
		/// Gets a snapshot of all layers within the legend with specified font.
		/// </summary>
		/// <param name="VisibleLayersOnly">Only visible layers used in Snapshot?</param>
		/// <param name="useFont">Which font to use for legend text?</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		System::Drawing::Bitmap *Snapshot(bool VisibleLayersOnly, Font *useFont);

		/// <summary>
		/// Gets a snapshot of all layers within the legend with specified font and width.
		/// </summary>
		/// <param name="VisibleLayersOnly">Only visible layers used in Snapshot?</param>
		/// <param name="imgWidth">Width of the image.</param>
		/// <param name="useFont">Which font to use for legend text?</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		System::Drawing::Bitmap *Snapshot(bool VisibleLayersOnly, int imgWidth, Font *useFont);

		/// <summary>
		/// Gets a snapshot of all layers within the legend with specified font and width.
		/// </summary>
		/// <param name="VisibleLayersOnly">Only visible layers used in Snapshot?</param>
		/// <param name="imgWidth">Width of the image.</param>
		/// <param name="useFont">Which font to use for legend text?</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		System::Drawing::Bitmap *Snapshot(bool VisibleLayersOnly, int imgWidth, Font *useFont, Color foreColor);


		/// <summary>
		/// Gets a snapshot of all layers within the legend
		/// </summary>
		/// <param name="VisibleLayersOnly">Only visible layers used in Snapshot?</param>
		/// <param name="imgWidth">Width in pixels of the desired Snapshot</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		System::Drawing::Bitmap *Snapshot(bool VisibleLayersOnly, int imgWidth);

		/// <summary>
		/// Gets a snapshot of a specific layer
		/// </summary>
		/// <param name="LayerHandle">Handle of the requested layer</param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
	protected:
		System::Drawing::Bitmap *LayerSnapshot(int LayerHandle);

		/// <summary>
		/// Gets a snapshot of a specific layer
		/// </summary>
		/// <param name="LayerHandle">Handle of the requested layer</param>
		/// <param name="imgWidth"></param>
		/// <returns>Bitmap if successful, null (nothing) otherwise</returns>
		Bitmap *LayerSnapshot(int LayerHandle, int imgWidth);

	public:
		bool HasTransparency(std::any newLayer);

	private:
		eLayerType GetLayerType(std::any newLayer);

		/// <summary>
		/// Gets or Sets the MapWinGIS.Map associated with this legend control
		/// Note: This property must be set before manipulating layers
		/// </summary>
	public:
		MapWinGIS::Map *getMap() const;
		void setMap(MapWinGIS::Map *value);

		/// <summary>
		/// Tells you if a group exists with the specified handle
		/// </summary>
		/// <param name="Handle">Handle of the group to check</param>
		/// <returns>True if the Group extists, False otherwise</returns>
	protected:
		bool IsValidGroup(int Handle);

		/// <summary>
		/// Finds a layer given the handle
		/// </summary>
		/// <param name="Handle">Handle of the layer to find</param>
		/// <param name="GroupIndex">ByRef parameter that receives the index to the containing group</param>
		/// <param name="LayerIndex">ByRef parameter that receives the index of the Layer within the group</param>
		/// <returns>Layer on success, null (nothing) otherwise</returns>
		Layer *FindLayerByHandle(int Handle, int &GroupIndex, int &LayerIndex);

		/// <summary>
		/// Finds a layer by handle
		/// </summary>
		/// <param name="Handle">Handle of the layer to lookup</param>
		/// <returns>Layer if Successful, null (nothing) otherwise</returns>
		Layer *FindLayerByHandle(int Handle);

	private:
		void DrawCheckBox(Graphics *DrawTool, int ItemTop, int ItemLeft, bool DrawCheck, bool DrawGrayBackground);

		/// <summary>
		/// Draws picture in the legend. Picture can be either an image or an icon
		/// </summary>
		void DrawPicture(Graphics *DrawTool, int PicLeft, int PicTop, int PicWidth, int PicHeight, std::any picture);

		/// <summary>
		/// Expansion box with plus or minus sign
		/// </summary>
		/// <param name="DrawTool"></param>
		/// <param name="ItemTop"></param>
		/// <param name="ItemLeft"></param>
		/// <param name="Expanded"></param>
		void DrawExpansionBox(Graphics *DrawTool, int ItemTop, int ItemLeft, bool Expanded);

		/// <summary>
		/// Locks the Legend, stopping it from redrawing until it is unlocked.
		/// Use this as a way of adding multiple layers without redrawing between each layer being added.
		/// Make sure to Unlock the Legend when done.
		/// </summary>
	public:
		void Lock();

		/// <summary>
		/// Unlocks the legend.  See Lock() function for description
		/// </summary>
		void Unlock();

		/// <summary>
		/// Provides a high-quality snapshot with adjustable resolution and number of columns.
		/// </summary>
		/// <param name="LayerHandle">Layer handle.</param>
		/// <param name="Width">Desired width of image.</param>
		/// <param name="Columns">Number of desired columns.</param>
		/// <param name="FontFamily">Font family to use, e.g. "Arial"</param>
		/// <param name="MinFontSize">Min font size - will start from here and increae until used all width.</param>
		/// <param name="MaxFontSize">Max font size - will go no higher than this.</param>
		/// <param name="UnderlineLayerTitles">Underline the main layer titles?</param>
		/// <param name="BoldLayerTitles">Make the main layer titles bold?</param>
		/// <returns></returns>
		/// Chris Michaelis, January 2008
		System::Drawing::Bitmap *SnapshotHQ(int LayerHandle, int Width, int Columns, const std::wstring &FontFamily, int MinFontSize, int MaxFontSize, bool UnderlineLayerTitles, bool BoldLayerTitles);

		//BM Wrote this stuff to allow getting a single color patch from the reports interface
		//May. 18, 2009
		void DrawHQLayerSymbolBreaks(Graphics *g, int LayerHandle, int category, int CurTop, int CurLeft, int Width, int Height);

	private:
		void DrawHQLayerSymbol(Graphics *g, Layer *lyr, int Left, int Top, int Dimension);

		/// <summary>
		/// Drawing procedure for the new symbology
		/// </summary>
		/// <param name="DrawTool"></param>
		/// <param name="lyr"></param>
		/// <param name="bounds"></param>
		/// <param name="IsSnapshot"></param>
	protected:
		void DrawLayerExt(Graphics *DrawTool, Layer *lyr, Rectangle bounds, bool IsSnapshot);

		/// <summary>
		/// Draws a layer onto a given graphics surface
		/// </summary>
		/// <param name="DrawTool">Graphics surface (object) onto which the give layer should be drawn</param>
		/// <param name="lyr">Layer object to be drawn</param>
		/// <param name="bounds">Rectangle oulining the allowable draw area</param>
		/// <param name="IsSnapshot">Drawing is done differently when it is a snapshot we are takeing of this layer</param>
		void DrawLayer(Graphics *DrawTool, Layer *lyr, Rectangle bounds, bool IsSnapshot);

		/// <summary>
		/// Draws color scheme (categories) for the shapefile layer
		/// </summary>
	private:
		void DrawShapefileCategories(Graphics *DrawTool, Layer *layer, Rectangle bounds, bool IsSnapshot);

		/// <summary>
		/// Draws shapefile category in specified location
		/// </summary>
		/// <param name="options">Options to use for drawing</param>
		/// <param name="type">Shapefile type</param>
		void DrawShapefileCategory(Graphics *DrawTool, MapWinGIS::ShapeDrawingOptions *options, LegendControl::Layer *layer, Rectangle bounds, int top, const std::wstring &name, int maxWidth, int index);

		/// <summary>
		/// Draws shapefile category. It's asumed here that GetHDC and ReleaseHDC calls are made by caller
		/// </summary>
		void DrawShapefileCategorySymbology(Graphics *DrawTool, MapWinGIS::ShapeDrawingOptions *options, LegendControl::Layer *layer, Rectangle bounds, int top, int maxWidth, int index, std::any hdc);

		/// <summary>
		/// Draw the text for the shapefile category
		/// </summary>
		void DrawShapefileCategoryText(Graphics *DrawTool, MapWinGIS::ShapeDrawingOptions *options, LegendControl::Layer *layer, Rectangle bounds, int top, const std::wstring &name, int maxWidth, int index);

		System::Drawing::Drawing2D::HatchStyle GetHatchStyle(MapWinGIS::tkFillStipple *stip);

		/// <summary>
		/// Drawing icon for the new symbology
		/// </summary>
		/// <param name="DrawTool"></param>
		/// <param name="LayerType"></param>
		/// <param name="TopPos"></param>
		/// <param name="LeftPos"></param>
		/// <param name="FillColor"></param>
		/// <param name="OutlineColor"></param>
		/// <param name="LayerHandle"></param>
		void DrawLayerSymbolNew(Graphics *DrawTool, Layer *layer, int TopPos, int LeftPos);

		/// <summary>
		/// Drawing icon for the old symbology
		/// </summary>
		/// <param name="DrawTool"></param>
		/// <param name="LayerType"></param>
		/// <param name="TopPos"></param>
		/// <param name="LeftPos"></param>
		/// <param name="FillColor"></param>
		/// <param name="OutlineColor"></param>
		/// <param name="LayerHandle"></param>
		void DrawLayerSymbol(Graphics *DrawTool, eLayerType LayerType, int TopPos, int LeftPos, Color FillColor, Color OutlineColor, int LayerHandle);

		void DrawLayerSymbolHQ(Graphics *g, Layer *lyr, int Left, int Top, int Dimension, Color FillColor, Color OutlineColor);

		/// <summary>
		/// Control is being resized
		/// </summary>
	protected:
		void OnResize(System::EventArgs *e) override;

		/// <summary>
		/// Locates the group that was clicked on in the legend, based on the coordinate within the legend (0,0) being top left of legend)
		/// </summary>
		/// <param name="point">The point inside of the legend that was clicked.</param>
		/// <param name="InCheckbox">(by reference/out) Indicates whether a group visibilty check box was clicked.</param>
		/// <param name="InExpandbox">(by reference/out) Indicates whether the expand box next to a group was clicked.</param>
		/// <returns>Returns the group that was clicked on or null/nothing.</returns>
	public:
		Group *FindClickedGroup(Point point, bool &InCheckbox, bool &InExpandbox);

		/// <summary>
		/// Locates the layer that was clicked on in the legend, based on the coordinate within the legend (0,0) being top left of legend)
		/// </summary>
		/// <param name="point">The point inside of the legend that was clicked.</param>
		/// <param name="InCheckBox">(by reference/out) Indicates whether a layer visibilty check box was clicked.</param>
		/// <param name="InExpansionBox">(by reference/out) Indicates whether the expand box next to a layer was clicked.</param>
		/// <returns>Returns the group that was clicked on or null/nothing.</returns>
		Layer *FindClickedLayer(Point point, bool &InCheckBox, bool &InExpansionBox);

		/// <summary>
		///
		/// </summary>
		/// <param name="element"></param>
		/// <returns></returns>
		Layer *FindClickedLayer(Point point, ClickedElement *&Element);

		/// <summary>
		/// Locates the layer that was clicked on in the legend, based on the coordinate within the legend (0,0) being top left of legend)
		/// </summary>
		/// <param name="point">The point inside of the legend that was clicked.</param>
		/// <param name="InCheckBox">(by reference/out) Indicates whether a layer visibilty check box was clicked.</param>
		/// <param name="InExpansionBox">(by reference/out) Indicates whether the expand box next to a layer was clicked.</param>
		/// <param name="ContainingGroupIndex">(by reference/out) Indicates the group ID of the layer that was clicked, if any.</param>
		/// <param name="CategoryIndex">(by reference/out) The index of category that was clicked (-1 by default)</param>
		/// <returns>Returns the group that was clicked on or null/nothing.</returns>
		//public Layer FindClickedLayer(Point point,out bool InCheckBox,out bool InExpansionBox, out bool InColorBox, out bool InCharts,
		//                              out int ContainingGroupIndex, out int CategoryIndex, out int ChartFieldIndex)
		//{
		//    int GroupCount = m_AllGroups.Count;
		//    int LayerCount;

		//    InCheckBox = InExpansionBox = InColorBox = InCharts = false;
		//    ContainingGroupIndex = -1;
		//    CategoryIndex = -1;
		//    ChartFieldIndex = - 1;

		//    Layer lyr = null;
		//    Group grp = null;

		//    int CurLeft =0,
		//        CurTop =0,
		//        CurWidth =0,
		//        CurHeight =0;
		//    Rectangle bounds;

		//    for (int i = 0; i < GroupCount; i++)
		//    {
		//        grp = (Group)m_AllGroups[i];

		//        if(grp.Expanded == false)
		//            continue;

		//        LayerCount = grp.Layers.Count;

		//        for(int j = 0; j < LayerCount; j++)
		//        {
		//            lyr = (Layer)grp.Layers[j];

		//            //see if we are inside the current Layer
		//            CurLeft = Constants.LIST_ITEM_INDENT;
		//            CurTop = lyr.Top;
		//            CurWidth = this.Width - CurLeft - Constants.ITEM_RIGHT_PAD;
		//            CurHeight = lyr.Height;
		//            bounds = new Rectangle(CurLeft,CurTop,CurWidth,CurHeight);

		//            if( bounds.Contains(point))
		//            {
		//                //we are inside the Layer boundaries,
		//                //but we need to narrow down the search
		//                ContainingGroupIndex = i;

		//                //check to see if in the check box
		//                CurLeft = Constants.LIST_ITEM_INDENT + Constants.CHECK_LEFT_PAD + 1;
		//                CurTop = lyr.Top + Constants.CHECK_TOP_PAD + 1;
		//                CurWidth = Constants.CHECK_BOX_SIZE-1;
		//                CurHeight = Constants.CHECK_BOX_SIZE-1;
		//                bounds = new Rectangle(CurLeft,CurTop,CurWidth,CurHeight);

		//                if(bounds.Contains(point))
		//                {
		//                    //we are in the check box
		//                    InCheckBox = true;
		//                    return lyr;
		//                }
		//                else
		//                {
		//                    //check to see if we are in the expansion box for this item
		//                    CurLeft = Constants.LIST_ITEM_INDENT + Constants.EXPAND_BOX_LEFT_PAD + 1;
		//                    CurTop = lyr.Top + Constants.EXPAND_BOX_TOP_PAD + 1;
		//                    CurWidth = Constants.EXPAND_BOX_SIZE;
		//                    CurHeight = Constants.EXPAND_BOX_SIZE;
		//                    bounds = new Rectangle(CurLeft,CurTop,CurWidth,CurHeight);

		//                    if (m_Map.VersionNumber == 0 || (lyr.Type == eLayerType.Image || lyr.Type == eLayerType.Grid))
		//                    {
		//                        if (bounds.Contains(point) == true && (lyr.ColorLegend.Count > 0 || lyr.ExpansionBoxForceAllowed ||
		//                                                               (lyr.HatchingScheme != null && lyr.HatchingScheme.NumHatches() > 0) ||
		//                                                               (lyr.PointImageScheme != null && lyr.PointImageScheme.NumberItems > 0)))
		//                        {
		//                            //We are in the Expansion box
		//                            InExpansionBox = true;
		//                            return lyr;
		//                        }
		//                        else
		//                        {
		//                            //we aren't in the checkbox or the expansion box
		//                            return lyr;
		//                        }
		//                    }
		//                    else if (m_Map.VersionNumber == 1)
		//                    {
		//                        MapWinGIS.Shapefile sf = m_Map.get_GetObject(lyr.Handle) as MapWinGIS.Shapefile;
		//                        if (bounds.Contains(point))
		//                        {
		//                            //We are in the Expansion box
		//                            InExpansionBox = true;
		//                            return lyr;
		//                        }
		//                        else
		//                        {
		//                            // check to see if we are in the default color box
		//                            CurHeight = lyr.get_CategoryHeight(sf.DefaultDrawingOptions);
		//                            CurWidth = lyr.get_CategoryWidth(sf.DefaultDrawingOptions);
		//                            CurTop = lyr.Top + Constants.ITEM_HEIGHT + 2;
		//                            CurLeft = Constants.LIST_ITEM_INDENT + Constants.TEXT_LEFT_PAD;
		//                            if (CurWidth != Constants.ICON_WIDTH)
		//                            {
		//                                CurLeft -= ((CurWidth - Constants.ICON_WIDTH) / 2);
		//                            }
		//                            bounds = new Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

		//                            if (bounds.Contains(point))
		//                            {
		//                                InColorBox = true;
		//                                return lyr;
		//                            }
		//                            else
		//                            {
		//                                CurLeft = Constants.LIST_ITEM_INDENT + Constants.TEXT_LEFT_PAD;
		//                                CurTop = lyr.Top + Constants.ITEM_HEIGHT + 2;   // name
		//                                CurTop += CurHeight + 2;                        // default symbology
		//                                CurTop += Constants.CS_ITEM_HEIGHT + 2;         // categories caption

		//                                for (int cat = 0; cat < sf.Categories.NumCategories; cat++)
		//                                {
		//                                    MapWinGIS.ShapeDrawingOptions options = sf.Categories.get_Item(cat).DrawingOptions;
		//                                    CurWidth = lyr.get_CategoryWidth(options);
		//                                    CurHeight = lyr.get_CategoryHeight(options);
		//                                    bounds = new Rectangle(CurLeft, CurTop, CurWidth, CurHeight);

		//                                    CurTop += CurHeight;

		//                                    if (bounds.Contains(point))
		//                                    {
		//                                        InColorBox = true;
		//                                        CategoryIndex = cat;
		//                                        return lyr;
		//                                    }
		//                                }

		//                                //we aren't in the checkbox, expansion box or colorbox
		//                                return lyr;
		//                            }
		//                        }
		//                    }
		//                }
		//            }
		//        }
		//    }
		//    return null;
		//}

		/// <summary>
		/// Gets whether or not the legend is locked.  See Lock() function for description
		/// </summary>
		bool getLocked() const;

		/// <summary>
		/// Gets the number of groups that exist in the legend
		/// </summary>
	protected:
		int getNumGroups() const;

		/// <summary>
		/// Redraw the Legend if not locked - See 'Locked' Property for more details
		/// </summary>
		void Redraw();

	public:
		void FullRedraw();

		/// <summary>
		/// Clears all layers
		/// </summary>
	protected:
		void ClearLayers();

		/// <summary>
		/// Clears all groups
		/// </summary>
		void ClearGroups();

	private:
		int CalcTotalDrawHeight(bool UseExpandedHeight);

		void RecalcItemPositions();

		void DrawNextFrame();

		/// <summary>
		/// The Control is being redrawn
		/// </summary>
		/// <param name="e"></param>
	protected:
		void OnPaint(System::Windows::Forms::PaintEventArgs *e) override;

		/// <summary>
		/// the background of the control is to be redrawn
		/// </summary>
		/// <param name="e"></param>
		void OnPaintBackground(System::Windows::Forms::PaintEventArgs *e) override;

	private:
		void HandleLeftMouseDown(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		void HandleRightMouseDown(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		void HandleRightMouseUp(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		void Legend_MouseDown(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		void HandleLeftMouseUp(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		bool IsValidIndex(ArrayList *list, int index);

		void UpdateMapLayerPositions();

		void Legend_MouseUp(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		void Legend_MouseMove(std::any sender, System::Windows::Forms::MouseEventArgs *e);

		void DrawDragLine(int GrpIndex, int LyrIndex);

		void FindDropLocation(int YPosition);

		//Christian Degrassi 2010-03-12: Method refactored to fix issues 1642
		/// <summary>
		/// Move a layer to a new location and/or group
		/// </summary>
		/// <param name="TargetGroupHandle">Handle of group into which to move the layer</param>
		/// <param name="LayerHandle">Handle of layer to move</param>
		/// <param name="NewPos">0-based index into list of layers within target group</param>
		/// <returns>True on success, False otherwise</returns>
		//protected internal bool MoveLayer( int TargetGroupHandle, int LayerHandle, int NewPos)
		//{
		//    Group SrcGrp = null,
		//        TargetGrp = null;
		//    int SrcGroupIndex = 0, LayerIndex = 0 ;

		//    int OldMapPos = m_Map.get_LayerPosition(LayerHandle);

		//    Layer lyr = null;
		//    lyr = FindLayerByHandle(LayerHandle,out SrcGroupIndex,out LayerIndex);

		//    if(lyr == null)
		//    {
		//        globals.LastError = "Invalid Layer Handle";
		//        return false;
		//    }

		//    SrcGrp = m_GroupManager[SrcGroupIndex];
		//    TargetGrp = m_GroupManager.ItemByHandle(TargetGroupHandle);

		//    if(TargetGrp == null)
		//    {
		//        globals.LastError = "Invalid Handle (TargetGroupHandle)";
		//        return false;
		//    }

		//    if(SrcGrp.Handle != TargetGrp.Handle)
		//    {
		//        SrcGrp.Layers.RemoveAt(LayerIndex);

		//        if(NewPos >= TargetGrp.Layers.Count)
		//            TargetGrp.Layers.Add(lyr);
		//        else if (NewPos <= 0)
		//            TargetGrp.Layers.Insert(0,lyr);
		//        else
		//            TargetGrp.Layers.Insert(NewPos,lyr);

		//        SrcGrp.RecalcHeight();
		//        TargetGrp.RecalcHeight();
		//        m_SelectedGroupHandle = TargetGrp.Handle;

		//        TargetGrp.UpdateGroupVisibility();
		//        SrcGrp.UpdateGroupVisibility();
		//    }
		//    else
		//    {
		//        if(LayerIndex == NewPos)
		//            return true;

		//        //				if(NewPos > LayerIndex)
		//        //				{
		//        //					if(NewPos >= SrcGrp.Layers.Count)
		//        //						SrcGrp.Layers.Add(lyr);
		//        //					else if (NewPos <= 0)
		//        //						SrcGrp.Layers.Insert(0,lyr);
		//        //					else
		//        //						SrcGrp.Layers.Insert(NewPos,lyr);
		//        //					SrcGrp.Layers.RemoveAt(LayerIndex);
		//        //				}
		//        //				else
		//        //{
		//        SrcGrp.Layers.RemoveAt(LayerIndex);
		//        if(NewPos >= SrcGrp.Layers.Count)
		//            SrcGrp.Layers.Add(lyr);
		//        else if (NewPos <= 0)
		//            SrcGrp.Layers.Insert(0,lyr);
		//        else
		//            SrcGrp.Layers.Insert(NewPos,lyr);
		//        //}

		//        SrcGrp.RecalcHeight();
		//        SrcGrp.UpdateGroupVisibility();

		//    }

		//    UpdateMapLayerPositions();

		//    int NewMapPos = m_Map.get_LayerPosition(LayerHandle);

		//    if(OldMapPos != NewMapPos)
		//    {
		//        int CurHandle, CurPos, EndPos;
		//        CurPos = Math.Min(OldMapPos,NewMapPos);
		//        EndPos = Math.Max(OldMapPos,NewMapPos);

		//        while(CurPos <= EndPos)
		//        {
		//            CurHandle = m_Map.get_LayerHandle(CurPos);
		//            FireLayerPositionChanged(CurHandle);
		//            CurPos += 1;
		//        }
		//    }

		//    Redraw();
		//    return true;

		//}

		/// <summary>
		/// Handles Layer position changes within groups
		/// </summary>
		/// <param name="Lyr">The Layer being moved</param>
		/// <param name="SourceGroup">The Source group</param>
		/// <param name="DestinationGroup">The Destination group. Can be the same as the Source</param>
		/// <param name="TargetPosition">The target position within a group</param>
		/// <returns></returns>
		void ChangeLayerPosition(int CurrentPositionInGroup, Group *SourceGroup, int TargetPositionInGroup, Group *DestinationGroup);

		//Christian Degrassi 2010-03-12: Refactored method to fix issues 1642
		/// <summary>
		/// Move a layer to a new location and/or group
		/// </summary>
		/// <param name="TargetGroupHandle">Handle of group into which to move the layer</param>
		/// <param name="LayerHandle">Handle of layer to move</param>
		/// <param name="NewPos">0-based index into list of layers within target group</param>
		/// <returns>True if Layer position has changed, False otherwise</returns>
	protected:
		bool MoveLayer(int TargetGroupHandle, int LayerHandle, int TargetPositionInGroup);

		/// <summary>
		/// Moves a group to a new location
		/// </summary>
		/// <param name="GroupHandle">Handle of group to move</param>
		/// <param name="NewPos">0-Based index of new location</param>
		/// <returns>True on success, False otherwise</returns>
		bool MoveGroup(int GroupHandle, int NewPos);

	private:
		void Legend_DoubleClick(std::any sender, System::EventArgs *e);

		void DrawTransparentPatch(Graphics *DrawTool, int TopPos, int LeftPos, int BoxHeight, int BoxWidth, Color OutlineColor, bool DrawOutline);

		void DrawColorPatch(Graphics *DrawTool, Color StartColor, Color EndColor, int TopPos, int LeftPos, int BoxHeight, int BoxWidth, Color OutlineColor, bool DrawOutline);

		void DrawColorPatch(Graphics *DrawTool, Color StartColor, Color EndColor, int TopPos, int LeftPos, int BoxHeight, int BoxWidth, Color OutlineColor, bool DrawOutline, eLayerType LayerType);

		void vScrollBar_Scroll(std::any sender, System::Windows::Forms::ScrollEventArgs *e);

		/// <summary>
		/// handles mouse wheel event
		/// </summary>
		/// <param name="e"></param>
	protected:
		void OnMouseWheel(System::Windows::Forms::MouseEventArgs *e) override;
	};

	/// <summary>
	/// The element of legend that was clicked
	/// </summary>
	class ClickedElement
	{
	public:
		bool ColorBox = false;
		bool CheckBox = false;
		bool ExpansionBox = false;
		bool Charts = false;
		bool Label = false;
		bool LabelsIcon = false;
		int ChartFieldIndex = -1;
		int CategoryIndex = -1;
		int GroupIndex = -1;

		void Nullify();
	};

	/// <summary>
	/// Elements of the layer representation in the legend
	/// </summary>
	enum class LayerElementType
	{
		None = 0,
		Name = 1,
		Symbol = 2,
		Label = 3,
		CategoriesCaption = 4,
		CategoryName = 5,
		ChartsCaption = 7,
		Charts = 8,
		ChartField = 9,
		ChartFieldName = 10,
	};

	/// <summary>
	/// The layer element, holding position and size of elements
	/// </summary>
	class LayerElement
	{
	public:
		LayerElementType ElementType = LayerElementType::None;
		int Index = -1; // of category or field
		std::wstring Text = std::wstring::Empty; // associated text (name or caption)
		// dimensions for easy click text
		int Top = 0;
		int Left = 0;
		int Width = 0;
		int Height = 0;

		LayerElement(LayerElementType type, int top, int left, int width, int height);

		LayerElement(LayerElementType type, Rectangle rect, const std::wstring &text, int index);

		LayerElement(LayerElementType type, Rectangle rect);

		LayerElement(LayerElementType type, Rectangle rect, int index);

		LayerElement(LayerElementType type, Rectangle rect, const std::wstring &text);
	};
}
