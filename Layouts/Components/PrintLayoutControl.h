#pragma once
#include "/TopoGraphicxGIS20/stdafx.h"
#include "/TopoGraphicxGIS20/MessageStrings.h"
#include "../LayoutEnums.h"
#include "LayoutMenuStrip.h"
#include "LayoutPropertyGrid.h"
#include "LayoutZoomToolStrip.h"
#include "LayoutListBox.h"
#include "LayoutDocToolStrip.h"
#include "LayoutInsertToolStrip.h"
#include "LayoutMapToolStrip.h"
#include "LayoutMenuStrip.h"
#include "LayoutDocToolStrip.h"
#include "../Elements/LayoutBitmap.h"
#include "../Elements/LayoutNorthArrow.h"
#include "../Elements/LayoutRectangle.h"
#include "../Elements/LayoutText.h"
#include "../Elements/LayoutLegend.h"
#include "../Elements/LayoutScaleBar.h"
#include "../Elements/LayoutElement.h"
#include "../Elements/LayoutMap.h"
#include "/TopoGraphicxGIS20/Forms/PageSetupForm.h"
#include "/TopoGraphicxGIS20/Map/Components/Map.h"
#include "/TopoGraphicxGIS20/MessageStrings.h"

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Layout
// Description:  The TopoGraphicxGIS LayoutControl used to setup printing layouts
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll Version 6.0
//
// The Initial Developer of this Original Code is Brian Marchionni. Created in Jul, 2009.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Drawing::Drawing2D;
using namespace System::Drawing::Printing;
using namespace System::Windows::Forms;
using namespace System::Diagnostics;
using namespace System::Xml;
using namespace TopoGraphicxGIS::Layout::Elements;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS;
using namespace MapWinGIS;


namespace TopoGraphicxGIS {
	
	namespace CDMapper
	{
	public ref class MapWrapper 
	{
	public:
		// contruvtor
		MapWrapper();
		// Wrapper Methods
		LPDISPATCH GetExtents();
	public:
		CDMap *WrappedMap;
	};

	}

	namespace Layout
	{
	/// <summary>
	/// Summary for LayoutControl
	/// </summary>
	public ref class LayoutControl : public System::Windows::Forms::UserControl
	{
#pragma region Contructors
	public:
		LayoutControl();
		
	protected:
		/// <summary>
		/// Clean up any resources being used.
		/// </summary>
		~LayoutControl();
#pragma endregion
#pragma region ---------------- Class Variables

			 //Document Variables
	private:
		String ^ _filename;

		//Variables used to setup the print area and quality
		SmoothingMode _drawingQuality;
		bool _showMargin = false;

		//Variables used for drawing
		PointF ^_paperLocation; //The location of the paper within the screen coordinants
		float _zoom = 0; //The zoom of the paper

						 //Variables used for selection and addition
		RectangleF ^_mouseBox;

		//Variables used for resize selection
		Edge _resizeSelectedEdge = safe_cast<Edge>(0);
		Bitmap ^_resizeTempBitmap;

		//Tracks mouse movement
		PointF ^_mouseStartPoint;
		PointF ^_lastMousePoint;
		MouseMode _mouseMode = safe_cast<MouseMode>(0);
		bool _suppressLEinvalidate = false;


		//The list of all the layout elements currently loaded (Item 0 is drawn last)
		initonly List<LayoutElement^> ^_layoutElements = gcnew List<LayoutElement^>();
		initonly List<LayoutElement^> ^_selectedLayoutElements = gcnew List<LayoutElement^>();
		LayoutElement ^_elementToAddWithMouse;

		//Controls associated with this
		TopoGraphicxGIS::Layout::LayoutMenuStrip ^_layoutMenuStrip;
		LayoutPropertyGrid ^_layoutPropertyGrip;
		TopoGraphicxGIS::Layout::LayoutZoomToolStrip ^_layoutZoomToolStrip;
		TopoGraphicxGIS::Layout::LayoutListBox ^_layoutListBox;
		TopoGraphicxGIS::Layout::LayoutDocToolStrip ^_layoutDocToolStrip;
		TopoGraphicxGIS::Layout::LayoutInsertToolStrip ^_layoutInsertToolStrip;
		TopoGraphicxGIS::Layout::LayoutMapToolStrip ^_layoutMapToolStrip;
		System::Windows::Forms::ContextMenu ^_contextMenuRight;
		//Map
		TopoGraphicxGIS::Map::MapControl ^_mapControl;

		//Printer Variables
		PrinterSettings ^_printerSettings;

		/// <summary>
		/// This fires after a element if added or removed
		/// </summary>
	public:
		event EventHandler ^ElementsChanged;

		/// <summary>
		/// This fires after the selection has changed
		/// </summary>
		event EventHandler ^SelectionChanged;

		/// <summary>
		/// Thie fires when the zoom of the layout changes
		/// </summary>
		event EventHandler ^ZoomChanged;

		/// <summary>
		/// This fires when the projects file name is changed
		/// </summary>
		event EventHandler ^FilenameChanged;

#pragma endregion

#pragma region System Variables
		//Variables used for the scroll bar
		HScrollBar ^_hScrollBar;
		VScrollBar ^_vScrollBar;
		Panel ^_hScrollBarPanel;
		System::Windows::Forms::ContextMenu ^_contextMenuRight;
		//Right click context menu variables;
		MenuItem ^_cMnuMoveUp;
		MenuItem ^_cMnuMoveDown;
		MenuItem ^_menuItem2;
		MenuItem ^_cMnuSelAli;
		MenuItem ^_cMnuMarAli;
		MenuItem ^_menuItem4;
		MenuItem ^_cMnuDelete;
		MenuItem ^_cMnuSelLeft;
		MenuItem ^_cMnuSelRight;
		MenuItem ^_cMnuSelTop;
		MenuItem ^_cMnuSelBottom;
		MenuItem ^_cMnuSelHor;
		MenuItem ^_cMnuSelVert;
		MenuItem ^_cMnuMargLeft;
		MenuItem ^_cMnuMargRight;
		MenuItem ^_cMnuMargTop;
		MenuItem ^_cMnuMargBottom;
		MenuItem ^_cMnuMargHor;
		MenuItem ^_cMnuMargVert;
		MenuItem ^_menuItem19;
		MenuItem ^_cMnuSelFit;
		MenuItem ^_cMnuMarFit;
		MenuItem ^_cMnuSelWidth;
		MenuItem ^_cMnuSelHeight;
		MenuItem ^_cMnuMargWidth;
		MenuItem ^_cMnuMargHeight;
	protected:
	private: System::ComponentModel::Container^  components;
#pragma endregion


#pragma region ---------------- Internal Properties

		/// <summary>
		/// Gets the list of layoutElements currently selected in the project
		/// </summary>
		internal:
			property List<LayoutElement^> ^SelectedLayoutElements
			{
				List<LayoutElement^> ^get();
			}

#pragma endregion

#pragma region ---------------- Public Properties

			/// <summary>
			/// Gets the list of layoutElements currently loaded in the project
			/// </summary>
		public:
			property List<LayoutElement^> ^LayoutElements
			{
				List<LayoutElement^> ^get();
			}

			/// <summary>
			/// Gets or sets the filename of the current project
			/// </summary>
			property String ^Filename
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets  the printer settings for the layout
			/// </summary>
			[Browsable(false)]
			property PrinterSettings ^PrinterSettings
			{
				System::Drawing::Printing::PrinterSettings ^get();
				void set(System::Drawing::Printing::PrinterSettings ^value);
			}

			/// <summary>
			/// Gets or sets the layout menu strip to use
			/// </summary>
			property TopoGraphicxGIS::Layout::LayoutMenuStrip ^LayoutMenuStrip
			{
				TopoGraphicxGIS::Layout::LayoutMenuStrip ^get();
				void set(TopoGraphicxGIS::Layout::LayoutMenuStrip ^value);
			}

			/// <summary>
			/// Gets or sets the layoutproperty grip to use
			/// </summary>
			property LayoutPropertyGrid ^LayoutPropertyGrip
			{
				LayoutPropertyGrid ^get();
				void set(LayoutPropertyGrid ^value);
			}

			/// <summary>
			/// Gets or sets the Map control to use
			/// </summary>
			property CDMapper::MapWrapper ^MapControl
			{
				CDMapper::MapWrapper ^get();
				void set(CDMapper::MapWrapper ^value);
			}

			/// <summary>
			/// Gets or sets the layout tool strip to use
			/// </summary>
			property TopoGraphicxGIS::Layout::LayoutZoomToolStrip ^LayoutZoomToolStrip
			{
				TopoGraphicxGIS::Layout::LayoutZoomToolStrip ^get();
				void set(TopoGraphicxGIS::Layout::LayoutZoomToolStrip ^value);
			}

			/// <summary>
			/// Gets or sets the layout list box
			/// </summary>
			property TopoGraphicxGIS::Layout::LayoutListBox ^LayoutListBox
			{
				TopoGraphicxGIS::Layout::LayoutListBox ^get();
				void set(TopoGraphicxGIS::Layout::LayoutListBox ^value);
			}

			/// <summary>
			/// Gets or sets the LayoutDocToolStrip
			/// </summary>
			property TopoGraphicxGIS::Layout::LayoutDocToolStrip ^LayoutDocToolStrip
			{
				TopoGraphicxGIS::Layout::LayoutDocToolStrip ^get();
				void set(TopoGraphicxGIS::Layout::LayoutDocToolStrip ^value);
			}

			/// <summary>
			/// Gets or sets the LayoutInsertToolStrip
			/// </summary>
			property TopoGraphicxGIS::Layout::LayoutInsertToolStrip ^LayoutInsertToolStrip
			{
				TopoGraphicxGIS::Layout::LayoutInsertToolStrip ^get();
				void set(TopoGraphicxGIS::Layout::LayoutInsertToolStrip ^value);
			}

			/// <summary>
			/// Gets of sets the LayoutMapToolStrip
			/// </summary>
			property TopoGraphicxGIS::Layout::LayoutMapToolStrip ^LayoutMapToolStrip
			{
				TopoGraphicxGIS::Layout::LayoutMapToolStrip ^get();
				void set(TopoGraphicxGIS::Layout::LayoutMapToolStrip ^value);
			}

			/// <summary>
			/// Sets a boolean flag indicating if margins should be shown.
			/// </summary>
			property bool ShowMargin
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the zoom of the paper
			/// </summary>
			property float Zoom
			{
				float get();
				void set(float value);
			}

			/// <summary>
			/// Gets or sets the smoothing mode to use to draw the map
			/// </summary>
			property SmoothingMode DrawingQuality
			{
				SmoothingMode get();
				void set(SmoothingMode value);
			}

			/// <summary>
			/// Gets or sets the map pan mode
			/// </summary>\
						[Browsable(false)]
			property Boolean MapPanMode
			{
				Boolean get();
				void set(Boolean value);
			}

#pragma endregion

#pragma region ---------------- Private Properties

			/// <summary>
			/// Gets the width of the paper in 1/100 of an inch
			/// </summary>
		private:
			property int PaperWidth
			{
				int get();
			}
			/// <summary>
			/// Gets the heigh of the paper in 1/100 of an inch
			/// </summary>
			property int PaperHeight
			{
				int get();
			}

#pragma endregion

#pragma region ---------------- Internal Methods

			/// <summary>
			/// Removes the specified layoutElement from the layout
			/// </summary>
			/// <param name="le"></param>
		internal:
			void RemoveFromLayout(LayoutElement ^le);

			/// <summary>
			/// Clears the the layout of all layoutElements
			/// </summary>
			void ClearLayout();

			/// <summary>
			/// Adds the specified LayoutElement le to the selection
			/// </summary>
			void AddToSelection(LayoutElement ^le);

			/// <summary>
			/// Adds the specified LayoutElement le to the selection
			/// </summary>
			void AddToSelection(List<LayoutElement^> ^le);

			/// <summary>
			/// Removes the specified layoutElement from the selection
			/// </summary>
			void RemoveFromSelection(LayoutElement ^le);

			/// <summary>
			/// Clears the current selection
			/// </summary>
			void ClearSelection();

#pragma endregion


#pragma region ---------------- Private Methods

			/// <summary>
			/// Converts a point in screen coordinants to paper coordinants in 1/100 of an inch
			/// </summary>
			/// <returns></returns>
			private:
				PointF ^ ScreenToPaper(PointF ^screen);

				/// <summary>
				/// Converts a point in screen coordinants to paper coordinants in 1/100 of an inch
				/// </summary>
				/// <returns></returns>
				PointF ^ScreenToPaper(float screenX, float screenY);

				/// <summary>
				/// Converts a rectangle in screen coordinants to paper coordiants in 1/100 of an inch
				/// </summary>
				/// <returns></returns>
				RectangleF ^ScreenToPaper(RectangleF ^screen);

				/// <summary>
				/// Converts a rectangle in screen coordinants to paper coordiants in 1/100 of an inch
				/// </summary>
				/// <returns></returns>
				RectangleF ^ScreenToPaper(float screenX, float screenY, float screenW, float screenH);

				/// <summary>
				/// Converts between a point in paper coordinants in 1/100th of an inch to screen coordinants
				/// </summary>
				/// <returns></returns>
				PointF ^PaperToScreen(PointF ^paper);

				/// <summary>
				/// Converts between a point in paper coordinants in 1/100th of an inch to screen coordinants
				/// </summary>
				/// <returns></returns>
				PointF ^PaperToScreen(float paperX, float paperY);

				/// <summary>
				/// Converts between a rectangle in paper coordinants in 1/100th of an inch to screen coordinants
				/// </summary>
				/// <returns></returns>
				RectangleF ^PaperToScreen(RectangleF ^paper);

				/// <summary>
				/// Converts a rectangle in screen coordinants to paper coordiants in 1/100 of an inch
				/// </summary>
				/// <returns></returns>
				RectangleF ^PaperToScreen(float paperX, float paperY, float paperW, float paperH);

				/// <summary>
				/// Centers the layout on a given point
				/// </summary>
				/// <param name="centerPoint">A Point on the paper to center on</param>
				void CenterPaperOnPoint(PointF ^centerPoint);

				/// <summary>
				/// Updates the scroll bars so the look and act right
				/// </summary>
				void UpdateScrollBars();

				/// <summary>
				/// Calculates which edge of a rectangle the point intersects with, within a certain limit
				/// </summary>
				static Edge IntersectElementEdge(RectangleF ^screen, PointF ^pt, float limit);

#pragma endregion

#pragma region ---------------- Drawing code

				/// <summary>
				/// Drawing code
				/// </summary>
				/// <param name="e"></param>
		protected:
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary>
			/// Prevents flicker from any default on paint background operations
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaintBackground(PaintEventArgs ^e) override;

#pragma endregion

#pragma region ---------------- Event Handlers

			/// <summary>
			/// This gets fired when one of the layoutElements gets invalidated
			/// </summary>
		private:
			void LeInvalidated(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires whenever the LayoutControl is resized
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void LayoutControl_Resize(Object ^sender, EventArgs ^e);

			/// <summary>
			/// This fires when the vscrollbar is moved
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void vScrollBar_Scroll(Object ^sender, ScrollEventArgs ^e);

			/// <summary>
			/// This fires when the hscrollbar is moved
			/// </summary>
			/// <param name="sender"></param>
			/// <param name="e"></param>
			void hScrollBar_Scroll(Object ^sender, ScrollEventArgs ^e);

			//This does stuff when a key is pressed
			void LayoutControl_KeyUp(Object ^sender, KeyEventArgs ^e);

			void LayoutControl_MouseDown(Object ^sender, MouseEventArgs ^e);

			void LayoutControl_MouseUp(Object ^sender, MouseEventArgs ^e);

			void LayoutControl_MouseMove(Object ^sender, MouseEventArgs ^e);

#pragma endregion

#pragma region ---------------- Event Triggers

			/// <summary>
			/// Calls this to indicate the filename has been changed
			/// </summary>
			/// <param name="e"></param>
			void OnFilenameChanged(EventArgs ^e);

			/// <summary>
			/// Calls this to indicate the zoom has been changed
			/// </summary>
			/// <param name="e"></param>
			void OnZoomChanged(EventArgs ^e);

			/// <summary>
			/// Call this to indicate the selection has changed
			/// </summary>
			/// <param name="e"></param>
			void OnSelectionChanged(EventArgs ^e);

			/// <summary>
			/// Call this to indicate elements were added or removed
			/// </summary>
			/// <param name="e"></param>
			void OnElementsChanged(EventArgs ^e);

#pragma endregion

#pragma region ---------------- Context Menu

			void cMnuMoveUp_Click(Object ^sender, EventArgs ^e);

			void cMnuMoveDown_Click(Object ^sender, EventArgs ^e);

			void cMnuDelete_Click(Object ^sender, EventArgs ^e);

			void cMnuSelLeft_Click(Object ^sender, EventArgs ^e);

			void cMnuSelRight_Click(Object ^sender, EventArgs ^e);

			void cMnuMargLeft_Click(Object ^sender, EventArgs ^e);

			void cMnuMargRight_Click(Object ^sender, EventArgs ^e);

			void cMnuMargTop_Click(Object ^sender, EventArgs ^e);

			void cMnuMargBottom_Click(Object ^sender, EventArgs ^e);

			void cMnuSelTop_Click(Object ^sender, EventArgs ^e);

			void cMnuSelBottom_Click(Object ^sender, EventArgs ^e);

			void cMnuSelHor_Click(Object ^sender, EventArgs ^e);

			void cMnuSelVert_Click(Object ^sender, EventArgs ^e);

			void cMnuMargHor_Click(Object ^sender, EventArgs ^e);

			void cMnuMargVert_Click(Object ^sender, EventArgs ^e);

			void cMnuSelWidth_Click(Object ^sender, EventArgs ^e);

			void cMnuSelHeight_Click(Object ^sender, EventArgs ^e);

			void cMnuMargWidth_Click(Object ^sender, EventArgs ^e);

			void cMnuMargHeight_Click(Object ^sender, EventArgs ^e);

#pragma endregion

	private:
		/// <summary>
		/// Required designer variable.
		/// </summary>


#pragma region Windows Form Designer generated code
		/// <summary>
		/// Required method for Designer support - do not modify
		/// the contents of this method with the code editor.
		/// </summary>
		void InitializeComponent(void)
		{
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->_hScrollBarPanel = gcnew System::Windows::Forms::Panel();
			this->_hScrollBar = gcnew System::Windows::Forms::HScrollBar();
			this->_vScrollBar = gcnew System::Windows::Forms::VScrollBar();
			this->_contextMenuRight = gcnew System::Windows::Forms::ContextMenu();
			this->_cMnuMoveUp = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMoveDown = gcnew System::Windows::Forms::MenuItem();
			this->_menuItem2 = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelAli = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelLeft = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelRight = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelTop = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelBottom = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelHor = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelVert = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMarAli = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargLeft = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargRight = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargTop = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargBottom = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargHor = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargVert = gcnew System::Windows::Forms::MenuItem();
			this->_menuItem19 = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelFit = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelWidth = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuSelHeight = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMarFit = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargWidth = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuMargHeight = gcnew System::Windows::Forms::MenuItem();
			this->_menuItem4 = gcnew System::Windows::Forms::MenuItem();
			this->_cMnuDelete = gcnew System::Windows::Forms::MenuItem();
			this->_hScrollBarPanel->SuspendLayout();
			this->SuspendLayout();
			// 
			// _hScrollBarPanel
			// 
			this->_hScrollBarPanel->Location = System::Drawing::Point(0, 0);
			this->_hScrollBarPanel->Name = L"_hScrollBarPanel";
			this->_hScrollBarPanel->Size = System::Drawing::Size(200, 100);
			this->_hScrollBarPanel->TabIndex = 0;
			// 
			// _hScrollBar
			// 
			this->_hScrollBar->Location = System::Drawing::Point(0, 0);
			this->_hScrollBar->Name = L"_hScrollBar";
			this->_hScrollBar->Size = System::Drawing::Size(80, 17);
			this->_hScrollBar->TabIndex = 0;
			// 
			// _vScrollBar
			// 
			this->_vScrollBar->Location = System::Drawing::Point(0, 0);
			this->_vScrollBar->Name = L"_vScrollBar";
			this->_vScrollBar->Size = System::Drawing::Size(17, 80);
			this->_vScrollBar->TabIndex = 0;
			// 
			// _cMnuMoveUp
			// 
			this->_cMnuMoveUp->Index = 0;
			this->_cMnuMoveUp->Text = TopoGraphicxGIS::MessageStrings::LayoutMenuStripSelectMoveUp;
			this->_cMnuMoveUp->Click += gcnew System::EventHandler(this->cMnuMoveUp_Click);
						// 
						// _cMnuMoveDown
						// 
			this->_cMnuMoveDown->Index = 1;
			this->_cMnuMoveDown->Text = TopoGraphicxGIS::MessageStrings::LayoutMenuStripSelectMoveDown;
			this->_cMnuMoveDown->Click += gcnew System::EventHandler(this->cMnuMoveDown_Click);
						// 
						// _menuItem2
						// 
			this->_menuItem2->Index = 2;
			this->_menuItem2->Text = "";
			// 
			// _cMnuSelAli
			// 
			this->_cMnuSelAli->Index = 3;
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelLeft);
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelAli); 
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelRight);
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelTop);
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelBottom);
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelHor);
			this->_cMnuSelAli->MenuItems->Add(this->_cMnuSelVert);
			this->_cMnuSelAli->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuSelectionAlignment;
			// 
			// _cMnuSelLeft
			// 
			this->_cMnuSelLeft->Index = 0;
			this->_cMnuSelLeft->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuLeft;
			this->_cMnuSelLeft->Click += gcnew System::EventHandler(this->cMnuSelLeft_Click);
			// 
			// _cMnuSelRight
			// 
			this->_cMnuSelRight->Index = 1;
			this->_cMnuSelRight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuRight;
			this->_cMnuSelRight->Click += gcnew System::EventHandler(this->cMnuSelRight_Click);
			// 
			// _cMnuSelTop
			// 
			this->_cMnuSelTop->Index = 2;
			this->_cMnuSelTop->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuTop;
			this->_cMnuSelTop->Click += gcnew System::EventHandler(this->cMnuSelTop_Click);
			// 
			// _cMnuSelBottom
			// 
			this->_cMnuSelBottom->Index = 3;
			this->_cMnuSelBottom->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuBottom;
			this->_cMnuSelBottom->Click += gcnew System::EventHandler(this->cMnuSelBottom_Click);
			// 
			// _cMnuSelHor
			// 
			this->_cMnuSelHor->Index = 4;
			this->_cMnuSelHor->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHor;
			this->_cMnuSelHor->Click += gcnew System::EventHandler(this->cMnuSelHor_Click);
			// 
			// _cMnuSelVert
			// 
			this->_cMnuSelVert->Index = 5;
			this->_cMnuSelVert->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuVert;
			this->_cMnuSelVert->Click += gcnew System::EventHandler(this->cMnuSelVert_Click);
			// 
			// _cMnuMarAli
			// 
			this->_cMnuMarAli->Index = 4;
			this->_cMnuMarAli->MenuItems->Add(this->_cMnuMargLeft);
			this->_cMnuMarAli->MenuItems->Add(this->_cMnuMargRight);
			this->_cMnuMarAli->MenuItems->Add(this->_cMnuMargTop);
			this->_cMnuMarAli->MenuItems->Add(this->_cMnuMargBottom);
			this->_cMnuMarAli->MenuItems->Add(this->_cMnuMargHor);
			this->_cMnuMarAli->MenuItems->Add(this->_cMnuMargVert);
			this->_cMnuMarAli->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuMargAlign;
			// 
			// _cMnuMargLeft
			// 
			this->_cMnuMargLeft->Index = 0;
			this->_cMnuMargLeft->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuLeft;
			this->_cMnuMargLeft->Click += gcnew System::EventHandler(this->cMnuMargLeft_Click);
			// 
			// _cMnuMargRight
			// 
			this->_cMnuMargRight->Index = 1;
			this->_cMnuMargRight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuRight;
			this->_cMnuMargRight->Click += gcnew System::EventHandler(this->cMnuMargRight_Click);
			// 
			// _cMnuMargTop
			// 
			this->_cMnuMargTop->Index = 2;
			this->_cMnuMargTop->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuTop;
			this->_cMnuMargTop->Click += gcnew System::EventHandler(this->cMnuMargTop_Click);
			// 
			// _cMnuMargBottom
			// 
			this->_cMnuMargBottom->Index = 3;
			this->_cMnuMargBottom->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuBottom;
			this->_cMnuMargBottom->Click += gcnew System::EventHandler(this->cMnuMargBottom_Click);
			// 
			// _cMnuMargHor
			// 
			this->_cMnuMargHor->Index = 4;
			this->_cMnuMargHor->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHor;
			this->_cMnuMargHor->Click += gcnew System::EventHandler(this->cMnuMargHor_Click);
			// 
			// _cMnuMargVert
			// 
			this->_cMnuMargVert->Index = 5;
			this->_cMnuMargVert->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuVert;
			this->_cMnuMargVert->Click += gcnew System::EventHandler(this->cMnuMargVert_Click);
			// 
			// _menuItem19
			// 
			this->_menuItem19->Index = 5;
			this->_menuItem19->Text = "";
			// 
			// _cMnuSelFit
			// 
			this->_cMnuSelFit->Index = 6;
			this->_cMnuSelFit->MenuItems->Add(this->_cMnuSelWidth);
			this->_cMnuSelFit->MenuItems->Add(this->_cMnuSelHeight);
			this->_cMnuSelFit->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuSelectionFit;
			// 
			// _cMnuSelWidth
			// 
			this->_cMnuSelWidth->Index = 0;
			this->_cMnuSelWidth->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuWidth;
			this->_cMnuSelWidth->Click += gcnew System::EventHandler(this->cMnuSelWidth_Click);
			// 
			// _cMnuSelHeight
			// 
			this->_cMnuSelHeight->Index = 1;
			this->_cMnuSelHeight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHeight;
			this->_cMnuSelHeight->Click += gcnew System::EventHandler(this->cMnuSelHeight_Click);
			// 
			// _cMnuMarFit
			// 
			this->_cMnuMarFit->Index = 7;
			this->_cMnuMarFit->MenuItems->Add(this->_cMnuMargWidth);
			this->_cMnuMarFit->MenuItems->Add(this->_cMnuMargHeight);
			this->_cMnuMarFit->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuMarginFit;
			// 
			// _cMnuMargWidth
			// 
			this->_cMnuMargWidth->Index = 0;
			this->_cMnuMargWidth->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuWidth;
			this->_cMnuMargWidth->Click += gcnew System::EventHandler(this->cMnuMargWidth_Click);
			// 
			// _cMnuMargHeight
			// 
			this->_cMnuMargHeight->Index = 1;
			this->_cMnuMargHeight->Text = TopoGraphicxGIS::MessageStrings::LayoutCmnuHeight;
			this->_cMnuMargHeight->Click += gcnew System::EventHandler(this->cMnuMargHeight_Click);
			// 
			// _menuItem4
			// 
			this->_menuItem4->Index = 8;
			this->_menuItem4->Text = "";
			// 
			// _cMnuDelete
			// 
			this->_cMnuDelete->Index = 9;
			this->_cMnuDelete->Text = TopoGraphicxGIS::MessageStrings::LayoutMenuStripSelectDelete;
			this->_cMnuDelete->Click += gcnew System::EventHandler(this->cMnuDelete_Click);
			// 
			// LayoutControl
			// 

			// 
			// _contextMenuRight
			// 
			this->_contextMenuRight->MenuItems->Add(this->_cMnuMoveUp);
			this->_contextMenuRight->MenuItems->Add(this->_cMnuMoveDown);
			this->_contextMenuRight->MenuItems->Add(this->_menuItem2);
			this->_contextMenuRight->MenuItems->Add(this->_cMnuSelAli);
			this->_contextMenuRight->MenuItems->Add(this->_cMnuMarAli);
			this->_contextMenuRight->MenuItems->Add(this->_menuItem19);
			this->_contextMenuRight->MenuItems->Add(this->_cMnuSelFit);
			this->_contextMenuRight->MenuItems->Add(this->_cMnuMarFit);
			this->_contextMenuRight->MenuItems->Add(this->_menuItem4);
			this->_contextMenuRight->MenuItems->Add(this->_cMnuDelete);

			this->AutoScaleDimensions = System::Drawing::SizeF(6, 13);
			this->AutoScaleMode = System::Windows::Forms::AutoScaleMode::Font;
			this->AutoScroll = true;
			this->Name = L"LayoutControl";
			this->ResumeLayout(false);

		}
#pragma endregion
	};

	}
}
