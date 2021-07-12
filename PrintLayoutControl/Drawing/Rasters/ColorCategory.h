#pragma once

#include "../Category.h"
#include "IColorCategory.h"
#include "../GradientModels.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/19/2008 4:16:01 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ColorCategory
		/// </summary>
		[ToolboxItem(false)]
		public ref class ColorCategory : Category, IColorCategory
		{

			#pragma region Events


			/// <summary>
			/// Occurs when this colorbreak recieved instructions to show an editor.  If this is
			/// handled, then no action will be taken.
			/// </summary>
		public:
			event HandledEventHandler ^EditItem;


			#pragma endregion


			#pragma region Private Variables

		private:
			Color ^_highColor;
			GradientModels _gradientModel = safe_cast<GradientModels>(0);
			Color ^_lowColor;
			initonly List<MenuItem^> ^_contextMenuItems;
			ColorCategory ^_editCopy;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorCategory
			/// </summary>
		public:
			ColorCategory();



			/// <summary>
			/// Fires the EditItem event.  If e returns handled, then this will not launch the default editor
			/// </summary>
			/// <param name="e">The HandledEventArgs</param>
		protected:
			virtual void OnEditItem(HandledEventArgs ^e);

		private:
			void Edit_Break(Object ^sender, EventArgs ^e);

			void ColorPicker_ChangesApplied(Object ^sender, EventArgs ^e);



			void Remove_Break(Object ^sender, EventArgs ^e);



			/// <summary>
			/// Creates a colorbreak that has a single value, which can be an object of any type.
			/// The LowValue field will contain this single value.
			/// </summary>
			/// <param name="value">The value to test.</param>
		public:
			ColorCategory(double value);

			/// <summary>
			/// Creates a colorbreak that has a single value, which can be an object of any type.
			/// The LowValue field will contain this single value.
			/// </summary>
			/// <param name="value">The value to test.</param>
			/// <param name="color">The color to use as the low value.</param>
			ColorCategory(double value, Color ^color);

			/// <summary>
			/// Creates a new color category, but doesn't specify the colors themselves.
			/// </summary>
			/// <param name="startValue">The start value</param>
			/// <param name="endValue">The end value</param>
			ColorCategory(Nullable<double> startValue, Nullable<double> endValue);



			/// <summary>
			/// Creates a bi-valued colorbreak that will automatically test which of the specified values is higher
			/// and use that as the high value.  The other will become the low value.  This will be set to a
			/// bi-value colorbreak.
			/// </summary>
			/// <param name="startValue">One of the values to use in this colorbreak.</param>
			/// <param name="endValue">The other value to use in this colorbreak.</param>
			/// <param name="lowColor">The color to assign to the higher of the two values</param>
			/// <param name="highColor">The color to assign to the lower of the two values</param>
			ColorCategory(Nullable<double> startValue, Nullable<double> endValue, Color ^lowColor, Color ^highColor);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// This is primarilly used in the BiValue situation where a color needs to be generated
			/// somewhere between the startvalue and the endvalue.
			/// </summary>
			/// <param name="value">The value to be converted into a color from the range on this colorbreak</param>
			/// <returns>A color that is selected from the range values.</returns>
		public:
			virtual Color ^CalculateColor(double value);



			/// <summary>
			/// Returns an integer that ranges from 0 to 255.  If value is larger than 255, the value will be equal to 255.
			/// If the value is smaller than 255, it will be equal to 255.
			/// </summary>
			/// <param name="value">A Double value to convert.</param>
			/// <returns>An integer ranging from 0 to 255</returns>
		private:
			static int ByteRange(double value);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets how the color changes are distributed across the
			/// BiValued range.  If IsBiValue is false, this does nothing.
			/// </summary>
		public:
			property GradientModels GradientModel
			{
				virtual GradientModels get();
				virtual void set(GradientModels value);
			}

			/// <summary>
			/// Gets or sets the second of two colors to be used.
			/// This is only used for BiValued breaks.  
			/// </summary>
			property Color ^HighColor
			{
				virtual Color ^get();
				virtual void set(Color ^value);
			}




			/// <summary>
			/// This not only indicates that there are two values,
			/// but that the values are also different from one another.
			/// </summary>
			property bool IsBiValue
			{
				virtual bool get();
			}

			/// <summary>
			/// Gets or sets the color to be used for this break.  For
			/// BiValued breaks, this only sets one of the colors.  If
			/// this is higher than the high value, both are set to this.
			/// If this equals the high value, IsBiValue will be false.
			/// </summary>
			property Color ^LowColor
			{
				virtual Color ^get();
				virtual void set(Color ^value);
			}














			#pragma endregion



			#pragma region ILegendItem Members

			/// <summary>
			/// Paints legend symbol
			/// </summary>
			/// <param name="g"></param>
			/// <param name="box"></param>
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box) override;



			#pragma endregion




		};
	}
}
