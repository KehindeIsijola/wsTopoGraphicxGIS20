#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/2/2008 2:21:55 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// ColorHeaderPanel
		/// </summary>
		private ref class ThreeColumnHeaderPanel : Panel
		{
			#pragma region Private Variables

		private:
			bool _autoSizeLeftColumn = true;
			bool _autoSizeHeight = true;
			String ^_leftColumnText = "Colors";
			int _leftColumnWidth = 100;
			String ^_middleColumnText = "Values";
			int _middleColumnWidth = 0;
			int _padding = 0;
			String ^_rightColumnText = "Captions";
			int _rightColumnWidth = 0;
			HorizontalAlignment ^_textAlignment;
			bool _borderVisible = false;
			Color ^_paddingColor = SystemColors::ButtonFace;

			SolidBrush ^_backBrush;
			SolidBrush ^_foreBrush;
			SolidBrush ^_paddingBrush;
			bool _isSuspended = false;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorHeaderPanel
			/// </summary>
		public:
			virtual ~ThreeColumnHeaderPanel()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ThreeColumnHeaderPanel()
			{
				this->DisposeObject(false);
			}

		public:
			ThreeColumnHeaderPanel();


			/// <summary>
			/// Disposes brushes
			/// </summary>
			/// <param name="disposing"></param>
		private:
			void DisposeObject(bool disposing);

			#pragma endregion



			#pragma region Methods



			/// <summary>
			/// Actually performs the autosize.
			/// </summary>
		public:
			void AdjustSize();

			/// <summary>
			/// Prevents flicker by preventing this from doing anything
			/// </summary>
			/// <param name="e">PaintEventArgs</param>
		protected:
			virtual void OnPaintBackground(PaintEventArgs ^e) override;

			/// <summary>
			/// Overrides the basic paint method and draws the caption content.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;


		private:
			void DrawCentered(Graphics ^g, String ^text, RectangleF ^box);

			void DrawRight(Graphics ^g, String ^text, RectangleF ^box);

			/// <summary>
			/// Controls the resizing so that the text is drawn correctly.
			/// </summary>
			/// <param name="eventargs">EventArgs</param>
		protected:
			virtual void OnResize(EventArgs ^eventargs) override;

		private:
			void AdjustColumnSize();

			/// <summary>
			/// Allows drawing
			/// </summary>
		public:
			void ResumeLayout() new;

			/// <summary>
			/// Temporarilly prevents drawing while several parameters are adjusted
			/// </summary>
			void SuspendLayout() new;

			#pragma endregion

			#pragma region Properties




			/// <summary>
			/// Gets or sets whether to draw a black pen border around each caption
			/// </summary>
			[Category("Appearance"), Description("Gets or sets whether to draw a black pen border around each caption")]
			property bool BorderVisible
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets the caption for the left column
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the caption for the left column")]
			property String ^LeftColumnText
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the integer width of the left column.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the integer width of the left column.")]
			property int LeftColumnWidth
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets a boolean.  If true, the left column will adjust to the size of the text.
			/// </summary>
			[Category("Appearance"), Description(" Gets or sets whether the left column should adjust to the size of the text.")]
			property bool AutoSizeLeftColumn
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean.  If true, the header will automatically adjust to fit the text.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets a boolean.  If true, the header will automatically adjust to fit the text.")]
			property bool AutoSizeHeight
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the font being used for this Header Panel.  If either of the AutoSize properties are true,
			/// setting this will resize the panel.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the font being used for this Header Panel.")]
			property Font ^Font
			{
				virtual Font ^get() override;
				virtual void set(Font ^value) override;
			}


			/// <summary>
			/// Gets or sets the caption for the middle column
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the caption for the middle column")]
			property String ^MiddleColumnText
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the integer width of the middle column.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the integer width of the middle column.")]
			property int MiddleColumnWidth
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the integer spacing to use around the text.  The height of the panel
			/// will adjust to fit the text plus padding on either side.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the integer width of the middle column.")]
			property int CellPadding
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the color of the padding region.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the color of any visible padding.")]
			property Color ^PaddingColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the caption for the value column.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the caption for the right column")]
			property String ^RightColumnText
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the integer width of the right column.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the integer width of the right column.")]
			property int RightColumnWidth
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the horizontal alignment for the text.
			/// </summary>
			[Category("Appearance"), Description("Gets or sets the horziontal alignment for the text.")]
			property HorizontalAlignment ^TextAlignment
			{
				HorizontalAlignment ^get();
				void set(HorizontalAlignment ^value);
			}


			#pragma region HiddenProperties

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool AutoScroll
			{
				bool get() new;
				void set(bool value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property System::Drawing::Point ^AutoScrollOffset
			{
				System::Drawing::Point ^get() new;
				void set(System::Drawing::Point ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool AllowDrop
			{
				bool get() new;
				void set(bool value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool AutoSize
			{
				bool get() new;
				void set(bool value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property AutoSizeMode ^AutoSizeMode
			{
				AutoSizeMode ^get() new;
				void set(AutoSizeMode ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Image ^BackgroundImage
			{
				Image ^get() new;
				void set(Image ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property ImageLayout ^BackgroundImageLayout
			{
				ImageLayout ^get() new;
				void set(ImageLayout ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property BindingContext ^BindingContext
			{
				BindingContext ^get() new;
				void set(BindingContext ^value) new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property System::Windows::Forms::Layout::LayoutEngine ^LayoutEngine
			{
				System::Windows::Forms::Layout::LayoutEngine ^get() new;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Size ^MaximumSize
			{
				virtual Size ^get() override;
				virtual void set(Size ^value) override;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Size ^MinimumSize
			{
				virtual Size ^get() override;
				virtual void set(Size ^value) override;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property RightToLeft ^RightToLeft
			{
				virtual RightToLeft ^get() override;
				virtual void set(RightToLeft ^value) override;
			}

			/// <summary>
			/// Hidden
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^Text
			{
				String ^get() new;
				void set(String ^value) new;
			}

			#pragma endregion



			#pragma endregion



		};
	}
}
