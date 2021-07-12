#pragma once

#include <string>
#include <vector>
#include <any>

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace MapWindow { namespace Interfaces { class StatusBarItem; } }
namespace MapWindow { namespace Interfaces { class IPlugin; } }
namespace MapWindow { namespace Interfaces { class ShapefileFillStippleScheme; } }
namespace MapWindow { namespace Interfaces { class ShapefilePointImageScheme; } }
namespace MapWindow { namespace Interfaces { class Reports; } }
namespace MapWindow { namespace Interfaces { class UIPanel; } }
namespace MapWindow { namespace Interfaces { class UserInteraction; } }
namespace MapWindow { namespace Interfaces { class IGisToolBox; } }
namespace MapWindow { namespace Interfaces { class IProjectionDatabase; } }
namespace MapWindow { namespace Interfaces { class IGisTool; } }
namespace MapWindow { namespace Interfaces { class IGisToolboxGroup; } }
namespace MapWindow { namespace Interfaces { class IGisTools; } }
namespace MapWindow { namespace Interfaces { class IGisToolboxGroups; } }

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
//1/25/2005 Added additional interface elements needed to support 3.1 plug-ins (dpa)
//7/11/2005 cdm - added some custom window title properties.
//05/15/2007 Tom Shanley (tws) added SaveShapeSettings property to control save of shape-level formatting
//08/28/2008 Jiri Kadlec (jk) added nautical miles, acres and hectares to the UnitOfMeasure enumeration
//03/11/2011 Paul Meems Added some missing methods
//7/28/2011 Teva Veluppillai Addedd MapWindowVersion method.
//7/28/2011 Teva Veluppillai Addedd FloatingScalebar
//8/1/2011 Teva Veluppillai Added the ShowRedarwSpeed
//********************************************************************************************************


namespace MapWindow
{
	namespace Interfaces
	{
		/// <summary>
		/// A function that is called upon close of a panel. The
		/// name (caption) of the closed panel is passed into the
		/// OnPanelClose function.
		/// </summary>
		using OnPanelClose = std::function<void (const std::wstring &caption)>;

		/// <summary>
		/// Button constants for vb6 compatibility.
		/// </summary>
		enum class vb6Buttons
		{
			/// <summary>Left mouse button</summary>
			Left = 1,
			/// <summary>Right mouse button</summary>
			Right = 2,
			/// <summary>Middle mouse button.</summary>
			Middle = 3
		};

		/// <summary>
		/// Defines the operation that will be used to update the existing selection
		/// </summary>
		enum class SymbologyBehavior
		{
			RandomOptions = 0, // options set by ocx are used
			DefaultOptions = 1, // options are loaded from .mwsymb or .mwsr files
			UserPrompting = 2, // user will be asked to choose the options from the list
		};

		/// <summary>
		/// Defines types of behaviors when a projection for an layer being added is different from project one
		/// </summary>
		enum class ProjectionMismatchBehavior
		{
			IgnoreMismatch = 0,
			Reproject = 1,
			SkipFile = 2,
		};

		/// <summary>
		/// Defines types of behaviors when there is no projection for a layer being added, but the project has one
		/// </summary>
		enum class ProjectionAbsenceBehavior
		{
			AssignFromProject = 0,
			IgnoreAbsence = 1,
			SkipFile = 2,
		};

		/// <summary>
		/// Defines indices of icons used inside geoprocessing toobox
		/// </summary>
		enum class ToolboxIcons
		{
			FolderClose = 0,
			FolderOpen = 1,
			Tool = 2,
		};

		/// <summary>
		/// Defines the operation that will be used to update the existing selection
		/// </summary>
		enum class SelectionOperation
		{
			SelectNew = 0, // old selection will be lost
			SelectAdd = 1, // new shapes will be added to the old selection
			SelectExclude = 2, // new shapes will be excluded from old selection
			SelectInvert = 3 // bew shapes will be inverted in case they are in the existing selection
		};

		/// <summary>
		/// Enumeration of supported layer types.
		/// </summary>
		enum class eLayerType
		{
			/// <summary>Invalid layer type</summary>
			Invalid = -1,
			/// <summary>Image layer</summary>
			Image = 0,
			/// <summary>Point shapefile layer</summary>
			PointShapefile = 1,
			/// <summary>Line shapefile layer</summary>
			LineShapefile = 2,
			/// <summary>Polygon shapefile layer</summary>
			PolygonShapefile = 3,
			/// <summary>Grid layer</summary>
			Grid = 4,
			/// <summary>Tiles layers</summary>
			Tiles = 5,
		};

		/// <summary>
		/// Enumeration of possible preview map update types.
		/// </summary>
		enum class ePreviewUpdateExtents
		{
			/// <summary>
			/// Update using full exents.
			/// </summary>
			FullExtents = 0,
			/// <summary>
			/// Update using current map view.
			/// </summary>
			CurrentMapView = 1
		};

		/// <summary>
		/// Location of a click event within the legend.
		/// </summary>
		enum class ClickLocation
		{
			/// <summary>The user clicked outside of any group or layer.</summary>
			None = 0,
			/// <summary>The user clicked on a layer.</summary>
			Layer = 1,
			/// <summary>The user clicked on a group.</summary>
			Group = 2
		};

		/// <summary>
		/// Supported units of measure when requesting a Scalebar
		/// </summary>
		enum class UnitOfMeasure
		{
			/// <summary>The units are in decimal degrees.</summary>
			DecimalDegrees,
			/// <summary>The units are in millimeters.</summary>
			Millimeters,
			/// <summary>The units are in centimeters.</summary>
			Centimeters,
			/// <summary>The units are in inches.</summary>
			Inches,
			/// <summary>The units are in feet.</summary>
			Feet,
			/// <summary>The units are in Yards.</summary>
			Yards,
			/// <summary>The units are in meters.</summary>
			Meters,
			/// <summary>The units are in miles.</summary>
			Miles,
			/// <summary>The units are in kilometers.</summary>
			Kilometers,
			/// <summary>The units are in nautical miles.</summary>
			NauticalMiles,
			/// <summary>The units are in acres.</summary>
			Acres,
			/// <summary>The units are in hectares.</summary>
			Hectares,
			/// <summary>The units are unknown.</summary>
			Unknown
		};

		/// <summary>
		/// Alignment of text
		/// </summary>
		enum class eAlignment
		{
			/// <summary>Left align.</summary>
			Left = 0,
			/// <summary>Right align.</summary>
			Right = 1,
			/// <summary>Center align.</summary>
			Center = 2
		};

		/// <summary>
		/// Docking styles for MapWindow UIPanels
		/// </summary>
		enum class MapWindowDockStyle
		{
			/// <summary>Floating</summary>
			None = -1,
			/// <summary>Dock Left</summary>
			Left = 0,
			/// <summary>Dock Right</summary>
			Right = 1,
			/// <summary>Dock Top</summary>
			Top = 2,
			/// <summary>Dock Bottom</summary>
			Bottom = 3,
			/// <summary>Dock Left Autohidden</summary>
			LeftAutoHide = 4,
			/// <summary>Dock Right Autohidden</summary>
			RightAutoHide = 5,
			/// <summary>Dock Top Autohidden</summary>
			TopAutoHide = 6,
			/// <summary>Dock Bottom Autohidden</summary>
			BottomAutoHide = 7
		};

		/// <summary>
		/// Object given back when a ComboBox is added to the Toolbar.
		/// </summary>
		class ComboBoxItem
		{
			/// <summary>
			/// Gets/Sets the cursor
			/// </summary>
		public:
			virtual System::Windows::Forms::Cursor *getCursor() const = 0;
			virtual void setCursor(System::Windows::Forms::Cursor *value) = 0;

			/// <summary>
			/// Gets/Sets the description for the control (used when the user customizes the Toolbar)
			/// </summary>
			virtual std::wstring getDescription() const = 0;
			virtual void setDescription(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the style of the combo box
			/// </summary>
			virtual System::Windows::Forms::ComboBoxStyle getDropDownStyle() const = 0;
			virtual void setDropDownStyle(System::Windows::Forms::ComboBoxStyle value) = 0;

			/// <summary>
			/// Gets/Sets the enabled state of the ComboBoxItem
			/// </summary>
			virtual bool getEnabled() const = 0;
			virtual void setEnabled(bool value) = 0;

			/// <summary>
			/// Returns a collection of items
			/// </summary>
			virtual System::Windows::Forms::ComboBox::ObjectCollection *Items() = 0;

			/// <summary>
			/// Gets the name of the ComboBoxItem object
			/// </summary>
			virtual std::wstring getName() const = 0;

			/// <summary>
			/// Gets/Sets the zero based index of the selected item
			/// </summary>
			virtual int getSelectedIndex() const = 0;
			virtual void setSelectedIndex(int value) = 0;

			/// <summary>
			/// Gets/Sets the selected object
			/// </summary>
			virtual std::any getSelectedItem() const = 0;
			virtual void setSelectedItem(const std::any &value) = 0;

			/// <summary>
			/// Gets/Sets the selected item text
			/// </summary>
			virtual std::wstring getSelectedText() const = 0;
			virtual void setSelectedText(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the length of the highlighted text
			/// </summary>
			virtual int getSelectionLength() const = 0;
			virtual void setSelectionLength(int value) = 0;

			/// <summary>
			/// Gets/Sets the start index of the highlighted text
			/// </summary>
			virtual int getSelectionStart() const = 0;
			virtual void setSelectionStart(int value) = 0;

			/// <summary>
			/// Gets/Sets the text for this object
			/// </summary>
			virtual std::wstring getText() const = 0;
			virtual void setText(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the tooltip text for the control
			/// </summary>
			virtual std::wstring getTooltip() const = 0;
			virtual void setTooltip(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the width of the control
			/// </summary>
			virtual int getWidth() const = 0;
			virtual void setWidth(int value) = 0;
		};

		/// <summary>
		/// Object given back when a button is added to a Toolbar.  This
		/// object can then be used to manipulate (change properties) for the button.
		/// </summary>
		class ToolbarButton
		{
			/// <summary>
			/// Gets/Sets the pressed state of the ToolbarButton
			/// </summary>
		public:
			virtual bool getPressed() const = 0;
			virtual void setPressed(bool value) = 0;

			/// <summary>
			/// Gets/Sets the Text/Caption of the ToolbarButton
			/// </summary>
			virtual std::wstring getText() const = 0;
			virtual void setText(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the picture for the ToolbarButton
			/// </summary>
			virtual std::any getPicture() const = 0;
			virtual void setPicture(const std::any &value) = 0;

			/// <summary>
			/// Gets/Sets the Category for this ToolbarButton item (used when user is customizing the Toolbar)
			/// </summary>
			virtual std::wstring getCategory() const = 0;
			virtual void setCategory(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the tooltip text for the control
			/// </summary>
			virtual std::wstring getTooltip() const = 0;
			virtual void setTooltip(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets a flag indicating that this item starts a new group by drawing a seperator line if necessary
			/// </summary>
			virtual bool getBeginsGroup() const = 0;
			virtual void setBeginsGroup(bool value) = 0;

			/// <summary>
			/// Gets/Sets the Cursor for this control
			/// </summary>
			virtual System::Windows::Forms::Cursor *getCursor() const = 0;
			virtual void setCursor(System::Windows::Forms::Cursor *value) = 0;

			/// <summary>
			/// Gets/Sets the description for the control (used when the user customizes the Toolbar)
			/// </summary>
			virtual std::wstring getDescription() const = 0;
			virtual void setDescription(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets a flag marking whether or not this ToolbarButton is displayed
			/// </summary>
			virtual bool getDisplayed() const = 0;
			virtual void setDisplayed(bool value) = 0;

			/// <summary>
			/// Gets/Sets the enabled state
			/// </summary>
			virtual bool getEnabled() const = 0;
			virtual void setEnabled(bool value) = 0;

			/// <summary>
			/// Gets the name of the ToolbarButton item
			/// </summary>
			virtual std::wstring getName() const = 0;

			/// <summary>
			/// Gets/Sets the visibility of the ToolbarButton
			/// </summary>
			virtual bool getVisible() const = 0;
			virtual void setVisible(bool value) = 0;

			/// <summary>
			/// Gets the number of subitems
			/// </summary>
			virtual int getNumSubItems() const = 0;

			/// <summary>
			/// Returns the Subitem with the specified zero-based index (null if out of range)
			/// </summary>
			virtual ToolbarButton *SubItem(int index) = 0;

			/// <summary>
			/// returns the Subitem with the specified name (null if it doesn't exist)
			/// </summary>
			virtual ToolbarButton *SubItem(const std::wstring &name) = 0;
		};

		/// <summary>
		/// Used to add/remove Toolbars, buttons, combo boxes, etc. to/from the application
		/// </summary>
		class Toolbar
		{
			/// <summary>
			/// Adds a Toolbar group to the Main Toolbar
			/// </summary>
			/// <param name="name">The name to give to the Toolbar item</param>
			/// <returns>true on success, false on failure</returns>
		public:
			virtual bool AddToolbar(const std::wstring &name) = 0;

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ToolbarButton</param>
			virtual ToolbarButton *AddButton(const std::wstring &name) = 0;

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ToolbarButton</param>
			/// <param name="isDropDown">Should this button support drop-down items?</param>
			virtual ToolbarButton *AddButton(const std::wstring &name, bool isDropDown) = 0;

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ToolbarButton</param>
			/// /// <param name="toolbar">The name of the Toolbar to which this ToolbarButton should belong (if null or empty, then the default Toolbar will be used</param>
			/// <param name="isDropDown">Should this button support drop-down items?</param>
			virtual ToolbarButton *AddButton(const std::wstring &name, const std::wstring &toolbar, bool isDropDown) = 0;

			/// <summary>
			/// Adds a separator to a toolstrip dropdown button.
			/// </summary>
			/// <param name="name">The name to give to the new separator.</param>
			/// <param name="parentButton">The name of the ToolbarButton to which this new separator should be added as a subitem</param>
			/// <param name="toolbar">The name of the Toolbar to which this separator should belong (if null or empty, then the default Toolbar will be used</param>
			virtual void AddButtonDropDownSeparator(const std::wstring &name, const std::wstring &toolbar, const std::wstring &parentButton) = 0;

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ToolbarButton</param>
			/// <param name="picture">The Icon/Bitmap to use as a picture on the ToolbarButton face</param>
			virtual ToolbarButton *AddButton(const std::wstring &name, std::any picture) = 0;

			/// <summary>
			/// Adds a button to a specified to the default Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ToolbarButton</param>
			/// <param name="picture">The Icon/Bitmap to use as a picture on the ToolbarButton face</param>
			/// <param name="text">The text name for the ToolbarButton.  This is the text the user will see if customizing the Toolbar</param>
			virtual ToolbarButton *AddButton(const std::wstring &name, std::any picture, const std::wstring &text) = 0;

			/// <summary>
			/// Adds a button to a specified to the specified Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ToolbarButton</param>
			/// <param name="after">The name of the ToolbarButton after which this new ToolbarButton should be added</param>
			/// <param name="parentButton">The name of the ToolbarButton to which this new ToolbarButton should be added as a subitem</param>
			/// <param name="toolbar">The name of the Toolbar to which this ToolbarButton should belong (if null or empty, then the default Toolbar will be used</param>
			virtual ToolbarButton *AddButton(const std::wstring &name, const std::wstring &toolbar, const std::wstring &parentButton, const std::wstring &after) = 0;

			/// <summary>
			/// Adds a ComboBoxItem to a specified to the default Toolbar
			/// </summary>
			/// <param name="name">The name to give to the new ComboBoxItem</param>
			/// <param name="after">The name of the ToolbarButton/ComboBoxItem afterwhich this new item should be added</param>
			/// <param name="toolbar">The name of the Toolbar to which this ToolbarButton should belong</param>
			virtual MapWindow::Interfaces::ComboBoxItem *AddComboBox(const std::wstring &name, const std::wstring &toolbar, const std::wstring &after) = 0;

			/// <summary>
			/// returns the specified ToolbarButton (null on failure)
			/// </summary>
			/// <param name="name">The name of the ToolbarButton to retrieve</param>
			virtual ToolbarButton *ButtonItem(const std::wstring &name) = 0;

			/// <summary>
			/// returns the specified ComboBoxItem
			/// </summary>
			/// <param name="name">Name of the item to retrieve</param>
			virtual MapWindow::Interfaces::ComboBoxItem *ComboBoxItem(const std::wstring &name) = 0;

			/// <summary>
			/// Removes the specified Toolbar and any ToolbarButton/ComboBoxItems contained within the control
			/// </summary>
			/// <param name="name">The name of the Toolbar to be removed</param>
			/// <returns>true on success, false on failure</returns>
			virtual bool RemoveToolbar(const std::wstring &name) = 0;

			/// <summary>
			/// Removes all currently loaded toolbars
			/// </summary>
			/// <returns>true on success, false on failure</returns>
			/// <remarks>Added by Paul Meems on May 4, 2011</remarks>
			virtual bool RemoveAllToolbars() = 0;

			/// <summary>
			/// Get the currently loaded toolbar names
			/// </summary>
			/// <returns>A list of the names</returns>
			/// <remarks>Added by Paul Meems on May 4, 2011</remarks>
			virtual std::vector<std::wstring> ToolbarNames() = 0;

			/// <summary>
			/// Removes the specified ToolbarButton item
			/// </summary>
			/// <param name="name">The name of the ToolbarButton to be removed</param>
			/// <returns>true on success, false on failure</returns>
			virtual bool RemoveButton(const std::wstring &name) = 0;

			/// <summary>
			/// Removes the specified ComboBoxItem
			/// </summary>
			/// <param name="name">The name of the ComboBoxItem to be removed</param>
			/// <returns>true on success, false on failure</returns>
			virtual bool RemoveComboBox(const std::wstring &name) = 0;

			/// <summary>
			/// Returns the number of buttons on the specified toolbar, or 0 if the toolbar can't be found.
			/// </summary>
			/// <param name="toolbarName">The name of the toolbar.</param>
			/// <returns>The number of buttons on the toolbar.</returns>
			virtual int NumToolbarButtons(const std::wstring &toolbarName) = 0;

			/// <summary>
			/// Presses the specified ToolBar button (if it's enabled) as if a user
			/// had pressed it.
			/// </summary>
			/// <param name="name">The name of the toolbar button to press.</param>
			/// <returns>true on success, false on failure (i.e. bad toolbar button name)</returns>
			virtual bool PressToolbarButton(const std::wstring &name) = 0;

			// Start Paul Meems, June 1, 2010

			/// <summary>
			/// Presses the specified ToolBar button (if it's enabled) as if a user
			/// had pressed it.
			/// </summary>
			/// <param name="toolbarName">The name of the toolbar the button is on.</param>
			/// <param name="buttonName">The name of the toolbar button to press.</param>
			/// <returns>true on success, false on failure (i.e. bad toolbar button name)</returns>
			virtual bool PressToolbarButton(const std::wstring &toolbarName, const std::wstring &buttonName) = 0;

			// End Paul Meems, June 1, 2010
		};

		/// <summary>
		/// Used to manipulate the status bar at the bottom of Mapwindow.
		/// </summary>
		class StatusBar
		{
			/// <summary>
			/// Gets/Sets the enabled state of the StatusBar
			/// </summary>
		public:
			virtual bool getEnabled() const = 0;
			virtual void setEnabled(bool value) = 0;

			/// <summary>
			/// Gets/Sets whether or not the StatusBar's ProgressBar should be shown
			/// </summary>
			virtual bool getShowProgressBar() const = 0;
			virtual void setShowProgressBar(bool value) = 0;

			/// <summary>
			/// Gets/Sets the value of the StatusBar's ProgressBar
			/// </summary>
			virtual int getProgressBarValue() const = 0;
			virtual void setProgressBarValue(int value) = 0;

			/// <summary>
			/// Adds a new panel to the status bar.  This function has been deprecated.  Please use the
			/// <c>AddPanel(Text)</c> overload.
			/// </summary>
			/// <returns>The StatusBarItem that was just added</returns>
			virtual StatusBarItem *AddPanel() = 0;

			/// <summary>
			///	Adds a new panel to the status bar.  This function has been deprecated.  Please use the
			/// <c>AddPanel(Text)</c> overload.
			/// </summary>
			/// <param name="insertAt">The index at which the panel should be added</param>
			/// <returns>The StatusBarItem that was just added</returns>
			virtual StatusBarItem *AddPanel(int insertAt) = 0;

			/// <summary>
			/// This is the preferred method to use to add a statusbar panel.
			/// </summary>
			/// <param name="text">Text to display in the panel.</param>
			/// <param name="position">Position to insert panel at.</param>
			/// <param name="width">Width of the panel in pixels.</param>
			/// <param name="autoSize">Panel <c>AutoSize</c> property.</param>
			/// <returns>A <c>System.Windows.Forms.StatusBarPanel</c> object.</returns>
			virtual System::Windows::Forms::StatusBarPanel *AddPanel(const std::wstring &text, int position, int width, System::Windows::Forms::StatusBarPanelAutoSize autoSize) = 0;

			/// <summary>
			/// Removes the specified Panel.  There must always be one panel.  If you remove the last panel, the <c>MapWindow</c> will automatically add one.
			/// </summary>
			/// <param name="index">Zero-Based index of the panel to be removed</param>
			virtual void RemovePanel(int index) = 0;

			/// <summary>
			/// Removes the panel object specified.  There must always be one panel.  If you remove the last panel, the <c>MapWindow</c> will automatically add one.
			/// </summary>
			/// <param name="panel"><c>StatusBarPanel</c> to remove.</param>
			virtual void RemovePanel(System::Windows::Forms::StatusBarPanel *&panel) = 0;

			/// <summary>
			/// Removes specified StatusBarItem
			/// </summary>
			virtual void RemovePanel(StatusBarItem *&panel) = 0;

			/// <summary>
			/// Iterator for all panels within the StatusBar
			/// </summary>
			/// <param name="index">Index of the StatusBarItem to retrieve</param>
			virtual StatusBarItem operator [](int) = 0;

			/// <summary>
			/// Returns the number of panels in the <c>StatusBar</c>.
			/// </summary>
			/// <returns>Number of panels in the <c>StatusBar</c>.</returns>
			virtual int getNumPanels() const = 0;

			/// <summary>
			/// This function makes the progress bar fit into the last panel of the status bar. Call this function whenever you change the size of ANY panel in the status bar.  You do not need to call this on <c>AddPanel</c> or <c>RemovePanel</c>.
			/// </summary>
			virtual void ResizeProgressBar() = 0;

			virtual void Refresh() = 0;
		};

		/// <summary>
		/// The object given back when a panel is added to the status bar.  This object can
		/// be used to
		/// </summary>
		class StatusBarItem
		{
			/// <summary>
			/// Gets/Sets the Alignment of the text
			/// </summary>
		public:
			virtual eAlignment getAlignment() const = 0;
			virtual void setAlignment(eAlignment value) = 0;

			/// <summary>
			/// Gets/Sets whether or not this StatusBarItem should auto size itself
			/// </summary>
			virtual bool getAutoSize() const = 0;
			virtual void setAutoSize(bool value) = 0;

			/// <summary>
			/// Gets/Sets the minimum allowed width for this StatusBarItem
			/// </summary>
			virtual int getMinWidth() const = 0;
			virtual void setMinWidth(int value) = 0;

			/// <summary>
			/// Gets/Sets the Text within the StatusBarItem
			/// </summary>
			virtual std::wstring getText() const = 0;
			virtual void setText(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the width of the StatusBarItem
			/// </summary>
			virtual int getWidth() const = 0;
			virtual void setWidth(int value) = 0;
		};

		/// <summary>
		/// Interface for manipulating the PreviewMap
		/// </summary>
		class PreviewMap
		{
			/// <summary>
			/// Gets/Sets the back color
			/// </summary>
		public:
			virtual System::Drawing::Color getBackColor() const = 0;
			virtual void setBackColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets/Sets the Picture to be displayed
			/// </summary>
			virtual System::Drawing::Image *getPicture() const = 0;
			virtual void setPicture(System::Drawing::Image *value) = 0;

			/// <summary>
			/// Gets/Sets the color used for the LocatorBox
			/// </summary>
			virtual System::Drawing::Color getLocatorBoxColor() const = 0;
			virtual void setLocatorBoxColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Tells the PreviewMap to rebuild itself by getting new data from the main view
			/// </summary>
			virtual void GetPictureFromMap() = 0;

			/// <summary>
			/// Tells the PreviewMap to rebuild itself by getting new data from the main view (current extents).
			/// </summary>
			virtual void Update() = 0;

			/// <summary>
			/// Tells the PreviewMap to rebuild itself by getting new data from the main view.
			/// <param name="updateExtents">Update from full extent or current view?</param>
			/// </summary>
			virtual void Update(ePreviewUpdateExtents updateExtents) = 0;

			/// <summary>
			/// Loads a picture into the PreviewMap from a specified file
			/// </summary>
			/// <param name="filename">The path to the file to load</param>
			/// <returns>true on success, false on failure</returns>
			virtual bool GetPictureFromFile(const std::wstring &filename) = 0;

			/// <summary>
			/// Closes the PreviewMap
			/// </summary>
			virtual void Close() = 0;

			/// <summary>
			/// Docks the PreviewMap
			/// </summary>
			/// <param name="dockStyle"> The dock style</param>
			virtual void DockTo(MapWindowDockStyle dockStyle) = 0;
		};

		/// <summary>
		/// Interface for manipulating the Legend panel
		/// </summary>
		class LegendPanel
		{
			/// <summary>
			/// Closes the LegendPanel
			/// </summary>
		public:
			virtual void Close() = 0;

			/// <summary>
			/// Docks the LegendPanel
			/// </summary>
			/// <param name="dockStyle"> The dock style</param>
			virtual void DockTo(MapWindowDockStyle dockStyle) = 0;
		};

		/// <summary>
		/// A collection of information about an available plugin
		/// </summary>
		class PluginInfo
		{
			/// <summary>
			/// Gets the Author information
			/// </summary>
		public:
			virtual std::wstring getAuthor() const = 0;

			/// <summary>
			/// Gets the build date
			/// </summary>
			virtual std::wstring getBuildDate() const = 0;

			/// <summary>
			/// Gets the plugin's description
			/// </summary>
			virtual std::wstring getDescription() const = 0;

			/// <summary>
			/// Gets the name of the plugin
			/// </summary>
			virtual std::wstring getName() const = 0;

			/// <summary>
			/// Gets the Version of the plugin
			/// </summary>
			virtual std::wstring getVersion() const = 0;

			/// <summary>
			/// Gets the Globally Unique ID Number (if the plugin has one)
			/// </summary>
			virtual std::wstring getGUID() const = 0;

			/// <summary>
			/// Gets the Key for the plugin (the key is used in identifying this plugin from other available plugins)
			/// </summary>
			virtual std::wstring getKey() const = 0;
		};

		/// <summary>
		/// Interface for manipulating plugins of the IPlugin type.
		/// This differs from "CondensedPlugins" in that the Item ([]) property returns IPlugin
		/// instead of IPluginDetails. The original "Plugins" (this one) cannot be changed without breaking
		/// the backward compatibility of the interface.
		/// </summary>
		class Plugins : public System::Collections::IEnumerable
		{
			/// <summary>
			/// clears all plugins from the list of available plugins, but doesn't unload loaded plugins
			/// </summary>
		public:
			virtual void Clear() = 0;

			/// <summary>
			/// Add a plugin from a file
			/// </summary>
			/// <param name="path">path to the plugin</param>
			/// <returns>true on success, false on failure</returns>
			virtual bool AddFromFile(const std::wstring &path) = 0;

			/// <summary>
			/// Adds any compatible plugins from a directory(recursive into subdirs)
			/// </summary>
			/// <param name="path">path to the directory</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool AddFromDir(const std::wstring &path) = 0;

			/// <summary>
			/// Loads a plugin from an instance of an object
			/// </summary>
			/// <param name="plugin">the Plugin object to load</param>
			/// <param name="pluginKey">The Key by which this plugin can be identified at a later time</param>
			/// <param name="settingsString">A string that contains any settings that should be passed to the plugin after it is loaded into the system</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool LoadFromObject(IPlugin *plugin, const std::wstring &pluginKey, const std::wstring &settingsString) = 0;

			/// <summary>
			/// Loads a plugin from an instance of an object
			/// </summary>
			/// <param name="plugin">the Plugin object to load</param>
			/// <param name="pluginKey">The Key by which this plugin can be identified at a later time</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool LoadFromObject(IPlugin *plugin, const std::wstring &pluginKey) = 0;

			/// <summary>
			/// Starts (loads) a specified plugin
			/// </summary>
			/// <param name="key">Identifying key for the plugin to start</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool StartPlugin(const std::wstring &key) = 0;

			/// <summary>
			/// Stops (unloads) a specified plugin
			/// </summary>
			/// <param name="key">Identifying key for the plugin to stop</param>
			virtual void StopPlugin(const std::wstring &key) = 0;

			/// <summary>
			/// number of available plugins
			/// </summary>
			virtual int getCount() const = 0;

			/// <summary>
			/// Gets an IPlugin object from the list of all loaded plugins
			/// <param name="index">0-based index into the list of plugins</param>
			/// </summary>
			virtual IPlugin operator [](int) = 0;

			/// <summary>
			/// Removes a plugin from the list of available plugins and unloads the plugin if loaded
			/// </summary>
			/// <param name="indexOrKey">0-based integer index or string key for the plugin to remove</param>
			virtual void Remove(std::any indexOrKey) = 0;

			/// <summary>
			/// Gets or Sets the default folder where plugins are loaded from
			/// </summary>
			virtual std::wstring getPluginFolder() const = 0;
			virtual void setPluginFolder(const std::wstring &value) = 0;

			/// <summary>
			/// Checks to see if a plugin is currently loaded (running)
			/// </summary>
			/// <param name="key">Unique key identifying the plugin</param>
			/// <returns>true if loaded, false otherwise</returns>
			virtual bool PluginIsLoaded(const std::wstring &key) = 0;

			/// <summary>
			/// Shows the dialog for loading/starting/stopping plugins
			/// </summary>
			virtual void ShowPluginDialog() = 0;

			/// <summary>
			/// Sends a broadcast message to all loaded plugins
			/// </summary>
			/// <param name="message">The message that should be sent</param>
			virtual void BroadcastMessage(const std::wstring &message) = 0;

			/// <summary>
			/// Returns the key belonging to a plugin with the given name. An empty string is returned if the name is not found.
			/// </summary>
			/// <param name="pluginName">The name of the plugin</param>
			virtual std::wstring GetPluginKey(const std::wstring &pluginName) = 0;
		};

		/// <summary>
		/// An object that represents a menu item within the Main Menu
		/// </summary>
		class MenuItem
		{
			/// <summary>
			/// Gets/Sets the Text shown for the MenuItem
			/// </summary>
		public:
			virtual std::wstring getText() const = 0;
			virtual void setText(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the icon for the menu item
			/// </summary>
			virtual std::any getPicture() const = 0;
			virtual void setPicture(const std::any &value) = 0;

			/// <summary>
			/// Gets/Sets the category for this item (used when the user customizes the menu)
			/// </summary>
			virtual std::wstring getCategory() const = 0;
			virtual void setCategory(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the checked state of the item
			/// </summary>
			virtual bool getChecked() const = 0;
			virtual void setChecked(bool value) = 0;

			/// <summary>
			/// Gets/Sets the tool tip text that will pop up for the item when a mouse over event occurs
			/// </summary>
			virtual std::wstring getTooltip() const = 0;
			virtual void setTooltip(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets whether or not this item should draw a dividing line between itself and any
			/// items before this item
			/// </summary>
			virtual bool getBeginsGroup() const = 0;
			virtual void setBeginsGroup(bool value) = 0;

			/// <summary>
			/// Gets/Sets the cursor used when the mouse is over this control
			/// </summary>
			virtual System::Windows::Forms::Cursor *getCursor() const = 0;
			virtual void setCursor(System::Windows::Forms::Cursor *value) = 0;

			/// <summary>
			/// Gets/Sets the description of this menu item, used in customization of menu by the user
			/// </summary>
			virtual std::wstring getDescription() const = 0;
			virtual void setDescription(const std::wstring &value) = 0;

			/// <summary>
			/// Gets/Sets the Displayed state of this item
			/// </summary>
			virtual bool getDisplayed() const = 0;
			virtual void setDisplayed(bool value) = 0;

			/// <summary>
			///	Gets/Sets the enabled state of this item
			/// </summary>
			virtual bool getEnabled() const = 0;
			virtual void setEnabled(bool value) = 0;

			/// <summary>
			/// Gets the Name of this item
			/// </summary>
			virtual std::wstring getName() const = 0;

			/// <summary>
			/// Gets/Sets the visibility state of this item
			/// </summary>
			virtual bool getVisible() const = 0;
			virtual void setVisible(bool value) = 0;

			/// <summary>
			/// Gets the count of the submenu items contained within this item
			/// </summary>
			virtual int getNumSubItems() const = 0;

			/// <summary>
			/// Gets a submenu item by its 0-based index
			/// </summary>
			virtual MenuItem *SubItem(int index) = 0;

			/// <summary>
			/// Gets a submenu item by its string name
			/// </summary>
			virtual MenuItem *SubItem(const std::wstring &name) = 0;

			/// <summary>
			/// Returns whether this menu item is the first visible submenu item.
			/// This is only valid in submenus, i.e. menus which have a parent.
			/// </summary>
			virtual bool getIsFirstVisibleSubmenuItem() const = 0;
		};

		/// <summary>
		/// Used for manipulation of the menu system for the application
		/// </summary>
		class Menus
		{
			/// <summary>
			/// Adds a menu with the specified name
			/// </summary>
		public:
			virtual MenuItem *AddMenu(const std::wstring &name) = 0;

			/// <summary>
			/// Adds a menu with the specified name and icon
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, std::any picture) = 0;

			/// <summary>
			/// Adds a menu with the specified name, icon and text
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, std::any picture, const std::wstring &text) = 0;

			/// <summary>
			/// Adds a menu with the specified name to the menu indicated by ParentMenu
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, const std::wstring &parentMenu) = 0;

			/// <summary>
			/// Adds a menu with the specified name and icon to the menu indicated by ParentMenu
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, const std::wstring &parentMenu, std::any picture) = 0;

			/// <summary>
			/// Adds a menu with the specified name, icon and text to the specified ParentMenu
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, const std::wstring &parentMenu, std::any picture, const std::wstring &text) = 0;

			/// <summary>
			/// Adds a menu with the specified name, icon and text to the specified ParentMenu and after the specifed item
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, const std::wstring &parentMenu, std::any picture, const std::wstring &text, const std::wstring &after) = 0;

			/// <summary>
			/// Adds a menu with the specified name and text to the specified ParentMenu and before the specifed item
			/// </summary>
			virtual MenuItem *AddMenu(const std::wstring &name, const std::wstring &parentMenu, const std::wstring &text, const std::wstring &before) = 0;

			/// <summary>
			/// Gets a MenuItem by its name
			/// </summary>
			virtual MenuItem operator [](std::wstring) = 0;

			/// <summary>
			/// Removes a MenuItem
			/// </summary>
			/// <param name="name">Name of the item to remove</param>
			/// <returns>true on success, false otherwise</returns>
			virtual bool Remove(const std::wstring &name) = 0;

			/// <summary>
			/// Activates the menu item as it is clicked with the mouse.
			/// </summary>
			/// <remarks>Added by Paul Meems, 19 August 2010</remarks>
			virtual bool PerformClick(const std::wstring &name) = 0;

			/// <summary>
			/// Get the currently loaded menu names
			/// </summary>
			/// <returns>A list of the names</returns>
			/// <remarks>Added by Paul Meems on May 4, 2011</remarks>
			virtual std::vector<std::wstring> MenuNames() = 0;

			/// <summary>
			/// Removes all currently loaded menus
			/// </summary>
			/// <returns>True on success</returns>
			/// <remarks>Added by Paul Meems on May 4, 2011</remarks>
			virtual bool RemoveAllMenus() = 0;
		};

		/// <summary>
		/// The <c>SelectedShape</c> interface is used to access information about a shape that is selected in the MapWindow.
		/// </summary>
		class SelectedShape
		{
			/// <summary>
			/// Initializes all information in the <c>SelectedShape</c> object then highlights the shape on the map.
			/// </summary>
			/// <param name="ShapeIndex">Index of the shape in the shapefile.</param>
			/// <param name="SelectColor">Color to use when highlighting the shape.</param>
		public:
			virtual void Add(int ShapeIndex, System::Drawing::Color SelectColor) = 0;

			/// <summary>
			/// Returns the extents of this selected shape.
			/// </summary>
			virtual MapWinGIS::Extents *getExtents() const = 0;

			/// <summary>
			/// Returns the shape index of this selected shape.
			/// </summary>
			virtual int getShapeIndex() const = 0;
		};

		/// <summary>
		/// This interface is used to manage and access all selected shapes.
		/// </summary>
		/// <remarks>All selection is done only to the selected layer.  The selected layer handle can be accessed using the <c>LayerHandle</c> property.</remarks>
		class SelectInfo : public System::Collections::IEnumerable
		{
			/// <summary>
			/// Adds a <c>SelectedShape</c> object to the managed collection of all selected shapes.
			/// </summary>
			/// <param name="newShape">The <c>SelectedShape</c> object to add.</param>
		public:
			virtual void AddSelectedShape(SelectedShape *newShape) = 0;

			/// <summary>
			/// Adds a new <c>SelectedShape</c> to the collection from the provided shape index.
			/// </summary>
			/// <param name="ShapeIndex">The index of the shape to add.</param>
			/// <param name="SelectColor">Deprecated.</param>
			virtual void AddByIndex(int ShapeIndex, System::Drawing::Color SelectColor) = 0;

			/// <summary>
			/// Clears the list of selected shapes, returning each selected shape to it's original color.
			/// </summary>
			virtual void ClearSelectedShapes() = 0;

			/// <summary>
			/// Removes a <c>SelectedShape</c> from the collection, reverting it to it's original color.
			/// </summary>
			/// <param name="ListIndex">Index in the collection of the <c>SelectedShape</c>.</param>
			virtual void RemoveSelectedShape(int ListIndex) = 0;

			/// <summary>
			/// Removes a <c>SelectedShape</c> from the collection, reverting it to it's original color.
			/// </summary>
			/// <param name="ShapeIndex">The shape index of the <c>SelectedShape</c> to remove.</param>
			virtual void RemoveByShapeIndex(int ShapeIndex) = 0;

			/// <summary>
			/// Returns the LayerHandle of the selected layer.
			/// </summary>
			virtual int getLayerHandle() const = 0;

			/// <summary>
			/// Returns the number of shapes that are currently selected.
			/// </summary>
			virtual int getNumSelected() const = 0;

			/// <summary>
			/// Returns the total extents of all selected shapes.
			/// </summary>
			virtual MapWinGIS::Extents *getSelectBounds() const = 0;

			/// <summary>
			/// Returns the <c>SelectedShape</c> at the specified index.
			/// </summary>
			virtual SelectedShape operator [](int) = 0;
		};

		/// <summary>
		/// The draw interface is used to add custom drawing to the MapWindow view.
		/// </summary>
		class Draw
		{
			/// <summary>
			/// Clears all custom drawing on the specified drawing layer.
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer to clear.</param>
			/// <remarks>Clearing a single drawing (using the drawing handle) is faster than clearing all drawings.</remarks>
		public:
			virtual void ClearDrawing(int DrawHandle) = 0;

			/// <summary>
			/// Clears all custom drawings on all drawing layers.
			/// </summary>
			/// <remarks>Clearing a single drawing (using the drawing handle) is faster than clearing all drawings.</remarks>
			virtual void ClearDrawings() = 0;

			/// <summary>
			/// Draws a circle on the current drawing layer.
			/// </summary>
			/// <param name="x">X coordinate of the center of the circle.</param>
			/// <param name="y">Y coordinate of the center of the circle.</param>
			/// <param name="PixelRadius">Radius of the circle in pixels.</param>
			/// <param name="Color">Color to use when drawing the circle.</param>
			/// <param name="FillCircle">Specifies whether or not the circle is drawn filled.</param>
			virtual void DrawCircle(double x, double y, double PixelRadius, System::Drawing::Color Color, bool FillCircle) = 0;

			/// <summary>
			/// Draws a line on the current drawing layer.
			/// </summary>
			/// <param name="X1">First x coordinate.</param>
			/// <param name="Y1">First y coordinate.</param>
			/// <param name="X2">Second x coordinate.</param>
			/// <param name="Y2">Second y coordinate.</param>
			/// <param name="PixelWidth">Width of the line in pixels</param>
			/// <param name="Color">Color to draw the line with.</param>
			virtual void DrawLine(double X1, double Y1, double X2, double Y2, int PixelWidth, System::Drawing::Color Color) = 0;

			/// <summary>
			/// Draws a point on the current drawing layer.
			/// </summary>
			/// <param name="x">X coordinate.</param>
			/// <param name="y">Y coordinate.</param>
			/// <param name="PixelSize">Size of the point in pixels.</param>
			/// <param name="Color">Color to draw the point with.</param>
			virtual void DrawPoint(double x, double y, int PixelSize, System::Drawing::Color Color) = 0;

			/// <summary>
			/// Draws a polygon on the current drawing layer.
			/// </summary>
			/// <param name="x">Array of x points for the polygon.</param>
			/// <param name="y">Array of y points for the polygon.</param>
			/// <param name="Color">Color to draw the polygon with.</param>
			/// <param name="FillPolygon">Specifies whether or not to fill the polygon.</param>
			/// <remarks>The points in a polygon should be defined in a clockwise order and have no
			/// crossing lines if they are to be filled.  The first and last point should be the same.</remarks>
			virtual void DrawPolygon(std::vector<double> &x, std::vector<double> &y, System::Drawing::Color Color, bool FillPolygon) = 0;

			/// <summary>
			/// Creates a new drawing layer.
			/// </summary>
			/// <param name="Projection">Specifies whether to use screen coordinates or projected map coordinates.</param>
			/// <returns>Returns a drawing handle.  You should save this handle if you wish to clear this drawing later.</returns>
			/// <remarks>The concept of drawing layers is only partially implemented in this version of the MapWinGIS, which is used
			/// by the MapWindow.  There is only one active drawing layer, which is the most recently created one.  There is no
			/// way to access any other drawing layers other than the current one.</remarks>
			virtual int NewDrawing(MapWinGIS::tkDrawReferenceList *Projection) = 0;

			/// <summary>
			/// Specifies whether or not to use double buffering.  Double buffering makes the drawing of the
			/// custom drawings smoother (not flickering). It is recommended that you use double buffering.
			/// </summary>
			virtual bool getDoubleBuffer() const = 0;
			virtual void setDoubleBuffer(bool value) = 0;

			// Start Paul Meems 12 May 2010
			// Fixing bug 1566 (Label handling in Interface.Draw is missing)

			/// <summary>
			/// Adds a label to the drawing layer.
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			/// <param name="Text">The text of the label</param>
			/// <param name="Color">The color of the label text</param>
			/// <param name="x">X position in projected map units.</param>
			/// <param name="y">Y position in projected map units.</param>
			/// <param name="hJustification">Text justification.  Can be hjCenter, hjLeft or hjRight.</param>
			virtual void AddDrawingLabel(int DrawHandle, const std::wstring &Text, System::Drawing::Color Color, double x, double y, MapWinGIS::tkLabelAlignment *hJustification) = 0;

			/// <summary>
			/// Adds a label to the drawing layer.
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			/// <param name="Text">The text of the label</param>
			/// <param name="Color">The color of the label text</param>
			/// <param name="x">X position in projected map units.</param>
			/// <param name="y">Y position in projected map units.</param>
			/// <param name="hJustification">Text justification.  Can be hjCenter, hjLeft or hjRight.</param>
			/// <param name="Rotation">The rotation angle for the label.</param>
	  //      void AddDrawingLabelEx(int DrawHandle, string Text, System.Drawing.Color Color, double x, double y, MapWinGIS.tkHJustification hJustification, double Rotation);
			virtual void AddDrawingLabelEx(int DrawHandle, const std::wstring &Text, System::Drawing::Color Color, double x, double y, MapWinGIS::tkLabelAlignment *hJustification, double Rotation) = 0;

			/// <summary>
			/// Clears all labels on this drawing label
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			virtual void ClearDrawingLabels(int DrawHandle) = 0;

			// Fixing  1567 The *Ex methods are missing in Interface.Draw)
			/// <summary>
			/// Draws a circle on the drawing layer.
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			/// <param name="x">X coordinate of the center of the circle.</param>
			/// <param name="y">Y coordinate of the center of the circle.</param>
			/// <param name="pixelRadius">Radius of the circle in pixels.</param>
			/// <param name="Color">Color to use when drawing the circle.</param>
			/// <param name="FillCircle">Specifies whether or not the circle is drawn filled.</param>
			virtual void DrawCircleEx(int DrawHandle, double x, double y, double pixelRadius, System::Drawing::Color Color, bool FillCircle) = 0;

			/// <summary>
			/// Draws a line on the drawing layer.
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			/// <param name="x1">First x coordinate.</param>
			/// <param name="y1">First y coordinate.</param>
			/// <param name="x2">Second x coordinate.</param>
			/// <param name="y2">Second y coordinate.</param>
			/// <param name="PixelWidth">Width of the line in pixels</param>
			/// <param name="Color">Color to draw the line with.</param>
			virtual void DrawLineEx(int DrawHandle, double x1, double y1, double x2, double y2, int PixelWidth, System::Drawing::Color Color) = 0;

			/// <summary>
			/// Draws a point on the drawing layer.
			/// </summary>
			/// <param name="drawHandle">Handle of the drawing layer</param>
			/// <param name="x">X coordinate.</param>
			/// <param name="y">Y coordinate.</param>
			/// <param name="pixelSize">Size of the point in pixels.</param>
			/// <param name="color">Color to draw the point with.</param>
			virtual void DrawPointEx(int drawHandle, double x, double y, int pixelSize, System::Drawing::Color color) = 0;

			/// <summary>
			/// Draws a polygon on the drawing layer.
			/// </summary>
			/// <param name="drawHandle">Handle of the drawing layer</param>
			/// <param name="x">Array of x points for the polygon.</param>
			/// <param name="y">Array of y points for the polygon.</param>
			/// <param name="color">Color to draw the polygon with.</param>
			/// <param name="fillPolygon">Specifies whether or not to fill the polygon.</param>
			/// <remarks>The points in a polygon should be defined in a clockwise order and have no
			/// crossing lines if they are to be filled.  The first and last point should be the same.</remarks>
			virtual void DrawPolygonEx(int drawHandle, std::vector<double> &x, std::vector<double> &y, System::Drawing::Color color, bool fillPolygon) = 0;

			/// <summary>
			/// Draws a circle on the current drawing layer and specify the width of the line
			/// </summary>
			/// <param name="x">X coordinate of the center of the circle.</param>
			/// <param name="y">Y coordinate of the center of the circle.</param>
			/// <param name="pixelRadius">Radius of the circle in pixels.</param>
			/// <param name="color">Color to use when drawing the circle.</param>
			/// <param name="fillCircle">Specifies whether or not the circle is drawn filled.</param>
			/// <param name="pixelWidth">The widht of the line of the circle</param>
			virtual void DrawWideCircle(double x, double y, double pixelRadius, System::Drawing::Color color, bool fillCircle, short pixelWidth) = 0;

			/// <summary>
			/// Draws a polygon on the current drawing layer and specify the width of the line
			/// </summary>
			/// <param name="x">Array of x points for the polygon.</param>
			/// <param name="y">Array of y points for the polygon.</param>
			/// <param name="color">Color to draw the polygon with.</param>
			/// <param name="fill">Specifies whether or not to fill the polygon.</param>
			/// <param name="pixelWidth">Width of the line in pixels</param>
			/// <remarks>The points in a polygon should be defined in a clockwise order and have no
			/// crossing lines if they are to be filled.  The first and last point should be the same.</remarks>
			virtual void DrawWidePolygon(std::vector<double> &x, std::vector<double> &y, System::Drawing::Color color, bool fill, short pixelWidth) = 0;

			/// <summary>
			/// Sets the font to use on the drawing layer
			/// </summary>
			/// <param name="drawHandle">The handle of the drawing layer</param>
			/// <param name="fontName">The name of the font</param>
			/// <param name="fontSize">The size of the font</param>
			virtual void DrawingFont(int drawHandle, const std::wstring &fontName, int fontSize) = 0;

			/// <summary>
			/// Makes the drawing layer visible or not
			/// </summary>
			/// <param name="drawHandle">The handle of the drawing layer</param>
			/// <param name="visible">Visible or not</param>
			virtual void SetDrawingLayerVisible(int drawHandle, bool visible) = 0;

			// End Paul Meems 12 May 2010

			// Start Paul Meems March 11 2011
			/// <summary>
			/// Makes the labels on the drawing layer visible or not
			/// </summary>
			/// <param name="drawHandle">The handle of the drawing layer</param>
			/// <param name="visible">Visible or not</param>
			virtual void SetDrawingLabelsVisible(int drawHandle, bool visible) = 0;

			// End Paul Meems March 11 2011

			// Start Paul Meems May 26 2010
			/// <summary>
			/// Draws a polygon on the drawing layer and specify the width of the line
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			/// <param name="x">Array of x points for the polygon.</param>
			/// <param name="y">Array of y points for the polygon.</param>
			/// <param name="Color">Color to draw the polygon with.</param>
			/// <param name="FillPolygon">Specifies whether or not to fill the polygon.</param>
			/// <param name="PixelWidth">Width of the line in pixels</param>
			/// <remarks>The points in a polygon should be defined in a clockwise order and have no
			/// crossing lines if they are to be filled.  The first and last point should be the same.</remarks>
			virtual void DrawWidePolygonEx(int DrawHandle, std::vector<double> &x, std::vector<double> &y, System::Drawing::Color Color, bool fill, short PixelWidth) = 0;

			/// <summary>
			/// Draws a circle on the current drawing layer and specify the width of the line
			/// </summary>
			/// <param name="DrawHandle">Handle of the drawing layer</param>
			/// <param name="x">X coordinate of the center of the circle.</param>
			/// <param name="y">Y coordinate of the center of the circle.</param>
			/// <param name="PixelRadius">Radius of the circle in pixels.</param>
			/// <param name="Color">Color to use when drawing the circle.</param>
			/// <param name="FillCircle">Specifies whether or not the circle is drawn filled.</param>
			/// <param name="PixelWidth">The widht of the line of the circle</param>
			virtual void DrawWideCircleEx(int DrawHandle, double x, double y, double PixelRadius, System::Drawing::Color Color, bool FillCircle, short PixelWidth) = 0;

			// End Paul Meems May 26 2010
		};

		/// <summary>
		/// This interface is used to access the list of shapes that were found during an Identify function call.
		/// </summary>
		class IdentifiedShapes
		{
			/// <summary>
			/// Returns the number of shapes that were identified.
			/// </summary>
		public:
			virtual int getCount() const = 0;

			/// <summary>
			/// Returns the shape index of an identified that is stored at the position
			/// specified by the Index parameter.
			/// </summary>
			virtual int operator [](int) = 0;
		};

		/// <summary>
		/// IdentifiedLayers is used to access the list of layers that contained any
		/// information gathered during an Identify function call.
		/// </summary>
		class IdentifiedLayers
		{
			/// <summary>
			/// Returns the number of layers that had information from the Identify function call.
			/// </summary>
		public:
			virtual int getCount() const = 0;

			/// <summary>
			/// Returns an <c>IdentifiedShapes</c> object containing inforamtion about shapes that were
			/// identified during the Identify function call.
			/// </summary>
			virtual IdentifiedShapes operator [](int) = 0;
		};

		/// <summary>
		/// The View interface is used to manipulate or work with the main MapWindow display.
		/// </summary>
		class View
		{
			/// <summary>
			/// Clears selected shapes on all layers.
			/// </summary>
		public:
			virtual void ClearSelectedShapes() = 0;

			/// <summary>
			/// Queries all of the active shapefile layers for any within the specified tolerance of the given point.
			/// </summary>
			/// <param name="ProjX">The x coordinate, in projected map units, of the point to query.</param>
			/// <param name="ProjY">The y coordinate, in projected map units, of the point to query.</param>
			/// <param name="Tolerance">Tolerance is the distance, in projected map units, around the point to include in the query.</param>
			/// <returns>Returns an <c>IdentifiedLayers</c> object containing query results.</returns>
			virtual IdentifiedLayers *Identify(double ProjX, double ProjY, double Tolerance) = 0;

			/// <summary>
			/// Prevents the legend from showing any changes made to it until the <c>UnlockLegend</c> function is called.
			/// The legend maintains a count of the number of locks it has, only redrawing if there are no locks.
			/// </summary>
			virtual void LockLegend() = 0;

			/// <summary>
			/// Unlocking the Legend allows it to redraw and update the view to reflect any changes that were made.
			/// The legend maintains a count of the number of locks it has, only redrawing if there are no locks.
			/// There can never be a negative number of locks.
			/// </summary>
			virtual void UnlockLegend() = 0;

			/// <summary>
			/// Prevents the map from updating due to any changes made to the layers that are loaded until the <c>UnlockMap</c> function is called.
			/// The map maintains a count of the number of locks it has, only redrawing if there are no locks.
			/// </summary>
			virtual void LockMap() = 0;

			/// <summary>
			/// Determines whether the preview map panel is visible.
			/// </summary>
			virtual bool getPreviewVisible() const = 0;
			virtual void setPreviewVisible(bool value) = 0;

			/// <summary>
			/// Determines whether the legend panel is visible.
			/// </summary>
			virtual bool getLegendVisible() const = 0;
			virtual void setLegendVisible(bool value) = 0;

			/// <summary>
			/// Allows the map to redraw entirely when changes are made.
			/// The map maintains a count of the number of locks it has, only redrawing if there are no locks.
			/// There can never be a negative number of locks.
			/// </summary>
			virtual void UnlockMap() = 0;

			/// <summary>
			/// Converts a point in pixel coordinates to a point in projected map units.
			/// </summary>
			/// <param name="PixelX">X coordinate of the original point in pixels.</param>
			/// <param name="PixelY">Y coordinate of the original point in pixels.</param>
			/// <param name="ProjX">ByRef.  X coordinate of the projected point.</param>
			/// <param name="ProjY">ByRef.  Y coordinate of the projected point.</param>
			virtual void PixelToProj(double PixelX, double PixelY, double &ProjX, double &ProjY) = 0;

			/// <summary>
			/// Converts a point in projected map units to a point in screen coordinates.
			/// </summary>
			/// <param name="ProjX">X coordinate of the projected map point.</param>
			/// <param name="ProjY">Y coordinate of the projected map point.</param>
			/// <param name="PixelX">ByRef. X coordinate of the screen point in pixels.</param>
			/// <param name="PixelY">ByRef. Y coordinate of the screen point in pixels.</param>
			virtual void ProjToPixel(double ProjX, double ProjY, double &PixelX, double &PixelY) = 0;

			/// <summary>
			/// Forces the map to redraw.  This function has no effect if the map is locked.
			/// </summary>
			virtual void Redraw() = 0;

			/// <summary>
			/// Shows a tooltip under the cursor on the map.
			/// </summary>
			/// <param name="Text">The text to display in the tooltip.</param>
			/// <param name="Milliseconds">Number of milliseconds before the tooltip automatically disappears.</param>
			virtual void ShowToolTip(const std::wstring &Text, int Milliseconds) = 0;

			/// <summary>
			/// Zooms the view to the maximum extents of all the loaded and visible layers.
			/// </summary>
			virtual void ZoomToMaxExtents() = 0;

			/// <summary>
			/// Zooms the display in by the given factor.
			/// </summary>
			/// <param name="Percent">The percentage to zoom by.</param>
			virtual void ZoomIn(double Percent) = 0;

			/// <summary>
			/// Zooms the display out by the given factor.
			/// </summary>
			/// <param name="Percent">The percentage to zoom by.</param>
			virtual void ZoomOut(double Percent) = 0;

			/// <summary>
			/// Zooms to the previous extent.
			/// </summary>
			virtual void ZoomToPrev() = 0;

			/// <summary>
			/// Retrieves a reference to the active legend.
			/// </summary>
//            LegendControl.Legend LegendControl { get; }

			/// <summary>
			/// The extents history (for previous/next zoom). Object in the arraylist is
			/// a MapWinGIS.Extents object. Last entry is most recent zoom.
			/// </summary>
			virtual System::Collections::ArrayList *getExtentHistory() const = 0;
			virtual void setExtentHistory(System::Collections::ArrayList *value) = 0;

			/// <summary>
			/// Takes a snapshot of the currently visible layers at the extents specified.
			/// </summary>
			/// <param name="Bounds">The area to take the snapshot of.</param>
			virtual MapWinGIS::Image *Snapshot(MapWinGIS::Extents *Bounds) = 0;

			/// <summary>
			/// Gets or sets the background color of the map.
			/// </summary>
			virtual System::Drawing::Color getBackColor() const = 0;
			virtual void setBackColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets the current cursor mode.  The cursor mode can be any of the following:
			/// <list type="bullet">
			/// <item>cmNone</item>
			/// <item>cmPan</item>
			/// <item>cmSelection</item>
			/// <item>cmZoomIn</item>
			/// <item>cmZoomOut</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkCursorMode *getCursorMode() const = 0;
			virtual void setCursorMode(MapWinGIS::tkCursorMode *value) = 0;

			/// <summary>
			/// Returns a <c>MapWindow.Interfaces.Draw</c> interface used to add custom drawing to the map.
			/// </summary>
			virtual MapWindow::Interfaces::Draw *getDraw() const = 0;

			/// <summary>
			/// Gets or sets the amount to pad around the extents when calling <c>ZoomToMaxExtents</c>,
			/// <c>ZoomToLayer</c>, and <c>ZoomToShape</c>.
			/// </summary>
			virtual double getExtentPad() const = 0;
			virtual void setExtentPad(double value) = 0;

			/// <summary>
			/// Gets or sets the map's current extents.
			/// </summary>
			virtual MapWinGIS::Extents *getExtents() const = 0;
			virtual void setExtents(MapWinGIS::Extents *value) = 0;

			/// <summary>
			/// Gets or sets the cursor to use on the map.  The enumeration can be any of the following:
			/// <list type="bullet">
			/// <item>crsrAppStarting</item>
			/// <item>crsrArrow</item>
			/// <item>crsrCross</item>
			/// <item>crsrHelp</item>
			/// <item>crsrIBeam</item>
			/// <item>crsrMapDefault</item>
			/// <item>crsrNo</item>
			/// <item>crsrSizeAll</item>
			/// <item>crsrSizeNESW</item>
			/// <item>crsrSizeNS</item>
			/// <item>crsrSizeNWSE</item>
			/// <item>crsrSizeWE</item>
			/// <item>crsrUpArrow</item>
			/// <item>crsrUserDefined</item>
			/// <item>crsrWait</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkCursor *getMapCursor() const = 0;
			virtual void setMapCursor(MapWinGIS::tkCursor *value) = 0;

			/// <summary>
			/// Indicates that the map should handle file drag-drop events (as opposed to firing a message indicating file(s) were dropped).
			/// </summary>
			virtual bool getHandleFileDrop() const = 0;
			virtual void setHandleFileDrop(bool value) = 0;

			/// <summary>
			/// Gets or sets the <c>MapState</c> string which describes in a single string the entire
			/// map state, including layers and coloring schemes.
			/// </summary>
			virtual std::wstring getMapState() const = 0;
			virtual void setMapState(const std::wstring &value) = 0;

			/// <summary>
			/// Returns a <c>SelectInfo</c> object containing information about all shapes that are selected in the current layer.
			/// </summary>
			virtual SelectInfo *getSelectedShapes() const = 0;

			/// <summary>
			/// Determines whether labels are loaded from and saved to a project-specific label file or from a shapefile-specific label file. Using a project-level label file will create a new subdirectory with the project's name.
			/// </summary>
			virtual bool getLabelsUseProjectLevel() const = 0;
			virtual void setLabelsUseProjectLevel(bool value) = 0;

			/// <summary>
			/// Triggers reloading of field values for the given layer. No action will occur if the layer handle is invalid, not a shapefile, or has no labels.
			/// </summary>
			/// <param name="LayerHandle"></param>
			virtual void LabelsRelabel(int LayerHandle) = 0;

			/// <summary>
			/// Displays the label editor form for the specified layer. No action will occur if the layer handle is invalid or not a shapefile.
			/// </summary>
			/// <param name="LayerHandle"></param>
			virtual void LabelsEdit(int LayerHandle) = 0;

			/// <summary>
			/// Gets or sets whether selection should be persistent.  If selection is persistent, previously selected
			/// shapes are not cleared before selecting the new shapes.  When selection is persistent you must select
			/// nothing to clear the selection.  The default value for this property is false.  When selection is not
			/// persistent, all selected shapes are cleared between selection routines unless the user is holding down
			/// a control or shift key.
			/// </summary>
			virtual bool getSelectionPersistence() const = 0;
			virtual void setSelectionPersistence(bool value) = 0;

			/// <summary>
			/// The tolerance, in projected map units, to use for selection.
			/// </summary>
			virtual double getSelectionTolerance() const = 0;
			virtual void setSelectionTolerance(double value) = 0;

			/// <summary>
			/// Gets or sets the selection method to use.
			/// <list type="bullet">
			/// <item>Inclusion</item>
			/// <item>Intersection</item>
			/// </list>
			/// Inclusion means that the entire shape must be within the selection bounds in order to select
			/// the shape.  Intersection means that only a portion of the shape must be within the selection
			/// bounds in order for the shape to be selected.
			/// </summary>
			virtual MapWinGIS::SelectMode *getSelectMethod() const = 0;
			virtual void setSelectMethod(MapWinGIS::SelectMode *value) = 0;

			/// <summary>
			/// Gets or sets the color used to indicate a selected shape. Select color can also be set using Shapefile.SelectionColor individually for each shapefile.
			/// </summary>
			virtual System::Drawing::Color getSelectColor() const = 0;
			virtual void setSelectColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets a tag for the map.  The tag is a string variable that can be used by a developer
			/// to store any information they desire.
			/// </summary>
			virtual std::wstring getTag() const = 0;
			virtual void setTag(const std::wstring &value) = 0;

			/// <summary>
			/// Gets or sets the handle of the cursor to use when the <c>CursorMode</c> is <c>cmUserDefined</c>.
			/// </summary>
			virtual int getUserCursorHandle() const = 0;
			virtual void setUserCursorHandle(int value) = 0;

			/// <summary>
			/// Gets or sets the default zoom percentage to use when interacting with the map using a mouse.
			/// </summary>
			virtual double getZoomPercent() const = 0;
			virtual void setZoomPercent(double value) = 0;

			/// <summary>
			/// Selects shapes in the mapwindow from the specified point.  The tolerance used is the global
			/// tolerance set through the <c>View.SelectionTolerance</c>.  This function uses the same selection
			/// routines that are called when a user selects with a mouse.
			/// </summary>
			/// <param name="ScreenX">The x coordinate in pixels of the location to select.</param>
			/// <param name="ScreenY">The y coordinate in pixels of the location to select.</param>
			/// <param name="ClearOldSelection">Specifies whether to clear all previously selected shapes or not.</param>
			virtual SelectInfo *Select(int ScreenX, int ScreenY, bool ClearOldSelection) = 0;

			/// <summary>
			/// Selects shapes in the mapwindow from the specified rectangle.  This function uses the
			/// same selection routines that are called when a user selects with a mouse.
			/// </summary>
			/// <param name="ScreenBounds">The rectangle to select shapes with.  This rectangle must be in screen (pixel) coordinates.</param>
			/// <param name="ClearOldSelection">Specifies whether to clear all previously selected shapes or not.</param>
			virtual SelectInfo *Select(System::Drawing::Rectangle ScreenBounds, bool ClearOldSelection) = 0;

			/// <summary>Gets or sets the shape drawing method</summary>
			/// <remarks>Added by Paul Meems on May 12 2010</remarks>
  //          MapWinGIS.tkShapeDrawingMethod ShapeDrawingMethod { get; set; }

			/// <summary>Gets the height of the map control</summary>
			/// <remarks>Added by Paul Meems on May 26 2010</remarks>
			virtual int getMapHeight() const = 0;

			/// <summary>Gets the width of the map control</summary>
			/// <remarks>Added by Paul Meems on May 26 2010</remarks>
			virtual int getMapWidth() const = 0;

			/// <summary>Gets or sets the current scale of the view</summary>
			/// <remarks>Added by Paul Meems on Aug 16 2010</remarks>
			virtual double getScale() const = 0;
			virtual void setScale(double value) = 0;

			/// <summary>Gets if the map is locked or not</summary>
			/// <remarks>Added by Paul Meems on Sept 19 2010</remarks>
			virtual bool getIsMapLocked() const = 0;

			/// <summary>Gets or sets the CanUseImageGrouping property
			/// Used for speeding up images with a lot of NoData values</summary>
			/// <remarks>Added by Paul Meems on Sept 19 2010</remarks>
			virtual bool getCanUseImageGrouping() const = 0;
			virtual void setCanUseImageGrouping(bool value) = 0;

			/// <summary>
			/// Updates the selection of the specified layer. Selection on the other layers is preserved.
			/// </summary>
			/// <param name="sf">Shapefile to update</param>
			/// <param name="Indices">Shape indices involved</param>
			/// <param name="Mode">Operation to use</param>
			/// <returns></returns>
			virtual Interfaces::SelectInfo *UpdateSelection(int LayerHandle, std::vector<int> &Indices, SelectionOperation Mode) = 0;

			/// <summary>
			/// Returns combined extents of all visible layers
			/// </summary>
			virtual MapWinGIS::Extents *getMaxVisibleExtents() const = 0;

			/// <summary>
			/// Redraws both map and legend. Releases lockes if present and returns then after redraw.
			/// </summary>
			virtual void ForceFullRedraw() = 0;

			/// <summary>
			/// Switches to the layers tab of the legend/toolbox window
			/// </summary>
			virtual void ShowLegend() = 0;

			/// <summary>
			/// Switches to the toolbox tab of the legend/toolbox window
			/// </summary>
			virtual void ShowToolbox() = 0;
		};

		/// <summary>
		/// The shape interface contains the prperties and methods relating to a single shape in a shapefile.
		/// </summary>
		class Shape
		{
			/// <summary>
			/// Zooms the display so that this shape fills the view.  The <c>View.ExtentPad</c> will add a little
			/// space around the shape so that is is easy to see the whole shape.
			/// </summary>
		public:
			virtual void ZoomTo() = 0;

			/// <summary>
			/// Gets or sets the color of this shape.
			/// </summary>
			virtual System::Drawing::Color getColor() const = 0;
			virtual void setColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets whether to draw the fill for this shape.  Only applies to polygon shapes.
			/// </summary>
			virtual bool getDrawFill() const = 0;
			virtual void setDrawFill(bool value) = 0;

			/// <summary>
			/// Gets or sets the fill stipple for the shape.  Only applies to polygon shapes.
			///
			/// The valid values for this property are:
			/// <list type="bullet">
			/// <item>fsCustom</item>
			/// <item>fsDiagonalDownLeft</item>
			/// <item>fsDiagonalDownRight</item>
			/// <item>fsHorizontalBars</item>
			/// <item>fsNone</item>
			/// <item>fsPolkaDot</item>
			/// <item>fsVerticalBars</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkFillStipple *getFillStipple() const = 0;
			virtual void setFillStipple(MapWinGIS::tkFillStipple *value) = 0;

			/// <summary>
			/// Gets or sets the line or point size.  If the <c>PointType</c> is <c>ptUserDefined</c> then the
			/// size of the user defined point will be multiplied by the <c>LineOrPointSize</c>.  For all other
			/// points and for lines, the <c>LineOrPointSize</c> is represented in pixels.
			/// </summary>
			virtual float getLineOrPointSize() const = 0;
			virtual void setLineOrPointSize(float value) = 0;

			/// <summary>
			/// Gets or sets the stipple pattern to use for the shape.
			///
			/// The valid values for this property are:
			/// <list type="bullet">
			/// <item>lsCustom</item>
			/// <item>lsDashDotDash</item>
			/// <item>lsDashed</item>
			/// <item>lsDotted</item>
			/// <item>lsNone</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkLineStipple *getLineStipple() const = 0;
			virtual void setLineStipple(MapWinGIS::tkLineStipple *value) = 0;

			/// <summary>
			/// Gets or sets the outline color for this shape.  Only applies to polygon shapes.
			/// </summary>
			virtual System::Drawing::Color getOutlineColor() const = 0;
			virtual void setOutlineColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets the point type for this shape.
			///
			/// The valid values for this property are:
			/// <list type="bullet">
			/// <item>ptCircle</item>
			/// <item>ptDiamond</item>
			/// <item>ptImageList</item>
			/// <item>ptSquare</item>
			/// <item>ptTriangleDown</item>
			/// <item>ptTriangleLeft</item>
			/// <item>ptTriangleRight</item>
			/// <item>ptTriangleUp</item>
			/// <item>ptUserDefined</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkPointType *getPointType() const = 0;
			virtual void setPointType(MapWinGIS::tkPointType *value) = 0;

			/// <summary>
			/// Gets or sets whether this shape is visible or not.
			/// </summary>
			virtual bool getVisible() const = 0;
			virtual void setVisible(bool value) = 0;

			/// <summary>
			/// Shows all vertices for this line or polygon shape.  Vertices can be hidden by calling
			/// <c>HideVertices</c>.
			/// </summary>
			/// <param name="color">Color used to draw vertices.</param>
			/// <param name="vertexSize">Size of the vertices, in pixels.</param>
			virtual void ShowVertices(System::Drawing::Color color, int vertexSize) = 0;

			/// <summary>
			/// Hides all vertices that have been shown by calling <c>ShowVertices</c>.
			/// </summary>
			virtual void HideVertices() = 0;

			/// <summary>
			/// Gets or sets the image index to be used from the list of images for the tkImageList point type.
			/// See also (on the layer interface) UserPointImageListAdd, UserPointImageListCount, ClearUDPointImageList.
			/// </summary>
			virtual long long getShapePointImageListID() const = 0;
			virtual void setShapePointImageListID(long long value) = 0;

			/// <summary>
			/// Gets or sets the percentage of transparency for a given polygon shape.
			/// </summary>
			virtual float getShapeFillTransparency() const = 0;
			virtual void setShapeFillTransparency(float value) = 0;

			// Start Paul Meems May 12 2010 Added missing methods
			virtual System::Drawing::Color getShapeFillColor() const = 0;
			virtual void setShapeFillColor(System::Drawing::Color value) = 0;

			virtual System::Drawing::Color getShapeLineColor() const = 0;
			virtual void setShapeLineColor(System::Drawing::Color value) = 0;

			virtual float getShapeLineWidth() const = 0;
			virtual void setShapeLineWidth(float value) = 0;

			// End Paul Meems May 12 2010 Added missing methods
		};

		/// <summary>
		/// This interface is used to access individual shapes from a shapefile layer.
		/// </summary>
		class Shapes : public System::Collections::IEnumerable
		{
			/// <summary>
			/// Returns the number of shapes in a shapefile.
			/// </summary>
		public:
			virtual int getNumShapes() const = 0;

			/// <summary>
			/// Returns a single shape in the shapefile by it's index.
			/// </summary>
			virtual Shape operator [](int) = 0;
		};

		/// <summary>
		/// This interface is used to access properties and methods for a layer.
		/// </summary>
		class Layer
		{
			///The following was added for plug-in 3.1 version compatibility
			/// <summary>
			/// Deprecated.
			/// </summary>
		public:
			virtual int getLineSeparationFactor() const = 0;
			virtual void setLineSeparationFactor(int value) = 0;

			/// <summary>
			/// Adds a label to this layer.
			/// </summary>
			/// <param name="Text">The text of the label.</param>
			/// <param name="TextColor">The color of the label text.</param>
			/// <param name="xPos">X position in projected map units.</param>
			/// <param name="yPos">Y position in projected map units.</param>
			/// <param name="Justification">Text justification.  Can be hjCenter, hjLeft or hjRight.</param>
			virtual void AddLabel(const std::wstring &Text, System::Drawing::Color TextColor, double xPos, double yPos, MapWinGIS::tkLabelAlignment *Justification) = 0;

			///The following function was added for plug-in 3.1 version compatibility
			/// <summary>
			/// Adds an extended label to this layer.
			/// </summary>
			/// <param name="Text">The text of the label.</param>
			/// <param name="TextColor">The color of the label text.</param>
			/// <param name="xPos">X position in projected map units.</param>
			/// <param name="yPos">Y position in projected map units.</param>
			/// <param name="Justification">Text justification.  Can be hjCenter, hjLeft or hjRight.</param>
			/// <param name="Rotation">The rotation angle for the label.</param>
			virtual void AddLabelEx(const std::wstring &Text, System::Drawing::Color TextColor, double xPos, double yPos, MapWinGIS::tkLabelAlignment *Justification, double Rotation) = 0;

			/// <summary>
			/// Updates the label information file stored for this layer.
			/// </summary>
			virtual void UpdateLabelInfo() = 0;

			/// <summary>
			/// Clears all labels for this layer.
			/// </summary>
			virtual void ClearLabels() = 0;

			/// <summary>
			/// Sets the font to use for all labels on this layer.
			/// </summary>
			/// <param name="FontName">Name of the font or font family.  Example:  "Arial"</param>
			/// <param name="FontSize">Size of the font.</param>
			virtual void Font(const std::wstring &FontName, int FontSize) = 0;

			/// <summary>
			/// Sets the font to use for all labels on this layer.
			/// </summary>
			/// <param name="FontName">Name of the font or font family.  Example:  "Arial"</param>
			/// <param name="FontSize">Size of the font.</param>
			/// <param name="FontStyle">Style of the font: Bold, Italic, Underline</param>
			virtual void Font(const std::wstring &FontName, int FontSize, System::Drawing::FontStyle FontStyle) = 0;

			/// <summary>
			/// Zooms the display to this layer, taking into acount the <c>View.ExtentPad</c>.
			/// </summary>
			virtual void ZoomTo() = 0;

			/// <summary>
			/// Gets the underlying MapWinGIS object for this layer.  The object can be either a
			/// <c>MapWinGIS.Shapefile</c> or a <c>MapWinGIS.Image</c>.  If the layer is a grid layer the
			/// <c>MapWinGIS.Grid</c> object can be retrieved using the <c>GetGridObject</c> method.
			/// </summary>
			virtual std::any GetObject() = 0;

			/// <summary>
			/// Moves this layer to a new position in the layer list.  The highest position is the topmost layer
			/// in the display.
			/// </summary>
			/// <param name="NewPosition">The new position.</param>
			/// <param name="TargetGroup">The group to put this layer in.</param>
			virtual void MoveTo(int NewPosition, int TargetGroup) = 0;

			/// <summary>
			/// Gets or sets the color of this shapefile.  Applies only to shapefiles.  Setting the color of the
			/// shapefile will clear any selected shapes and will also reset each individual shape to the same color.
			/// The coloring scheme will also be overriden.
			/// </summary>
			virtual System::Drawing::Color getColor() const = 0;
			virtual void setColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets whether or not to draw the fill for a polygon shapefile.
			/// </summary>
			virtual bool getDrawFill() const = 0;
			virtual void setDrawFill(bool value) = 0;

			/// <summary>
			/// Gets or sets whether the layer's coloring scheme is expanded in the legend.
			/// </summary>
			virtual bool getExpanded() const = 0;
			virtual void setExpanded(bool value) = 0;

			/// <summary>
			/// Returns the extents of this layer.
			/// </summary>
			virtual MapWinGIS::Extents *getExtents() const = 0;

			/// <summary>
			/// Returns the filename of this layer.  If the layer is memory-based only it may not have a valid filename.
			/// </summary>
			virtual std::wstring getFileName() const = 0;

			/// <summary>
			/// Returns or sets the projection of this layer.
			/// Projections must be / will be in PROJ4 format.
			/// If no projection is present, "" will be returned.
			/// If an invalid projection is provided, it's not guaranteed to be saved!
			/// </summary>
			virtual std::wstring getProjection() const = 0;
			virtual void setProjection(const std::wstring &value) = 0;

			/// <summary>
			/// Gets or sets the stipple pattern to use for the entire shapefile.
			///
			/// The valid values for this property are:
			/// <list type="bullet">
			/// <item>lsCustom</item>
			/// <item>lsDashDotDash</item>
			/// <item>lsDashed</item>
			/// <item>lsDotted</item>
			/// <item>lsNone</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkFillStipple *getFillStipple() const = 0;
			virtual void setFillStipple(MapWinGIS::tkFillStipple *value) = 0;

			/// <summary>
			/// Returns the <c>MapWinGIS.Grid</c> object associated with the layer.  If the layer is not a
			/// grid layer, "Nothing" will be returned.
			/// </summary>
			virtual MapWinGIS::Grid *getGetGridObject() const = 0;

			/// <summary>
			/// Returns the layer handle of this layer.  The MapWindow automatically sets the <c>LayerHandle</c> for the layer, and it cannot be reset.
			/// </summary>
			virtual int getHandle() const = 0;
			virtual void setHandle(int value) = 0;

			///The following label properties were added for plug-in 3.1 version compatibility
			/// <summary>
			/// Determines the distance from the label point to the text for the label in pixels.
			/// </summary>
			virtual int getLabelsOffset() const = 0;
			virtual void setLabelsOffset(int value) = 0;

			/// <summary>
			/// Determines whether labels are scaled for this layer.
			/// </summary>
			virtual bool getLabelsScale() const = 0;
			virtual void setLabelsScale(bool value) = 0;

			/// <summary>
			/// Determines the color of the labels shadows.
			/// </summary>
			virtual System::Drawing::Color getLabelsShadowColor() const = 0;
			virtual void setLabelsShadowColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Deprecated.
			/// </summary>
			virtual void HatchingRecalculate() = 0;

			/// <summary>
			/// Determines whether labels are shadowed for this layer.
			/// </summary>
			virtual bool getLabelsShadow() const = 0;
			virtual void setLabelsShadow(bool value) = 0;

			/// <summary>
			/// Turns labels on or off for this layer.
			/// </summary>
			virtual bool getLabelsVisible() const = 0;
			virtual void setLabelsVisible(bool value) = 0;

			/// <summary>
			/// Determines whether MapWinGIS ocx will hide labels which collide with already drawn labels or not.
			/// </summary>
			virtual bool getUseLabelCollision() const = 0;
			virtual void setUseLabelCollision(bool value) = 0;

			/// <summary>
			/// Returns the type of this layer.  Valid values are:
			/// <list type="bullet">
			/// <item>Grid</item>
			/// <item>Image</item>
			/// <item>Invalid</item>
			/// <item>LineShapefile</item>
			/// <item>PointShapefile</item>
			/// <item>PolygonShapefile</item>
			/// </list>
			/// </summary>
			virtual eLayerType getLayerType() const = 0;

			/// <summary>
			/// Gets or sets the coloring scheme.  The <c>Shapefile</c> and <c>Grid</c> objects each have
			/// their own coloring scheme object.  It is important to cast the <c>ColoringScheme</c> to the
			/// proper type.
			/// </summary>
			virtual std::any getColoringScheme() const = 0;
			virtual void setColoringScheme(const std::any &value) = 0;

			/// <summary>
			/// Deprecated. Use Shapefile.DefaultDrawingOptions instead.
			/// </summary>
			virtual MapWindow::Interfaces::ShapefileFillStippleScheme *getFillStippleScheme() const = 0;
			virtual void setFillStippleScheme(MapWindow::Interfaces::ShapefileFillStippleScheme *value) = 0;

			/// <summary>
			/// Gets or sets the hatching line color. This is used to define hatch patterns for polygon shapes.
			/// </summary>
			virtual System::Drawing::Color getFillStippleLineColor() const = 0;
			virtual void setFillStippleLineColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets the hatching transparency. This is used to define hatch patterns for polygon shapes.
			/// </summary>
			virtual bool getFillStippleTransparency() const = 0;
			virtual void setFillStippleTransparency(bool value) = 0;

			/// <summary>
			/// Gets or sets the icon to use in the legend for this layer.
			/// </summary>
			virtual std::any getIcon() const = 0;
			virtual void setIcon(const std::any &value) = 0;

			/// <summary>
			/// Gets or sets the line or point size.  If the <c>PointType</c> is <c>ptUserDefined</c> then the
			/// size of the user defined point will be multiplied by the <c>LineOrPointSize</c>.  For all other
			/// points and for lines, the <c>LineOrPointSize</c> is represented in pixels.
			/// </summary>
			virtual float getLineOrPointSize() const = 0;
			virtual void setLineOrPointSize(float value) = 0;

			/// <summary>
			/// Allows you to force the expansion box option to be shown, e.g. you're planning to use ExpansionBoxCustomRenderFunction.
			/// </summary>
			virtual bool getExpansionBoxForceAllowed() const = 0;
			virtual void setExpansionBoxForceAllowed(bool value) = 0;

			/// <summary>
			/// Allows you to render the expanded region of a layer yourself. Useful with ExpansionBoxForceAllowed=true.
			/// If you use this, you must also set ExpansionBoxCustomHeight.
			/// </summary>
	 //       LegendControl.ExpansionBoxCustomRenderer ExpansionBoxCustomRenderFunction { get; set; }

			/// <summary>
			/// Tells the legend how high your custom rendered legend will be, so that it can
			/// arrange items around it.
			/// </summary>
   //         LegendControl.ExpansionBoxCustomHeight ExpansionBoxCustomHeightFunction { get; set; }

			/// <summary>
			/// Gets or sets the stipple pattern to use for the entire shapefile.
			///
			/// The valid values for this property are:
			/// <list type="bullet">
			/// <item>lsCustom</item>
			/// <item>lsDashDotDash</item>
			/// <item>lsDashed</item>
			/// <item>lsDotted</item>
			/// <item>lsNone</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkLineStipple *getLineStipple() const = 0;
			virtual void setLineStipple(MapWinGIS::tkLineStipple *value) = 0;

			/// <summary>
			/// Gets or sets the layer name.
			/// </summary>
			virtual std::wstring getName() const = 0;
			virtual void setName(const std::wstring &value) = 0;

			/// <summary>
			/// Gets or sets the outline color for this layer.  Only applies to polygon shapefile layers.
			/// </summary>
			virtual System::Drawing::Color getOutlineColor() const = 0;
			virtual void setOutlineColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets the point type for this shapefile.
			///
			/// The valid values for this property are:
			/// <list type="bullet">
			/// <item>ptCircle</item>
			/// <item>ptDiamond</item>
			/// <item>ptSquare</item>
			/// <item>ptTriangleDown</item>
			/// <item>ptTriangleLeft</item>
			/// <item>ptTriangleRight</item>
			/// <item>ptTriangleUp</item>
			/// <item>ptUserDefined</item>
			/// </list>
			/// </summary>
			virtual MapWinGIS::tkPointType *getPointType() const = 0;
			virtual void setPointType(MapWinGIS::tkPointType *value) = 0;

			/// <summary>
			/// Gets or sets the position of the layer without respect to any group.
			/// </summary>
			virtual int getGlobalPosition() const = 0;
			virtual void setGlobalPosition(int value) = 0;

			/// <summary>
			/// Gets or sets the position of the layer within a group.
			/// </summary>
			virtual int getGroupPosition() const = 0;
			virtual void setGroupPosition(int value) = 0;

			/// <summary>
			/// Gets or sets the handle of the group that this layer belongs to.
			/// </summary>
			virtual int getGroupHandle() const = 0;
			virtual void setGroupHandle(int value) = 0;

			/// <summary>
			/// This property gives access to all shapes in the layer.  Only applies to shapefile layers.
			/// </summary>
			virtual MapWindow::Interfaces::Shapes *getShapes() const = 0;

			///The following property was added for plug-in 3.1 version compatibility
			/// <summary>
			/// This property allows the user to select the standard view width for the layer.
			/// </summary>
			virtual double getStandardViewWidth() const = 0;
			virtual void setStandardViewWidth(double value) = 0;

			/// <summary>
			/// Gets or sets the tag for this layer.  The tag is simply a string that can be used by the
			/// programmer to store any information desired.
			/// </summary>
			virtual std::wstring getTag() const = 0;
			virtual void setTag(const std::wstring &value) = 0;

			/// <summary>
			/// Gets or sets the color that represents transparent in an <c>Image</c> layer.
			/// </summary>
			virtual System::Drawing::Color getImageTransparentColor() const = 0;
			virtual void setImageTransparentColor(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets the color that represents the end of transparency in an <c>Image</c> layer.
			/// </summary>
			virtual System::Drawing::Color getImageTransparentColor2() const = 0;
			virtual void setImageTransparentColor2(System::Drawing::Color value) = 0;

			/// <summary>
			/// Gets or sets whether to use transparency on an <c>Image</c> layer.
			/// </summary>
			virtual bool getUseTransparentColor() const = 0;
			virtual void setUseTransparentColor(bool value) = 0;

			/// <summary>
			/// Gets or sets the user defined line stipple.  A line stipple is simply a 32-bit integer
			/// whose bits define a pattern that can be displayed on the screen.  For example, the value
			/// 0011 0011 in binary would represent a dashed line (  --  --).
			/// </summary>
			virtual int getUserLineStipple() const = 0;
			virtual void setUserLineStipple(int value) = 0;

			/// <summary>
			/// Gets a single row in the user defined line stipple.  There are 32 rows in a fill stipple
			/// (0-31).  Each row is defined the same way as a <c>UserLineStipple</c>.
			/// </summary>
			/// <param name="Row">The index of the row to get.  Must be between 0 and 31 inclusive.</param>
			/// <returns>A single stipple row.</returns>
			virtual int GetUserFillStipple(int Row) = 0;

			/// <summary>
			/// Sets a single row in the user defined line stipple. Deprecated.
			/// </summary>
			/// <param name="Row">The index of the row to set.  Must be between 0 and 31 inclusive.</param>
			/// <param name="Value">The row value to set in the fill stipple.</param>
			virtual void SetUserFillStipple(int Row, int Value) = 0;

			/// <summary>
			/// Gets or sets the user defined point image for this layer.  To display the user defined point
			/// the layer's <c>PointType</c> must be set to <c>ptUserDefined</c>.
			/// </summary>
			virtual MapWinGIS::Image *getUserPointType() const = 0;
			virtual void setUserPointType(MapWinGIS::Image *value) = 0;

			/// <summary>
			/// Gets or sets whether the layer is visible.
			/// </summary>
			virtual bool getVisible() const = 0;
			virtual void setVisible(bool value) = 0;

			/// <summary>
			/// Shows all vertices for the entire shapefile.  Applies only to line and polygon shapefiles.
			/// </summary>
			/// <param name="color">The color to draw vertices with.</param>
			/// <param name="vertexSize">The size of each vertex.</param>
			virtual void ShowVertices(System::Drawing::Color color, int vertexSize) = 0;

			/// <summary>
			/// (Doesn't apply to line shapefiles)
			/// Indicates whether the vertices of a line or polygon are visible.
			/// </summary>
			virtual bool getVerticesVisible() const = 0;
			virtual void setVerticesVisible(bool value) = 0;

			/// <summary>
			/// Hides all vertices in the shapefile.  Only applies to line and polygon shapefiles.
			/// </summary>
			virtual void HideVertices() = 0;

			/// <summary>
			/// Gets or sets the scale where the layer changes from visible to not visible or vice versa.
			///
			/// If the map is zoomed beyond this scale, the layer is invisible until the map is zoomed to
			/// be within this scale.
			/// </summary>
			virtual double getDynamicVisibilityScale() const = 0;
			virtual void setDynamicVisibilityScale(double value) = 0;

			/// <summary>
			/// Gets or sets the extents where the layer changes from visible to not visible or vice versa.
			///
			/// If the map is zoomed beyond these extents, the layer is invisible until the map is zoomed to
			/// be within these extents.
			/// </summary>
			virtual MapWinGIS::Extents *getDynamicVisibilityExtents() const = 0;
			virtual void setDynamicVisibilityExtents(MapWinGIS::Extents *value) = 0;

			/// <summary>
			/// Specifies whether or not to use <c>DynamicVisibility</c>.
			/// </summary>
			virtual bool getUseDynamicVisibility() const = 0;
			virtual void setUseDynamicVisibility(bool value) = 0;

			/// <summary>
			/// Gets or sets the minimum scale at which the layer is still visible when dynamic visiblity is used
			/// </summary>
			virtual double getMinVisibleScale() const = 0;
			virtual void setMinVisibleScale(double value) = 0;

			/// <summary>
			/// Gets or sets the maximium scale at which the layer is still visible when dynamic visiblity is used
			/// </summary>
			virtual double getMaxVisibleScale() const = 0;
			virtual void setMaxVisibleScale(double value) = 0;

			/// <summary>
			/// Causes the labels for a layer to be cleared and reloaded from the specified label (.lbl) file.
			/// </summary>
			/// <param name="lblFilename">Label file to reload for the layer.</param>
			virtual void ReloadLabels(const std::wstring &lblFilename) = 0;

			/// <summary>
			/// Deprecated.
			/// </summary>
			/// <param name="newValue">The new image to add.</param>
			/// <returns>The index for this image, to be passed to ShapePointImageListID or other functions.</returns>
			virtual long long UserPointImageListAdd(MapWinGIS::Image *newValue) = 0;

			/// <summary>
			/// Deprecated.
			/// </summary>
			/// <param name="ImageIndex">The image index to retrieve.</param>
			/// <returns>The index associated with this index; or null/nothing if nonexistant.</returns>
			virtual MapWinGIS::Image *UserPointImageListItem(long long ImageIndex) = 0;

			/// <summary>
			/// Deprecated.
			/// </summary>
			virtual void ClearUDPointImageList() = 0;

			/// <summary>
			/// Deprecated.
			/// </summary>
			/// <returns>The count of items in the image list.</returns>
			virtual long long UserPointImageListCount() = 0;

			/// <summary>
			/// Indicates whether to skip over the layer when saving a project.
			/// </summary>
			virtual bool getSkipOverDuringSave() const = 0;
			virtual void setSkipOverDuringSave(bool value) = 0;

			/// <summary>
			/// Indicates whether to skip over the layer when drawing the legend.
			/// </summary>
			virtual bool getHideFromLegend() const = 0;
			virtual void setHideFromLegend(bool value) = 0;

			/// <summary>
			/// Gets or sets the percentage of transparency for a given polygon shapefile layer.
			/// </summary>
			virtual float getShapeLayerFillTransparency() const = 0;
			virtual void setShapeLayerFillTransparency(float value) = 0;

			/// <summary>
			/// Gets or sets the percentage of transparency for a given image layer.
			/// </summary>
			virtual float getImageLayerFillTransparency() const = 0;
			virtual void setImageLayerFillTransparency(float value) = 0;

			/// <summary>
			/// Deprecated.
			/// </summary>
			virtual MapWindow::Interfaces::ShapefilePointImageScheme *getPointImageScheme() const = 0;
			virtual void setPointImageScheme(MapWindow::Interfaces::ShapefilePointImageScheme *value) = 0;

			/// <summary>
			/// Saves the shapefile rendering properties to the specified filename.
			/// Function call is ignored if the layer is a grid.
			/// </summary>
			/// <param name="saveToFilename">The filename.</param>
			/// <returns>True on success</returns>
			virtual bool SaveShapeLayerProps(const std::wstring &saveToFilename) = 0;

			/// <summary>
			/// Saves the shapefile rendering properties to a .mwsr file whose base filename matches the shapefile.
			/// Function call is ignored and returns false if the layer is a grid.
			/// </summary>
			/// <returns>True on success</returns>
			virtual bool SaveShapeLayerProps() = 0;

			/// <summary>
			/// Loads the shapefile rendering properties from the specified filename.
			/// Function call is ignored and returns false if the layer is a grid.
			/// </summary>
			/// <param name="loadFromFilename">The filename.</param>
			/// <returns>True on success</returns>
			virtual bool LoadShapeLayerProps(const std::wstring &loadFromFilename) = 0;

			/// <summary>
			/// Loads the shapefile rendering properties from a .mwsr file whose base filename matches the shapefile.
			/// If the file isn't found, false is returned.
			/// Function call is ignored and returns false if the layer is a grid.
			/// </summary>
			/// <returns>True on success</returns>
			virtual bool LoadShapeLayerProps() = 0;

			/// <summary>
			/// Loads shapefile categories from the specified filename.  
			/// Supports files created by Categories dialog (.mwleg extention).
			/// </summary>
			/// <param name="filename">The filename.</param>
			/// <returns>True on success</returns>
			virtual bool LoadShapefileCategories(const std::wstring &filename) = 0;

			/// <summary>
			/// Serializes the state of the shapefile categories class and saves it to the specified file.
			/// Works only for shapefile layers. 
			/// </summary>
			/// <param name="filename">The filename.</param>
			/// <returns>True on success</returns>
			virtual bool SaveShapefileCategories(const std::wstring &filename) = 0;

			/// <summary>Create or overwrite .mwsymb file</summary>
			/// <returns>True on success</returns>
			/// <remarks>Available since v4.8.7</remarks>
			virtual bool SaveOptions() = 0;

			/// <summary>Create or overwrite .mwsymb file</summary>
			/// <returns>True on success</returns>
			/// <param name="filename">The filename.</param>
			/// <remarks>Available since v4.8.7</remarks>
			virtual bool SaveOptions(const std::wstring &filename) = 0;

			/// <summary>Load .mwsymb file</summary>
			/// <returns>True on success</returns>
			/// <remarks>Available since v4.8.7</remarks>
			virtual bool LoadOptions() = 0;

			/// <summary>Load .mwsymb file</summary>
			/// <returns>True on success</returns>
			/// <param name="filename">The filename.</param>
			/// <remarks>Available since v4.8.7</remarks>
			virtual bool LoadOptions(const std::wstring &filename) = 0;

			/// <summary>
			/// Returns information about the given layer in a human-readible string.
			/// </summary>
			virtual std::wstring ToString() = 0;

			// Start Paul Meems May 12 2010 Added missing methods
			virtual System::Drawing::Color getShapeLayerFillColor() const = 0;
			virtual void setShapeLayerFillColor(System::Drawing::Color value) = 0;

			virtual System::Drawing::Color getShapeLayerLineColor() const = 0;
			virtual void setShapeLayerLineColor(System::Drawing::Color value) = 0;

			virtual System::Drawing::Color getShapeLayerPointColor() const = 0;
			virtual void setShapeLayerPointColor(System::Drawing::Color value) = 0;

			virtual float getShapeLayerPointSize() const = 0;
			virtual void setShapeLayerPointSize(float value) = 0;

			// End Paul Meems May 12 2010 Added missing methods

			/// <summary>
			/// Returns layer selection. In case of none shapefile layer returns empty reference.
			/// </summary>
			virtual SelectInfo *getSelectedShapes() const = 0;

			/// <summary>
			/// Clears selection for shapefile layer.
			/// </summary>
			virtual void ClearSelection() = 0;

			/// <summary>
			/// Returns custom object associated with layer. Can be used by plug-in developers to store extensibility classes.
			/// </summary>
			/// <param name="key">A key of object to return</param>
			/// <returns>Custom object associated with layer or null if no object exists for specified key</returns>
			virtual std::any GetCustomObject(const std::wstring &key) = 0;

			/// <summary>
			/// Sets custom object associated with layer. Can be used by plug-in developers to store extensibility classes.
			/// </summary>
			/// <param name="obj">Custom object</param>
			/// <param name="key">A key of object to access it later</param>
			virtual void SetCustomObject(std::any obj, const std::wstring &key) = 0;


		};


		/// <summary>
		/// The layers interface manages all the layers in the MapWindow.
		/// </summary>
		class Layers : public System::Collections::IEnumerable, public std::vector<MapWindow::Interfaces::Layer*>
		{
			/// <summary>
			/// Removes all layers from the map.
			/// </summary>
		public:
			virtual void Clear() = 0;

			/// <summary>
			/// Moves a layer to another position and/or group.
			/// </summary>
			/// <param name="Handle">Handle of the layer to move.</param>
			/// <param name="NewPosition">New position in the target group.</param>
			/// <param name="TargetGroup">Group to move the layer to.</param>
			virtual void MoveLayer(int Handle, int NewPosition, int TargetGroup) = 0;

			/// <summary>
			/// Removes the layer from the MapWindow.
			/// </summary>
			/// <param name="LayerHandle"></param>
			virtual void Remove(int LayerHandle) = 0;

			/// <summary>
			/// Returns true if the layer handle specified belongs to a valid layer.  Drawing layers are not
			/// considered normal layers so this function will not return consistent results if a drawing
			/// layer is passed in.
			/// </summary>
			/// <param name="LayerHandle">Handle of the layer to check.</param>
			/// <returns>True if the layer handle is valid.  False otherwise.</returns>
			virtual bool IsValidHandle(int LayerHandle) = 0;

			/// <summary>
			/// Default add layer overload.  Displays an open file dialog
			/// </summary>
			/// <returns>An array of <c>MapWindow.Interfaces.Layer</c> objects.</returns>
			virtual std::vector<Layer*> Add() = 0;

			/// <summary>
			/// Adds a layer by filename.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(const std::wstring &Filename) = 0;

			/// <summary>
			/// Adds a layer by filename.  The layer name is also set.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(const std::wstring &Filename, const std::wstring &LayerName) = 0;

			/// <summary>
			/// Adds an <c>Image</c> layer to the MapWindow.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Image *&ImageObject) = 0;

			/// <summary>
			/// Adds an <c>Image</c> layer to the MapWindow with the specified layer name.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Image *&ImageObject, const std::wstring &LayerName) = 0;

			// Start Paul Meems May 28 2010
			/// <summary>
			/// Adds an <c>Image</c> layer to the MapWindow with the specified layer name.
			/// </summary>
			/// <param name="ImageObject">The image object</param>
			/// <param name="LayerName">Tha name of the layer</param>
			/// <param name="Visible">Visibility of the layer</param>
			/// <param name="TargetGroup">Add to which group, -1 means top group</param>
			/// <param name="LayerPosition">On what layer position, -1 means top position</param>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Image *&ImageObject, const std::wstring &LayerName, bool Visible, int TargetGroup, int LayerPosition) = 0;

			// End Paul Meems May 28 2010

			/// <summary>
			/// Adds a <c>Shapefile</c> layer to the MapWindow.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Shapefile *&ShapefileObject) = 0;

			/// <summary>
			/// Adds a <c>Shapefile</c> layer to the MapWindow with the specified layer name.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Shapefile *&ShapefileObject, const std::wstring &LayerName) = 0;

			/// <summary>
			/// Adds a <c>Shapefile</c> layer to the MapWindow with the specified properties.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Shapefile *&ShapefileObject, const std::wstring &LayerName, int Color, int OutlineColor) = 0;

			/// <summary>
			/// Adds a <c>Shapefile</c> layer to the MapWindow with the specified properties.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Shapefile *&ShapefileObject, const std::wstring &LayerName, int Color, int OutlineColor, int LineOrPointSize) = 0;

			/// <summary>
			/// Adds a <c>Grid</c> layer to the MapWindow.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Grid *&GridObject) = 0;

			/// <summary>
			/// Adds a <c>Grid</c> layer to the MapWindow, with the specified coloring scheme.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Grid *&GridObject, MapWinGIS::GridColorScheme *ColorScheme) = 0;

			/// <summary>
			/// Adds a <c>Grid</c> layer to the MapWindow with the specified layer name.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Grid *&GridObject, const std::wstring &LayerName) = 0;

			/// <summary>
			/// Adds a <c>Grid</c> object to the MapWindow with the specified properties.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(MapWinGIS::Grid *&GridObject, MapWinGIS::GridColorScheme *ColorScheme, const std::wstring &LayerName) = 0;

			/// <summary>
			/// Gets or sets the current layer handle.
			/// </summary>
			virtual int getCurrentLayer() const = 0;
			virtual void setCurrentLayer(int value) = 0;

			/// <summary>
			/// Finds a layer handle when given the global position of a layer.
			/// </summary>
			/// <param name="GlobalPosition">Position in the layers list, disregarding groups.</param>
			/// <returns>The handle of the layer at the specified position, or -1 if no layer is found there.</returns>
			virtual int GetHandle(int GlobalPosition) = 0;

			/// <summary>
			/// Returns the layer object corresponding the the specified <c>LayerHandle</c>
			/// </summary>
			virtual Layer operator [](int) = 0;

			/// <summary>
			/// Returns the number of layers loaded in the MapWindow.  Drawing layers are not counted.
			/// </summary>
			virtual int getNumLayers() const = 0;

			/// <summary>
			/// Rebuilds a grid layer using the specified <c>GridColorScheme</c>
			/// </summary>
			/// <param name="LayerHandle">Handle of the grid layer.</param>
			/// <param name="GridObject">Grid object corresponding to that layer handle.</param>
			/// <param name="ColorScheme">Coloring scheme to use when rebuilding.</param>
			/// <returns></returns>
			virtual bool RebuildGridLayer(int LayerHandle, MapWinGIS::Grid *GridObject, MapWinGIS::GridColorScheme *ColorScheme) = 0;

			/// <summary>
			/// Allows access to group properties in the legend.
			/// </summary>
   //         LegendControl.Groups Groups { get; }

			/// <summary>
			/// Adds a layer by filename.  The layer name is also set, as well as the legend visibility.
			/// </summary>
			/// <returns>Returns a <c>Layer</c> object.</returns>
			virtual Layer *Add(const std::wstring &Filename, const std::wstring &LayerName, bool VisibleInLegend) = 0;

			/// <summary>
			/// Adds a layer to the map, optionally placing it above the currently selected layer (otherwise at top of layer list).
			/// </summary>
			/// <param name="Visible">Whether or not the layer is visible upon adding it</param>
			/// <param name="PlaceAboveCurrentlySelected">Whether the layer should be placed above currently selected layer, or at top of layer list.</param>
			/// <param name="Filename">The name of the file to add.</param>
			/// <param name="LayerName">The name of the layer, as displayed in the legend.</param>
			virtual Layer *Add(const std::wstring &Filename, const std::wstring &LayerName, bool Visible, bool PlaceAboveCurrentlySelected) = 0;

			/// <summary>
			/// Starts the session. During the session there a common projection mismatch report will be used, map, legend and buttons won't be updated
			/// </summary>
			virtual void StartAddingSession() = 0;

			/// <summary>
			/// Stops the session. During the session there a common projection mismatch report will be used, map, legend and buttons won't be updated
			/// </summary>
			virtual void StopAddingSession() = 0;

			/// <summary>
			/// Stops the session. During the session there a common projection mismatch report will be used, map, legend and buttons won't be updated
			/// </summary>
			virtual void StopAddingSession(bool zoomToExtents) = 0;
		};

		/// <summary>
		/// The <c>AppInfo</c> interface allows access to MapWindow-related data like versions, whether to display splash screens, and the help file path.
		/// </summary>
		class AppInfo
		{
			/// <summary>
			/// The path to the help file to be displayed from the Help menu.
			/// </summary>
		public:
			virtual std::wstring getHelpFilePath() const = 0;
			virtual void setHelpFilePath(const std::wstring &value) = 0;

			/// <summary>
			/// Whether to display a splash screen on starting the application
			/// </summary>
			virtual bool getUseSplashScreen() const = 0;
			virtual void setUseSplashScreen(bool value) = 0;

			/// <summary>
			/// The name of the plugin responsible for displaying a custom welcome screen
			/// in response to the WELCOME_SCREEN message.
			/// </summary>
			virtual std::wstring getWelcomePlugin() const = 0;
			virtual void setWelcomePlugin(const std::wstring &value) = 0;

			/// <summary>
			/// The image to be displayed on the splash screen.
			/// </summary>
			virtual System::Drawing::Image *getSplashPicture() const = 0;
			virtual void setSplashPicture(System::Drawing::Image *value) = 0;

			/// <summary>
			/// The icon to be displayed as the default form icon
			/// </summary>
			virtual System::Drawing::Icon *getFormIcon() const = 0;
			virtual void setFormIcon(System::Drawing::Icon *value) = 0;

			/// <summary>
			/// How long the splash screen should be displayed
			/// </summary>
			virtual double getSplashTime() const = 0;
			virtual void setSplashTime(double value) = 0;

			/// <summary>
			/// The default directory for file dialogs
			/// </summary>
			virtual std::wstring getDefaultDir() const = 0;
			virtual void setDefaultDir(const std::wstring &value) = 0;

			/// <summary>
			/// The URL to be displayed on the Help->About dialog.
			/// </summary>
			virtual std::wstring getURL() const = 0;
			virtual void setURL(const std::wstring &value) = 0;

			/// <summary>
			/// The name of the main application.
			/// </summary>
			virtual std::wstring getApplicationName() const = 0;
			virtual void setApplicationName(const std::wstring &value) = 0;

			/// <summary>
			/// Whether or not to show a welcome screen (overriding the Splash Screen)
			/// </summary>
			virtual bool getShowWelcomeScreen() const = 0;
			virtual void setShowWelcomeScreen(bool value) = 0;

			/// <summary>
			/// Whether or not to show a MapWindowVersion
			/// </summary>
			virtual bool getShowMapWindowVersion() const = 0;
			virtual void setShowMapWindowVersion(bool value) = 0;

			/// <summary>
			/// Whether or not to show a FloatingScalebar
			/// </summary>
			virtual bool getShowFloatingScalebar() const = 0;
			virtual void setShowFloatingScalebar(bool value) = 0;

			 /// <summary>
			/// Whether or not to show a label for the redraw speed
			/// </summary>
			virtual bool getShowRedrawSpeed() const = 0;
			virtual void setShowRedrawSpeed(bool value) = 0;

			/// <summary>
			/// Defines behavior for loading visualazation options while loading data layer
			/// </summary>
			virtual SymbologyBehavior getSymbologyLoadingBehavior() const = 0;
			virtual void setSymbologyLoadingBehavior(SymbologyBehavior value) = 0;

			/// <summary>
			/// List of EPSG codes for favorite projections
			/// </summary>
			virtual std::vector<int> getFavoriteProjections() const = 0;

			/// <summary>
			/// Defines application behavior when layer being added has no projection
			/// </summary>
			virtual MapWindow::Interfaces::ProjectionAbsenceBehavior getProjectionAbsenceBehavior() const = 0;
			virtual void setProjectionAbsenceBehavior(MapWindow::Interfaces::ProjectionAbsenceBehavior value) = 0;

			/// <summary>
			/// Defines application behavior when projection of the layer being added is different from project one
			/// </summary>
			virtual MapWindow::Interfaces::ProjectionMismatchBehavior getProjectionMismatchBehavior() const = 0;
			virtual void setProjectionMismatchBehavior(MapWindow::Interfaces::ProjectionMismatchBehavior value) = 0;

			/// <summary>
			/// Gets or sets the value which indicates whether the user should be prompted in each case projection mismatch situation
			/// </summary>
			virtual bool getNeverShowProjectionDialog() const = 0;
			virtual void setNeverShowProjectionDialog(bool value) = 0;

			/// <summary>
			/// Gets or sets the values which indicates whether report about projection mismatch should be shown after loading the layers
			/// </summary>
			virtual bool getShowLoadingReport() const = 0;
			virtual void setShowLoadingReport(bool value) = 0;
		};

		/// <summary>
		/// Delegate for ProjectionChanged event
		/// </summary>
		using ProjectionChangedDelegate = std::function<void (MapWinGIS::GeoProjection *oldProjection, MapWinGIS::GeoProjection *newProjection)>;

		/// <summary>
		/// Delegate for ProjectionChanged event
		/// </summary>
		using OnUpdateTableJoinDelegate = std::function<void (const std::wstring &filename, const std::wstring &fieldNames, const std::wstring &joinOptions, MapWinGIS::Table *tableToFill)>;

		/// <summary>
		/// The <c>Project</c> interface manages the project and configuration files in the MapWindow.
		/// </summary>
		class Project
		{
			/// <summary>
			/// Occurs when project projection is changed
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event OnUpdateTableJoinDelegate OnUpdateTableJoin;

			/// <summary>
			/// Occurs when project projection is changed
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event ProjectionChangedDelegate ProjectionChanged;

			/// <summary>
			/// Returns the filename of the configuration file that was used to load the current MapWindow project.
			/// </summary>
		public:
			virtual std::wstring getConfigFileName() const = 0;

			/// <summary>
			/// Returns the filename of the current project.
			/// </summary>
			virtual std::wstring getFileName() const = 0;

			/// <summary>
			/// Saves the current project.
			/// </summary>
			/// <param name="Filename">Filename to save the project as.</param>
			/// <returns>Returns true if successful.</returns>
			virtual bool Save(const std::wstring &Filename) = 0;

			/// <summary>
			/// Saves a copy of the current project.
			/// </summary>
			/// <param name="Filename">Filename to save the project as.</param>
			/// <returns>Returns true if successful.</returns>
			virtual bool SaveCopy(const std::wstring &Filename) = 0;

			/// <summary>
			/// Loads a symbology for a specified layer from a project file. Assume the filename and layer name of the specified layer can be found in the project file
			/// </summary>
			/// <param name="Filename">Filename of the project file to load symbology from.</param>
			/// <param name="handle">The handle of the layer you want to load symbology for</param>
			/// <returns>Returns true if successful.</returns>
			virtual bool LoadLayerSymbologyFromProjectFile(const std::wstring &Filename, int Handle) = 0;

			/// <summary>
			/// Loads a project file.
			/// </summary>
			/// <param name="Filename">Filename of the project to load.</param>
			/// <returns>Returns true if successful.</returns>
			virtual bool Load(const std::wstring &Filename) = 0;

			/// <summary>
			/// Loads a project file into the current project as a subgroup.
			/// </summary>
			/// <param name="Filename">Filename of the project to load.</param>
			virtual void LoadIntoCurrentProject(const std::wstring &Filename) = 0;

			/// <summary>
			/// Saves the current configuration to a configuration file.
			/// </summary>
			/// <param name="Filename">The filename to save the configuration as.</param>
			/// <returns>Returns true if successful.</returns>
			virtual bool SaveConfig(const std::wstring &Filename) = 0;

			/// <summary>
			/// Gets or sets the project modified flag.
			/// </summary>
			virtual bool getModified() const = 0;
			virtual void setModified(bool value) = 0;

			/// <summary>
			/// Return or set the current project projection, in the format
			/// "+proj=tmerc +ellps=WGS84 etc etc +datum=WGS84"
			/// </summary>
			virtual std::wstring getProjectProjection() const = 0;
			virtual void setProjectProjection(const std::wstring &value) = 0;

			/// <summary>
			/// Gets ot sets the reference to class managing projection
			/// </summary>
			virtual MapWinGIS::GeoProjection *getGeoProjection() const = 0;
			virtual void setGeoProjection(MapWinGIS::GeoProjection *value) = 0;

			/// <summary>
			/// Returns whether the configuration file specified by the project has been loaded.
			/// </summary>
			virtual bool getConfigLoaded() const = 0;

			/// <summary>
			/// Returns an ArrayList of the recent projects (the full path to the projects)
			/// </summary>
			virtual System::Collections::ArrayList *getRecentProjects() const = 0;

			/// <summary>
			/// Return or set the current map units, in the format
			/// "Meters", "Feet", etc
			/// </summary>
			virtual std::wstring getMapUnits() const = 0;
			virtual void setMapUnits(const std::wstring &value) = 0;

			/// <summary>
			/// Return or set the current alternate display units, in the format
			/// "Meters", "Feet", etc
			/// </summary>
			virtual std::wstring getMapUnitsAlternate() const = 0;
			virtual void setMapUnitsAlternate(const std::wstring &value) = 0;

			/// <summary>
			/// Gets or sets the option to save shape-level formatting.
			/// </summary>
			virtual bool getSaveShapeSettings() const = 0;
			virtual void setSaveShapeSettings(bool value) = 0;
		};

		/// <summary>
		/// The IMapWin interface is the root interface for the MapWindow.  All other interfaces can be accessed or used through this interface.
		/// </summary>
		class IMapWin
		{
			/// <summary>
			/// Refreshes the MapWindow display.
			/// </summary>
		public:
			virtual void Refresh() = 0;

			/// <summary>
			/// Gets the last error message set.  Note:  This error message could have been set at any time.
			/// </summary>
			virtual std::wstring getLastError() const = 0;

			/// <summary>
			/// Returns the <c>Layers</c> object that handles layers.
			/// </summary>
			virtual Interfaces::Layers *getLayers() const = 0;

			/// <summary>
			/// Returns the <c>View</c> object that handles the map view.
			/// </summary>
			virtual Interfaces::View *getView() const = 0;

			/// <summary>
			/// Returns the <c>Menus</c> object that manages the menus.
			/// </summary>
			virtual Interfaces::Menus *getMenus() const = 0;

			/// <summary>
			/// Returns the <c>Plugins</c> object that manages plugins.
			/// </summary>
			virtual Interfaces::Plugins *getPlugins() const = 0;

			/// <summary>
			/// Returns the <c>PreviewMap</c> object that manages the preview map.
			/// </summary>
			virtual Interfaces::PreviewMap *getPreviewMap() const = 0;

			/// <summary>
			/// Returns the <c>LegendPanel</c> object that manages the legend panel.
			/// </summary>
			virtual Interfaces::LegendPanel *getLegendPanel() const = 0;

			/// <summary>
			/// Returns the <c>StausBar</c> object that manages the status bar.
			/// </summary>
			virtual Interfaces::StatusBar *getStatusBar() const = 0;

			/// <summary>
			/// Returns the <c>Toolbar</c> object that manages toolbars.
			/// </summary>
			virtual Interfaces::Toolbar *getToolbar() const = 0;

			/// <summary>
			/// Provides access to report generation methods and properties.
			/// </summary>
			virtual Interfaces::Reports *getReports() const = 0;

			/// <summary>
			/// Provides control over project and configuration files.
			/// </summary>
			virtual Interfaces::Project *getProject() const = 0;

			/// <summary>
			/// Provides control over application-level settings like the app name.
			/// </summary>
			virtual Interfaces::AppInfo *getApplicationInfo() const = 0;

			/// <summary>
			/// Displays the MapWindow error dialog.
			/// </summary>
			/// <param name="ex"></param>
			virtual void ShowErrorDialog(std::runtime_error ex) = 0;

			/// <summary>
			/// Displays the MapWindow error dialog, sending to a specific address.
			/// </summary>
			/// <param name="ex"></param>
			/// <param name="SendEmailTo"></param>
			virtual void ShowErrorDialog(std::runtime_error ex, const std::wstring &SendEmailTo) = 0;

			/// <summary>
			/// Sets the dialog title to be displayed after the "AppInfo" name for the main window.
			/// Overrides the default "project name" title.
			/// </summary>
			virtual void SetCustomWindowTitle(const std::wstring &NewTitleText) = 0;

			/// <summary>
			/// Returns dialog title for the main window to the default "project name" title.
			/// </summary>
			virtual void ClearCustomWindowTitle() = 0;

			/// <summary>
			/// Specify whether the full project path should be specified rather than just filename, in title bar for main window.
			/// </summary>
			virtual void setDisplayFullProjectPath(bool value) = 0;

			/// <summary>
			///  Prompt the user to select a projection, and return the PROJ4 representation of this
			///  projection. Specify the dialog caption and an optional default projection ("" for none).
			/// </summary>
			/// <param name="DialogCaption">The text to be displayed on the dialog, e.g. "Please select a projection."</param>
			/// <param name="DefaultProjection">The PROJ4 projection string of the projection to default to, "" for none.</param>
			/// <returns></returns>
			virtual std::wstring GetProjectionFromUser(const std::wstring &DialogCaption, const std::wstring &DefaultProjection) = 0;

			/// <summary>
			/// Provides access to the user panel in the lower right of the MapWindow form.
			/// </summary>
			virtual Interfaces::UIPanel *getUIPanel() const = 0;

			/// <summary>
			/// User-interactive functions. Used to prompt users to enter things, or otherwise prompt users.
			/// </summary>
			virtual Interfaces::UserInteraction *getUserInteraction() const = 0;

			/// <summary>
			/// Returns the underlying MapWinGIS activex control for advanced operations.
			/// </summary>
			virtual std::any getGetOCX() const = 0;

			virtual void RefreshDynamicVisibility() = 0;

			/// <summary>
			/// Returns reference to Gis toolbox
			/// </summary>
			virtual IGisToolBox *getGisToolbox() const = 0;

			/// <summary>
			/// Gets projection database
			/// </summary>
			virtual IProjectionDatabase *getProjectionDatabase() const = 0;

			/// <summary>
			/// Event raised when state of custom object associated with layer is read from project
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event CustomObjectLoadedDelegate CustomObjectLoaded;

			/// <summary>
			/// Event raised when selection for a shapefile layer was changed
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event LayerSelectionChangedDelegate LayerSelectionChanged;

			/// <summary>
			/// Raised when the loading of the project is finished by MapWindow
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event ProjectLoadedDelegate ProjectLoaded;
		};

		/// <summary>
		/// Delegate for CustomObjectLoaded event
		/// </summary>
		/// <param name="tool">The key of custom object</param>
		/// <param name="handled">The serialized string to restore the custom object from</param>
		using CustomObjectLoadedDelegate = std::function<void (int layerHandle, const std::wstring &key, const std::wstring &state, bool &handled)>;

		/// <summary>
		/// Delegate for LayerSelectionChanged event
		/// </summary>
		using LayerSelectionChangedDelegate = std::function<void (int layerHandle, bool &handled)>;

		/// <summary>
		/// Delegate for project loaded event
		/// </summary>
		/// <param name="projectName">The name of the project loaded</param>
		/// <param name="errors">Are there errors during loading</param>
		using ProjectLoadedDelegate = std::function<void (const std::wstring &projectName, bool errors)>;

		/// <summary>
		/// User-interactive functions. Used to prompt users to enter things, or otherwise prompt users.
		/// </summary>
//C# TO C++ CONVERTER NOTE: The following .NET attribute has no direct equivalent in native C++:
//ORIGINAL LINE: [System.Runtime.InteropServices.Guid("c28ee5b0-70e8-11db-9fe1-0800200c9a66")] public interface UserInteraction
		class UserInteraction
		{
			/// <summary>
			///  Prompt the user to select a projection, and return the PROJ4 representation of this
			///  projection. Specify the dialog caption and an optional default projection ("" for none).
			/// </summary>
			/// <param name="DialogCaption">The text to be displayed on the dialog, e.g. "Please select a projection."</param>
			/// <param name="DefaultProjection">The PROJ4 projection string of the projection to default to, "" for none.</param>
			/// <returns></returns>
		public:
			virtual std::wstring GetProjectionFromUser(const std::wstring &DialogCaption, const std::wstring &DefaultProjection) = 0;

			/// <summary>
			///  Retrieve a color ramp, defined by a start and end color, from the user.
			/// </summary>
			/// <param name="suggestedStart">The start color to initialize the dialog with.</param>
			/// <param name="suggestedEnd">The end color to initialize the dialog with.</param>
			/// <param name="selectedEnd">The end color that the user selected.</param>
			/// <param name="selectedStart">The start color that the user selected.</param>
			/// <returns></returns>
			virtual bool GetColorRamp(System::Drawing::Color suggestedStart, System::Drawing::Color suggestedEnd, System::Drawing::Color &selectedStart, System::Drawing::Color &selectedEnd) = 0;
		};

		/// <summary>
		/// The <c>Reports</c> contains tools that are useful when generating a report from the data in the MapWindow.
		/// </summary>
		class Reports
		{
			/// <summary>
			/// Returns an image of a north arrow.
			/// </summary>
		public:
			virtual System::Drawing::Image *GetNorthArrow() = 0;

			/// <summary>
			/// Returns a <c>MapWinGIS.Image</c> of the view at the specified extents.
			/// </summary>
			/// <param name="BoundBox">The area that you wish to take the picture of.  Uses projected map units.</param>
			virtual MapWinGIS::Image *GetScreenPicture(MapWinGIS::Extents *BoundBox) = 0;

			/// <summary>
			/// Returns a highquality picture of the legend except that only one layer is considered.
			/// </summary>
			/// <param name="LayerHandle">Handle of the layer to take a snapshot of.</param>
			/// <param name="Width">Maximum width of the image.  The height of the image depends on the coloring scheme of the layer.</param>
			/// <param name="Columns">The number of columns to generate</param>
			/// <param name="FontFamily">Font family</param>
			/// <param name="MinFontSize">Minimum font size</param>
			/// <param name="MaxFontSize">Maximum Font size</param>
			/// <param name="UnderlineLayerTitles"></param>
			/// <param name="BoldLayerTitles"></param>
			/// <returns></returns>
			virtual System::Drawing::Image *GetLegendSnapshotHQ(int LayerHandle, int Width, int Columns, const std::wstring &FontFamily, int MinFontSize, int MaxFontSize, bool UnderlineLayerTitles, bool BoldLayerTitles) = 0;

			/// <summary>
			/// Returns a highquality picture of the legend for a specific layer and one of its color breaks
			/// </summary>
			/// <param name="LayerHandle">Handle of the layer to take a snapshot of.</param>
			/// <param name="Category">The color break to use</param>
			/// <param name="Width">Width in pixels of the box to create</param>
			/// <param name="Height">Height in pixels of the box to create</param>
			/// <returns></returns>
			virtual System::Drawing::Image *GetLegendSnapshotBreakHQ(int LayerHandle, int Category, int Width, int Height) = 0;

			/// <summary>
			/// Returns an image of the legend.
			/// </summary>
			/// <param name="VisibleLayersOnly">Specifies that only the visible layers are part of the snapshot.</param>
			/// <param name="imgWidth">Maximum width of the image.  The height of the image depends on the number of layers loaded.</param>
			virtual System::Drawing::Image *GetLegendSnapshot(bool VisibleLayersOnly, int imgWidth) = 0;

			/// <summary>
			/// Similar to <c>GetLegendSnapshot</c> except that only one layer is considered.
			/// </summary>
			/// <param name="LayerHandle">Handle of the layer to take a snapshot of.</param>
			/// <param name="imgWidth">Maximum width of the image.  The height of the image depends on the coloring scheme of the layer.</param>
			virtual System::Drawing::Image *GetLegendLayerSnapshot(int LayerHandle, int imgWidth) = 0;

			/// <summary>
			/// Returns an image that represents an accurate scale bar.
			/// </summary>
			/// <param name="MapUnits">You must specify what the map units are.</param>
			/// <param name="ScalebarUnits">The unit of measurement to display on the scale bar.  This function can convert the map units to any other unit.</param>
			/// <param name="MaxWidth">Maximum width of the scale bar image.</param>
			virtual System::Drawing::Image *GetScaleBar(UnitOfMeasure MapUnits, UnitOfMeasure ScalebarUnits, int MaxWidth) = 0;

			/// <summary>
			/// Returns an image that represents an accurate scale bar.
			/// </summary>
			/// <param name="MapUnits">You must specify what the map units are.</param>
			/// <param name="ScalebarUnits">The unit of measurement to display on the scale bar.  This function can convert the map units to any other unit.</param>
			/// <param name="MaxWidth">Maximum width of the scale bar image.</param>
			virtual System::Drawing::Image *GetScaleBar(const std::wstring &MapUnits, const std::wstring &ScalebarUnits, int MaxWidth) = 0;
		};

		/// <summary>
		/// Allows a plug-in to utilize the panel underneath the main map pane.
		/// </summary>
		class UIPanel
		{
			/// <summary>
			/// Returns a System.Windows.Forms.Panel that can be used to add dockable content to MapWindow.
			/// </summary>
		public:
			virtual System::Windows::Forms::Panel *CreatePanel(const std::wstring &Caption, MapWindowDockStyle DockStyle) = 0;

			/// <summary>
			/// Returns a System.Windows.Forms.Panel that can be used to add dockable content to MapWindow.
			/// </summary>
			virtual System::Windows::Forms::Panel *CreatePanel(const std::wstring &Caption, System::Windows::Forms::DockStyle DockStyle) = 0;

			/// <summary>
			/// Deletes the specified panel.
			/// </summary>
			virtual void DeletePanel(const std::wstring &Caption) = 0;

			/// <summary>
			/// Hides or shows a panel without necessarily deleting it.
			/// </summary>
			virtual void SetPanelVisible(const std::wstring &Caption, bool Visible) = 0;

			/// <summary>
			/// Adds a function (OnCloseFunction) which
			/// is called when the panel specified by Caption is closed.
			/// </summary>
			virtual void AddOnCloseHandler(const std::wstring &Caption, OnPanelClose OnCloseFunction) = 0;
		};

//	#region GisToolbox

		/// <summary>
		/// Delegate for ToolSelected and ToolClicked events
		/// </summary>
		/// <param name="tool">Reference to the selected tool</param>
		/// <param name="handled">Notifies the caller that the event was handled</param>
		using ToolSelectedDelegate = std::function<void (IGisTool *tool, bool &handled)>;

		/// <summary>
		/// Delegate for GroupSelected event
		/// </summary>
		/// <param name="tool">Reference to the selected group</param>
		/// <param name="handled">Notifies the caller that the event was handled</param>
		using GroupSelectedDelegate = std::function<void (IGisToolboxGroup *group, bool &handled)>;

		/// <summary>
		/// Holds information about tol from geoprocessing toolbox
		/// </summary>
		class IGisTool
		{
			/// <summary>
			/// The name of the tool
			/// </summary>
		public:
			virtual std::wstring getName() const = 0;
			virtual void setName(const std::wstring &value) = 0;

			/// <summary>
			/// Description of the tool
			/// </summary>
			virtual std::wstring getDescription() const = 0;
			virtual void setDescription(const std::wstring &value) = 0;

			/// <summary>
			/// A key of the tool
			/// </summary>
			virtual std::wstring getKey() const = 0;
			virtual void setKey(const std::wstring &value) = 0;

			/// <summary>
			/// A property to store additional data associated with tool
			/// </summary>
			virtual std::any getTag() const = 0;
			virtual void setTag(const std::any &value) = 0;
		};

		/// <summary>
		/// Holds information about tool from geoprocessing toolbox. Must be created with GisToolbox.CreateGroup.
		/// </summary>
		class IGisToolboxGroup
		{
			/// <summary>
			/// The name of the tool
			/// </summary>
		public:
			virtual std::wstring getName() const = 0;
			virtual void setName(const std::wstring &value) = 0;

			/// <summary>
			/// Description of the tool
			/// </summary>
			virtual std::wstring getDescription() const = 0;
			virtual void setDescription(const std::wstring &value) = 0;

			/// <summary>
			/// A property to store additional data associated with tool
			/// </summary>
			virtual std::any getTag() const = 0;
			virtual void setTag(const std::any &value) = 0;

			/// <summary>
			/// List of tools inside the groups
			/// </summary>
			virtual IGisTools *getTools() const = 0;

			/// <summary>
			/// List of sub groups inside the group
			/// </summary>
			virtual IGisToolboxGroups *getSubGroups() const = 0;

			/// <summary>
			/// Gets or sets the expanded state of the group
			/// </summary>
			virtual bool getExpanded() const = 0;
			virtual void setExpanded(bool value) = 0;
		};

		/// <summary>
		/// Methods and properties provided by MapWindow GIS toolbox
		/// </summary>
		class IGisToolBox
		{
			/// <summary>
			/// List of groups provided by toolbox
			/// </summary>
		public:
			virtual IGisToolboxGroups *getGroups() const = 0;

			/// <summary>
			/// Provides access to all tools as common list
			/// </summary>
			virtual std::vector<IGisTool*> getTools() const = 0;

			/// <summary>
			/// Creates a new instance of GisTool class
			/// </summary>
			virtual IGisTool *CreateTool(const std::wstring &name, const std::wstring &key) = 0;

			/// <summary>
			/// Creates a new instance of GisToolboxGroup class
			/// </summary>
			virtual IGisToolboxGroup *CreateGroup(const std::wstring &name, const std::wstring &key) = 0;

			/// <summary>
			/// Should be fired when a tool is selected
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event ToolSelectedDelegate ToolSelected;

			/// <summary>
			/// Should be fired when user wants to execute the tool
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event ToolSelectedDelegate ToolClicked;

			/// <summary>
			/// Should be fired when a group is selected
			/// </summary>
//C# TO C++ CONVERTER TODO TASK: This event cannot be converted to C++:
//			event GroupSelectedDelegate GroupSelected;

			/// <summary>
			/// Expands all the groups up to the target level
			/// </summary>
			virtual void ExpandGroups(int level) = 0;
		};

		/// <summary>
		/// A wrapper for the list of groups
		/// </summary>
		class IGisToolboxGroups : public ICollection<IGisToolboxGroup*>
		{
			// no members
		};

		/// <summary>
		/// A wrapper for the list of tools
		/// </summary>
		class IGisTools : public ICollection<IGisTool*>
		{
			// no members
		};

		/// <summary>
		/// An interface to provide access for projection database class
		/// </summary>
		class IProjectionDatabase
		{
			// no members, is needed to pass reference only
		};
//	#endregion

	}
}
