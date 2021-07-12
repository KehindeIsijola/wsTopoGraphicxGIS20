#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ThreeColumnHeaderPanel; } }
namespace TopoGraphicxGIS { namespace Components { ref class ColorBreakPanel; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2008 4:20:25 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Data;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// Creates a new viewer control
		/// </summary>
		[Designer(ColorBreakViewerDesigner::typeid), ToolboxBitmap(ColorBreakViewer::typeid, "UserControl.ico")]
		public ref class ColorBreakViewer : UserControl
		{
			#pragma region Events

			/// <summary>
			/// Occurs if someone changes the color breaks in use.
			/// </summary>
		public:
			event EventHandler ^DataChanged;

			/// <summary>
			/// Occurs if the status changes from having an error to not having one.
			/// </summary>
			event EventHandler ^StatusUpdated;

			#pragma endregion


			#pragma region Private Variables

			// Drawing related constants and variables
		private:
			int _itemSpacing = 2;
			int _itemHeight = 18;


			IList<IColorCategory^> ^_colorBreaks;

			// Coordinated properties 
			Color ^_highlightColor = System::Drawing::SystemColors::Highlight;
			Color ^_highlightTextColor = System::Drawing::SystemColors::HighlightText;
			HorizontalAlignment ^_textAlignment; // for values & legend text

			// required designer variables
			System::ComponentModel::IContainer ^components = nullptr;
			ThreeColumnHeaderPanel ^pnlHeader;
			VScrollBar ^scrContentScrollBar;
			ColorBreakPanel ^pnlColors;
			ColorBreakPanel ^pnlValues;
			ColorBreakPanel ^pnlCaptions;
			Panel ^pnlContent;
			Splitter ^divContentSplitter;
			LayerTypes ^_layerType;


			#pragma endregion

			#pragma region Component Designer generated code

			/// <summary> 
			/// Required method for Designer support - do not modify 
			/// the contents of this method with the code editor.
			/// </summary>
		public:
			virtual ~ColorBreakViewer()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ColorBreakViewer()
			{
				this->DisposeObject(false);
			}

		private:
			void InitializeComponent();




			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructor
			/// </summary>
		public:
			ColorBreakViewer();



		private:
			void ColorBreakViewer_KeyPress(Object ^sender, KeyPressEventArgs ^e);

			/// <summary>
			/// Adds event handlers 
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnLoad(EventArgs ^e) override;

			/// <summary>
			/// Resets all the sub-pannels
			/// </summary>
			/// <param name="e"></param>
			virtual void OnInvalidated(InvalidateEventArgs ^e) override;







			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Clears the selection 
			/// </summary>
		public:
			void ClearSelection();


			 /// <summary>
			/// Obtains the IColorCategory being represented at the specified yPosition on this control.
			/// </summary>
			/// <param name="y">The integer specifying the position with 0 being the top of the control.</param>
			/// <returns>An IColorCategory</returns>
			IColorCategory ^GetItemAt(int y);

			/// <summary>
			/// Obtains the zero-based integer index of the color break located at the specified position.
			/// </summary>
			/// <param name="y">The integer coordinate from the top of this ColorBreakViewer control</param>
			/// <returns>an integer index in ColorBreaks, or -1 if the member was not found.</returns>
			int GetIndexAt(int y);

			/// <summary>
			/// Assigns the colorbreaks to this control.
			/// </summary>
			/// <param name="colorBreaks"></param>
			void IntializeControl(IList<IColorCategory^> ^colorBreaks);




			#pragma endregion

			#pragma region Properties




			/// <summary>
			/// Gets the list of colorbreaks currently in this viewer.
			/// </summary>
		internal:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IList<IColorCategory^> ^ColorBreaks
			{
				IList<IColorCategory^> ^get();
				void set(IList<IColorCategory^> ^value);
			}

			/// <summary>
			/// The left panel, which draws colors.
			/// </summary>
			[Category("Panels"), Description("The left panel, which draws colors."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property ColorBreakPanel ^ColorPanel
			{
				ColorBreakPanel ^get();
				void set(ColorBreakPanel ^value);
			}


			/// <summary>
			/// Gets or sets the font to use for the normal text of this control.
			/// </summary>
		public:
			[Category("Appearance"), Description(" Gets or sets the font to use for the normal text of this control.")]
			property Font ^Font
			{
				virtual Font ^get() override;
				virtual void set(Font ^value) override;
			}

			/// <summary>
			/// Gets or sets the color of the background of the header bar.
			/// </summary>
			[Category("Header"), Description("Gets or sets the color of the background of the header bar.")]
			property Color ^HeaderBackgroundColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets whether to draw the black border lines in the header.
			/// </summary>
			[Category("Header"), Description("Gets or sets whether to draw the black border lines in the header.")]
			property bool HeaderBorderVisible
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the font to use in the Caption.
			/// </summary>
			[Category("Header"), Description("Gets or sets the font to use in the Caption.")]
			property Font ^HeaderFont
			{
				Font ^get();
				void set(Font ^value);
			}

			/// <summary>
			/// Gets or sets the color for the text in the header bar.
			/// </summary>
			[Category("Header"), Description("Gets or sets the color for the text in the header bar.")]
			property Color ^HeaderForeColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the horizontal alignment the text in the header bar.
			/// </summary>
			[Category("Header"), Description("Gets or sets the horizontal alignment the text in the header bar.")]
			property System::Windows::Forms::HorizontalAlignment ^HeaderTextAlignment
			{
				System::Windows::Forms::HorizontalAlignment ^get();
				void set(System::Windows::Forms::HorizontalAlignment ^value);
			}

			/// <summary>
			/// Gets or sets the item spacing for this control
			/// </summary>
			[Category("Appearance"), Description("Gets or sets how far apart items are positioned in this control.")]
			property int ItemSpacing
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// Gets or sets the height to use for each item for all the panels.
			/// Setting this will re-set the individual values on the panels as well.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the height to use for each item for all the panels.  Setting this will re-set the individual values on the panels as well.")]
			property int ItemHeight
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets whether or not there are any errors on this control.
			/// </summary>
			property bool HasErrors
			{
				bool get();
			}


			/// <summary>
			/// Gets or sets the bacground color for selected items
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color that should be used as the background color for selected items.")]
			property Color ^HighlightColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the text color to use in selections.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the text color to use in selections.")]
			property Color ^HighlightTextColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets whether or not a text box is currently active on the control
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsEditing
			{
				bool get();
			}

			/// <summary>
			/// Gets or sets the LayerType (for validation purposes)
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property LayerTypes ^LayerType
			{
				LayerTypes ^get();
				void set(LayerTypes ^value);
			}

			/// <summary>
			/// Gets or sets the width of the scroll bar when it becomes visible
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the width of the scroll bar when it becomes visible.")]
			property int ScrollBarWidth
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// Gets or sets the right panel, which shows the legend text.
			/// </summary>
		internal:
			[Category("Panels"), Description("Gets or sets the right panel, which shows the legend text."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property ColorBreakPanel ^TextPanel
			{
				ColorBreakPanel ^get();
				void set(ColorBreakPanel ^value);
			}

			/// <summary>
			/// Gets or sets the text alignment for the value and text columns.
			/// </summary>
		public:
			[Category("Appearance"), Description("Gets or sets the text alignment for the value and text columns.")]
			property HorizontalAlignment ^TextAlignment
			{
				HorizontalAlignment ^get();
				void set(HorizontalAlignment ^value);
			}

			/// <summary>
			/// Gets or sets the middle panel, which shows the actual values.
			/// </summary>
		internal:
			[Category("Panels"), Description("Gets or sets the middle panel, which shows the actual values."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property ColorBreakPanel ^ValuePanel
			{
				ColorBreakPanel ^get();
				void set(ColorBreakPanel ^value);
			}


			#pragma endregion

			#pragma region Protected Methods



			/// <summary>
			/// Updates the scrollbar... not even sure this ever happens
			/// </summary>
			/// <param name="e"></param>
		protected:
			virtual void OnPaint(PaintEventArgs ^e) override;

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
		private:
			void DisposeObject(bool disposing);

			/// <summary>
			/// Fires the DataChanged event.
			/// </summary>
		protected:
			void OnDataChanged();

			/// <summary>
			/// Handles normal resize, but then sets the splitter to the half way point for
			/// content besides the color panel.
			/// </summary>
			/// <param name="e">EventArgs</param>
			virtual void OnResize(EventArgs ^e) override;

			/// <summary>
			/// Fires the StatusUpdated event
			/// </summary>
			virtual void OnStatusUpdate();

			#pragma endregion



			#pragma region Event Handlers

			// Status update
		private:
			void pnlValues_StatusUpdated(Object ^sender, EventArgs ^e);



			// Refresh

			void pnlColors_Refreshed(Object ^sender, EventArgs ^e);

			void pnlValues_Refreshed(Object ^sender, EventArgs ^e);

			void pnlCaptions_Refreshed(Object ^sender, EventArgs ^e);

			// Resize
			void pnlColors_Resize(Object ^sender, EventArgs ^e);

			void pnlCaptions_Resize(Object ^sender, EventArgs ^e);

			void pnlValues_Resize(Object ^sender, EventArgs ^e);



			void ColorSchemeViewer_Resize(Object ^sender, EventArgs ^e);

			// Hide Edit Box

			void pnlColors_EditBoxHidden(Object ^sender, EventArgs ^e);

			void pnlValues_EditBoxHidden(Object ^sender, EventArgs ^e);

			void pnlCaptions_EditBoxHidden(Object ^sender, EventArgs ^e);




			void ColorBreakViewer_Click(Object ^sender, EventArgs ^e);




			void scrContentScrollBar_Scroll(Object ^sender, ScrollEventArgs ^e);



			#pragma endregion

			#pragma region Private Functions

			void ResetHeader();

			void UpdateScrollBar();


			#pragma endregion


		};

		/// <summary>
		/// This just ensures that in designer mode we can access most of the panels to control their properties. 
		/// </summary>
		public ref class ColorBreakViewerDesigner : System::Windows::Forms::Design::ControlDesigner
		{
			/// <summary>
			/// Initializes the component but also ensures the availability of the internal panels
			/// </summary>
			/// <param name="component">The component to initialize</param>
		public:
			virtual void Initialize(System::ComponentModel::IComponent ^component) override;

		};

	}
}
