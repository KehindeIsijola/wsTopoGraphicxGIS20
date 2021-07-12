#pragma once

#include "../VerticalScrollControl.h"
#include "../CategoryControls/TextFont.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Drawing.PredefinedSymbols.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Components.PredefinedSymbolControl version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Drawing.PredefinedSymbols.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/15/2009 9:56:44 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Drawing;
using namespace System::ComponentModel;
using namespace System::Windows::Forms::Design;


namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// This control shows a list of predefined symbols with their names and preview.
		/// </summary>
		[DefaultEvent("SymbolSelected")]
		public ref class PredefinedLineSymbolControl : VerticalScrollControl
		{
			#pragma region Public Events

			/// <summary>
			/// Occurs when a symbol is selected
			/// </summary>
		public:
			event EventHandler ^SymbolSelected;

			#pragma endregion

			#pragma region Private Variables

		private:
			Size ^_cellSize;
			int _cellMargin = 0;
			bool _isSelected = false;
			int _numColumns = 0;
			bool _dynamicColumns = false;
			Color ^_selectionBackColor;
			Color ^_selectionForeColor;
			Font ^_textFont;
			initonly IWindowsFormsEditorService ^_editorService;
			List<CustomLineSymbolizer^> ^_symbolizerList;
			initonly CustomLineSymbolProvider ^_provider;
			String ^_defaultCategoryFilter = "All";
			int _selectedIndex = -1;
			String ^_mapCategory;
			bool _showSymbolNames = true;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the predefined symbol control.
			/// </summary>
		public:
			PredefinedLineSymbolControl();

			/// <summary>
			/// Creates a new instance of the predefined symbol control that uses the specific symbol provider
			/// </summary>
			/// <param name="prov">The provider class that is used to retrieve the predefined custom symbols from
			/// the XML file or another data source</param>
			PredefinedLineSymbolControl(CustomLineSymbolProvider ^prov);

			/// <summary>
			/// Creates a new instance of a Predefined symbol control designed to display a list of specific symbolizer
			/// </summary>
			/// <param name="editorService"></param>
			/// <param name="symbols"></param>
			PredefinedLineSymbolControl(IWindowsFormsEditorService ^editorService, List<CustomLineSymbolizer^> ^symbols);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Adds a new symbolizer to the control. The added symbolizer will be selected
			/// by default
			/// </summary>
			/// <param name="newSymbolizer">The added custom symbolizer</param>
		public:
			void AddSymbolizer(CustomLineSymbolizer ^newSymbolizer);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the cell size in pixels.
			/// </summary>
			property Size ^CellSize
			{
				Size ^get();
				void set(Size ^value);
			}

			/// <summary>
			/// Gets or sets the margin of each symbolizer preview cell in pixels
			/// </summary>
			property int CellMargin
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Overrides underlying behavior to hide it in the properties list for this control from serialization
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Rectangle ^DocumentRectangle
			{
				virtual Rectangle ^get() override;
				virtual void set(Rectangle ^value) override;
			}

			/// <summary>
			/// Gets the list of custom symbolizers displayed in this control
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<CustomLineSymbolizer^> ^SymbolizerList
			{
				List<CustomLineSymbolizer^> ^get();
				void set(List<CustomLineSymbolizer^> ^value);
			}

			/// <summary>
			/// When the 'Category Filter' is set to this value then
			/// all available custom symbols are displayed
			/// </summary>
			property String ^DefaultCategoryFilter
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Indicates whether the custom symbolizer names should be shown
			/// </summary>
			property bool ShowSymbolNames
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the font to use for the text that describes the predifined symbol control
			/// </summary>
			property Font ^TextFont
			{
				Font ^get();
				void set(Font ^value);
			}

			/// <summary>
			/// Gets or sets a boolean that, if true, indicates that this form should restructure the columns
			/// as it is resized so that all the columns are visible.
			/// </summary>
			property bool DynamicColumns
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets whether or not a feature symbolizer is selected
			/// </summary>
			property bool IsSelected
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the index of the selected symbolizer item
			/// </summary>
			property int SelectedIndex
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the number of columns
			/// </summary>
			property int NumColumns
			{
				int get();
			}

			/// <summary>
			/// Gets the number of rows, which is controlled by having to show 256 cells
			/// in the given number of columns.
			/// </summary>
			property int NumRows
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the background color for the selection
			/// </summary>
			property Color ^SelectionBackColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// The Font Color for the selection
			/// </summary>
			property Color ^SelectionForeColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the selected symbolizer
			/// </summary>
			[DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property CustomLineSymbolizer ^SelectedSymbolizer
			{
				CustomLineSymbolizer ^get();
			}

			/// <summary>
			/// The category of symbol displayed in the control
			/// </summary>
			property String ^CategoryFilter
			{
				String ^get();
				void set(String ^value);
			}

			#pragma endregion

			#pragma region Public Methods

			/// <summary>
			/// Checks if the control contains the specified symbolizer
			/// </summary>
			/// <param name="symbolizer">the line symbolizer to be checked</param>
			/// <returns>true if found, false otherwise</returns>
			bool ContainsSymbolizer(ILineSymbolizer ^symbolizer);

			/// <summary>
			/// Saves the list of symbolizers to a file using serialization
			/// (not yet implemented)
			/// </summary>
			/// <param name="fileName"></param>
			void Save(String ^fileName);

			/// <summary>
			/// Loads the list of symbolizers from the serialized file
			/// (not yet implemented)
			/// </summary>
			/// <param name="fileName">The file name from which to load</param>
			void Load(String ^fileName);

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Handles the situation where a mouse up should show a magnified version of the character.
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseUp(System::Windows::Forms::MouseEventArgs ^e) override;

			/// <summary>
			/// Fires the SymbolSelected event args, and closes a drop down editor if it exists.
			/// </summary>
			virtual void OnSymbolSelected();

			/// <summary>
			/// Takes place when the control is initialized or invalidated
			/// </summary>
			/// <param name="e"></param>
			virtual void OnInitialize(System::Windows::Forms::PaintEventArgs ^e) override;

			/// <summary>
			/// Occurs whenever this control is resized, and forces invalidation of the entire control because
			/// we are completely changing how the paging works.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnResize(EventArgs ^e) override;

			#pragma endregion

			#pragma region Private Methods

			//gets the maximum available number of columns based on cell margin and width
		private:
			int GetMaxNumColumns();

			/// <summary>
			/// Draws a symbolizer inside the specified rectangle including margins
			/// </summary>
			/// <param name="g">The graphics device to draw to</param>
			/// <param name="rect">The System.Drawing.Rectangle describing where to draw</param>
			/// <param name="sym">The IFeatureSymbolizer to draw</param>
			void DrawSymbolizer(Graphics ^g, Rectangle ^rect, ICustomSymbolizer ^sym);

			int GetStringHeight(Graphics ^g, String ^str);

			Rectangle ^GetSelectedRectangle();


			#pragma endregion
		};

	}
}
