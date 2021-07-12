#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class SizeBox; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/14/2009 11:22:04 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// SymbolSizeChooser
		/// </summary>
		[DefaultEvent("SelectedSizeChanged")]
		public ref class SymbolSizeChooser : Control, ISupportInitialize
		{

			/// <summary>
			/// Occurs when the selected size has changed
			/// </summary>
		public:
			event EventHandler ^SelectedSizeChanged;



			#pragma region Private Variables


		private:
			ISymbol ^_symbol;
			Size2D ^_selectedSize;
			Orientation ^_orientation;
			Size ^_boxSize;
			Color ^_boxSelectionColor;
			Color ^_boxBackColor;
			List<SizeBox^> ^_boxes;
			int _numBoxes = 0;
			Size2D ^_minSize;
			Size2D ^_maxSize;
			int _roundingRadius = 0;
			bool _isInitializing = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of SymbolSizeChooser
			/// </summary>
		public:
			SymbolSizeChooser();

			/// <summary>
			/// Gets or sets a new SymbolSize chooser, specifying the symbol as part of the constructor.
			/// </summary>
			/// <param name="symbol">The symbol to draw.</param>
			SymbolSizeChooser(ISymbol ^symbol);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Forces the box sub-categories to refresh given the new content.
			/// </summary>
		public:
			virtual void RefreshBoxes();

		private:
			void CreateBox(int i);

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the normal background color for the boxes.
			/// </summary>
		public:
			[Description("Gets or sets the normal background color for the boxes.")]
			property Color ^BoxBackColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the box selection color
			/// </summary>
			[Description("Gets or sets the box selection color")]
			property Color ^BoxSelectionColor
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets the rectangular extent for all the boxes.  This is not the size of the symbol.
			/// </summary>
			[Description("Gets or sets the rectangular extent for all the boxes.  This is not the size of the symbol.")]
			property Size ^BoxSize
			{
				Size ^get();
				void set(Size ^value);
			}

			/// <summary>
			/// Gets or sets the maximum symbol size.  
			/// </summary>
			[Description("Gets or sets the maximum symbol size."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property Size2D ^MaximumSymbolSize
			{
				Size2D ^get();
				void set(Size2D ^value);
			}

			/// <summary>
			/// Gets or sets the minimum symbol size
			/// </summary>
			[Description("Gets or sets the minimum symbol size"), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property Size2D ^MinimumSymbolSize
			{
				Size2D ^get();
				void set(Size2D ^value);
			}

			/// <summary>
			/// Gets or sets whether the boxes are drawn horizontally or vertically.
			/// </summary>
			[Description("Gets or sets whether the boxes are drawn horizontally or vertically.")]
			property Orientation ^Orientation
			{
				Orientation ^get();
				void set(Orientation ^value);
			}

			/// <summary>
			/// Gets or sets the number of boxes
			/// </summary>
			[Description("Gets or sets the number of boxes")]
			property int NumBoxes
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// Gets or sets the symbol to use for this control.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property ISymbol ^Symbol
			{
				ISymbol ^get();
				void set(ISymbol ^value);
			}

			/// <summary>
			/// Gets or sets the rounding radius for the boxes
			/// </summary>
			[Description("Gets or sets the rounding radius for the boxes")]
			property int RoundingRadius
			{
				int get();
				void set(int value);
			}

			/// <summary>
			/// Gets or sets the currently selected size.
			/// </summary>
			[Description("Gets or sets the currently selected size."), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property Size2D ^SelectedSize
			{
				Size2D ^get();
				void set(Size2D ^value);
			}



			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Fires the selected size changed event
			/// </summary>
		protected:
			virtual void OnSelectedSizeChanged();

			/// <summary>
			/// Occurs when the mouse is clicked down
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseDown(MouseEventArgs ^e) override;

			/// <summary>
			/// Handles the mouse up situation
			/// </summary>
			/// <param name="e"></param>
			virtual void OnMouseUp(MouseEventArgs ^e) override;


			/// <summary>
			/// Occurs durring drawing but is overridable by subclasses
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clip"></param>
			virtual void OnDraw(Graphics ^g, Rectangle ^clip);

			/// <summary>
			/// Prevent flicker
			/// </summary>
			/// <param name="pevent"></param>
			virtual void OnPaintBackground(PaintEventArgs ^pevent) override;

			/// <summary>
			/// Occurs as the SymbolSizeChooser control is being drawn.
			/// </summary>
			/// <param name="e"></param>
			virtual void OnPaint(PaintEventArgs ^e) override;

			#pragma endregion


			// Updates this control to show the recently submitted size of a new symbol
		private:
			void UpdateControl();


			#pragma region ISupportInitialize Members

			/// <summary>
			/// Prevent redundant updates to the boxes every time a property is changed
			/// </summary>
		public:
			virtual void BeginInit() sealed;

			/// <summary>
			/// Enable live updating so that from now on, changes rebuild boxes.
			/// </summary>
			virtual void EndInit() sealed;

			#pragma endregion
		};
	}
}
