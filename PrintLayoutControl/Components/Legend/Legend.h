#pragma once

#include "../ScrollingControl.h"
#include "ILegend.h"
#include "C:/TopoGraphicxGIS20/Forms/TabColorDialog.h"
#include "/TopoGraphicxGIS20/Drawing/Rasters/IColorCategory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ItemMouseEventArgs; } }
namespace TopoGraphicxGIS { namespace Components { ref class LegendBox; } }
namespace TopoGraphicxGIS { namespace Components { ref class DrawLegendItemArgs; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 12/2/2008 9:26:55 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Forms;
//using namespace System::Linq;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// Legend
		/// </summary>
		[ToolboxItem(true)]
		public ref class Legend : ScrollingControl, ILegend
		{
			#pragma region Event

			/// <summary>
			/// Occurs when a mousedown is initiated within an existing legend item
			/// </summary>
		public:
			event EventHandler<ItemMouseEventArgs^> ^ItemMouseDown;

			/// <summary>
			/// Occurs when a mouse down is initiated within an expand box.
			/// </summary>
			event EventHandler<ItemMouseEventArgs^> ^ExpandBoxMouseDown;

			/// <summary>
			/// Occurs when a mouse up is initiated within a checkbox.
			/// </summary>
			event EventHandler<ItemMouseEventArgs^> ^CheckBoxMouseUp;


			/// <summary>
			/// Occurs when a mouse up occurs insize of a specific item.
			/// </summary>
			event EventHandler<ItemMouseEventArgs^> ^ItemMouseUp;

			/// <summary>
			/// Occurs when the mouse is moving over an item.
			/// </summary>
			event EventHandler<ItemMouseEventArgs^> ^ItemMouseMove;

			/// <summary>
			/// Occurs when the layer 
			/// </summary>
			virtual event EventHandler ^OrderChanged;


			#pragma endregion

			#pragma region Private Variables

		private:
			List<ILegendItem^> ^_rootNodes;
			int _indentation = 0;
			initonly Icon ^_icoChecked;
			initonly Icon ^_icoUnchecked;
			List<LegendBox^> ^_legendBoxes; // for hit-testing
			initonly System::Windows::Forms::ContextMenu ^_contextMenu;
			Color ^_selectionFontColor;
			Color ^_selectionHighlight;
			initonly List<LegendBox^> ^_selection;
			Pen ^_highlightBorderPen;
			Brush ^_selectionFontBrush;
			initonly TextBox ^_editBox;
			LegendBox ^_previousMouseDown;
			bool _wasDoubleClick = false;
			bool _ignoreHide = false;
			bool _isDragging = false;
			LegendBox ^_dragItem;
			LegendBox ^_dragTarget;
			Rectangle ^_previousLine;
			TabColorDialog ^_tabColorDialog;
			IColorCategory ^_editCategory;
			IProgressHandler ^_progressHandler;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of Legend
			/// </summary>
		public:
			Legend();

		private:
			void _tabColorDialog_ChangesApplied(Object ^sender, EventArgs ^e);

			void _editBox_LostFocus(Object ^sender, EventArgs ^e);

			void HideEditBox();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Un-selectes any selected items in the legend
			/// </summary>
		public:
			void ClearSelection();

			/// <summary>
			/// Adds a map frame as a root node, and links an event handler to update
			/// when the mapframe triggers an ItemChanged event.
			/// </summary>
			/// <param name="mapFrame"></param>
			virtual void AddMapFrame(IFrame ^mapFrame) sealed;

			/// <summary>
			/// Occurs when linking the map frame
			/// </summary>
			/// <param name="mapFrame"></param>
		protected:
			virtual void OnIncludeMapFrame(IFrame ^mapFrame);

			/// <summary>
			/// Occurs when we need to no longer listen to the map frame events
			/// </summary>
			/// <param name="mapFrame"></param>
			virtual void OnExcludeMapFrame(IFrame ^mapFrame);


			/// <summary>
			/// Removes the specified map frame if it is a root node.
			/// </summary>
			/// <param name="mapFrame"></param>
			/// <param name="preventRefresh">Boolean, if true, removing the map frame will not automatically force a refresh of the legend.</param>
		public:
			virtual void RemoveMapFrame(IFrame ^mapFrame, bool preventRefresh) sealed;

		private:
			void Layers_LayerSelected(Object ^sender, LayerEventArgs ^e);

			/// <summary>
			/// Given the current list of Maps or 3DMaps, it
			/// rebuilds the treeview nodes
			/// </summary>
		public:
			virtual void RefreshNodes() sealed;

			// a good selectionHighlight color: 215, 238, 252
		private:
			Brush ^HighlightBrush(Rectangle ^box);




			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the list of map frames being displayed by this legend.
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<ILegendItem^> ^RootNodes
			{
				virtual List<ILegendItem^> ^get() sealed;
				virtual void set(List<ILegendItem^> ^value) sealed;
			}

			/// <summary>
			/// Gets or sets an integer representing how far child nodes are indented when compared to the parent nodes.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the indentation in pixels between a parent item and its children.")]
			property int Indentation
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// This calculates a height for each item based on the height of the font.
			/// </summary>
			[Category("Appearance"), Description("Gets the height (which depends on the font) for each item.")]
			property int ItemHeight
			{
				int get();
			}

			/// <summary>
			/// Gets or sets the selection font color
			/// </summary>
			[Category("Appearance"), Description("Specifies the color of the font in selected legend items.")]
			property Color ^SelectionFontColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Specifies the principal color that a selected text box is highlighted with.
			/// </summary>
			[Category("Appearance"), Description("Specifies the color that a selected text box is highlighted with.")]
			property Color ^SelectionHighlight
			{
				Color ^get();
				void set(Color ^value);
			}

			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnMouseDoubleClick(MouseEventArgs ^e) override;




			/// <summary>
			/// Extends initialize to draw "non-selected" elements.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnInitialize(PaintEventArgs ^e) override;

			/// <summary>
			/// Overrides the drawing method to account for drawing lines
			/// when an item is being dragged to a new position.
			/// </summary>
			/// <param name="e">A PaintEventArgs</param>
			virtual void OnDraw(PaintEventArgs ^e) override;


			/// <summary>
			/// Gets or sets the progress handler for any progress messages like re-drawing images for rasters
			/// </summary>
		public:
			[Category("Controls"), Description("Gets or sets the progress handler for any progress messages like re-drawing images for rasters")]
			property IProgressHandler ^ProgressHandler
			{
				IProgressHandler ^get();
				void set(IProgressHandler ^value);
			}


			/// <summary>
			/// 
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual PointF ^OnInitializeItem(DrawLegendItemArgs ^e);

			/// <summary>
			/// Also hides the edit box so that it doesn't seem displaced from the item
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			virtual void OnHorizontalScroll(Object ^sender, ScrollEventArgs ^e) override;

			/// <summary>
			/// Also hides the edit box so that it doesn't seme displaced from the item
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			virtual void OnVerticalScroll(Object ^sender, ScrollEventArgs ^e) override;

			/// <summary>
			/// Handles the case where the mouse down occurs.
			/// </summary>
			/// <param name="e">A MouseEventArgs</param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Checks the Mouse Up event to see if it occurs inside a legend item.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;




			/// <summary>
			/// Checks for checkbox changes and fires the ItemMouseUp event.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnItemMouseUp(ItemMouseEventArgs ^e);

			/// <summary>
			/// Performs the default handling for mouse movememnt, and decides
			/// whether or not to fire an ItemMouseMove event.
			/// </summary>
			/// <param name="e">A MouseEventArgs</param>
			virtual void OnMouseMove(MouseEventArgs ^e) override;


			/// <summary>
			/// The coordinates are in legend coordinates, but a LegendBox is provided to define the
			/// coordinates of the specified object.
			/// </summary>
			/// <param name="e">An ItemMouseEventArgs</param>
			virtual void OnItemMouseDown(ItemMouseEventArgs ^e);

			/// <summary>
			/// Fires the ItemMouseMove Event, which handles the mouse moving over one of the legend items.
			/// </summary>
			/// <param name="e">An ItemMouseEventArgs</param>
			virtual void OnItemMouseMove(ItemMouseEventArgs ^e);

			/// <summary>
			/// Fires the OrderChanged Event
			/// </summary>
			virtual void OnOrderChanged();

			#pragma endregion

			#pragma region Private Methods


		private:
			void DoItemMouseMove(ItemMouseEventArgs ^e);

			void DoItemMouseUp(ItemMouseEventArgs ^e);

			void DoItemMouseDown(ItemMouseEventArgs ^e);

			// Draw the symbol for a particualr item
			void DrawSymbol(Graphics ^g, PointF ^%topLeft, LegendBox ^itemBox);

			// Draw the plus or minus visible for controlling expansion
			void DrawPlusMinus(Graphics ^g, PointF ^%topLeft, LegendBox ^itemBox);

			// Draw the checkbox for an item
			void DrawCheckBoxes(Graphics ^g, PointF ^%topLeft, LegendBox ^itemBox);





			// Checks all the legend items and calculates a "page" large enough to contain everything currently visible.
			void SizePage();

			Size ^SizeItem(int offset, ILegendItem ^item, Graphics ^g);

			/// <summary>
			///  This isn't the best way to catch this.  only items in view should
			///  trigger a refresh.
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void mapFrame_ItemChanged(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Retrieves the bottom box in the legend
			/// </summary>
			property LegendBox ^BottomBox
			{
				LegendBox ^get();
			}


			// Given a legend item, it searches the list of LegendBoxes until it finds it.
			LegendBox ^BoxFromItem(ILegendItem ^item);

			/// <summary>
			/// Sorts out what the parent item is and removes this legend item from that parents collection.
			/// </summary>
			/// <param name="item"></param>
			/// <param name="parent"></param>
			void RemoveItem(ILegendItem ^item, ILegendItem ^parent);




			#pragma endregion

		};
	}
}
