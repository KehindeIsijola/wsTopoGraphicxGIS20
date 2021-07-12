#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/1/2009 12:24:43 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace System::Windows::Forms;
using namespace System::ComponentModel;
using namespace System::Drawing::Drawing2D;
using namespace TopoGraphicxGIS::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// DashSlider
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public ref class DashSlider
		{
			#pragma region Private Variables

		private:
			Image ^_image;
			Orientation ^_orientation;
			Color ^_color;
			PointF ^_position;
			SizeF ^_size;
			bool _visible = false;
			bool _isDragging = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DashSlider
			/// </summary>
		public:
			DashSlider(Orientation ^sliderOrientation);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Draws the current control
			/// </summary>
			/// <param name="g"></param>
			/// <param name="clipRectangle"></param>
			/// <returns></returns>
			virtual void Draw(Graphics ^g, Rectangle ^clipRectangle);





			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets an image that can be used instead of the default triangular drawing
			/// </summary>
			[Description("Gets or sets an image that can be used instead of the default drawing")]
			property Image ^Image
			{
				Image ^get();
				void set(Image ^value);
			}


			#pragma endregion

			#pragma region Private Methods

			/// <summary>
			/// Creates a Gradient Brush
			/// </summary>
			/// <param name="color"></param>
			/// <param name="topLeft"></param>
			/// <param name="bottomRight"></param>
			/// <returns></returns>
		protected:
			LinearGradientBrush ^CreateGradientBrush(Color ^color, PointF ^topLeft, PointF ^bottomRight);

			/// <summary>
			/// Gets or sets whether this control is vertical or horizontal
			/// </summary>
		public:
			[Description("Gets or sets whether this control is vertical or horizontal")]
			property Orientation ^Orientation
			{
				Orientation ^get();
			}

			/// <summary>
			/// Gets the bounds of this slider.
			/// </summary>
			[Browsable(false)]
			property RectangleF ^Bounds
			{
				virtual RectangleF ^get();

			}



			/// <summary>
			/// Gets or sets the color for this control if it is not using a custom image.
			/// </summary>
			[Description("Gets or sets the color for this control if it is not using a custom image.")]
			property Color ^Color
			{
				Color ^get();
				void set(Color ^value);
			}

			/// <summary>
			/// Gets or sets whether or not this slider is in the process of being adjusted
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool IsDragging
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the position.  Whether the X or Y coordinate is used depends on the orientation.
			/// </summary>
			[Description("Gets or sets the position.  Whether the X or Y coordinate is used depends on the orientation."), TypeConverter(PointFConverter::typeid)]
			property PointF ^Position
			{
				PointF ^get();
				void set(PointF ^value);
			}

			/// <summary>
			/// Gets or sets the size of this slider.  This is only used when the slider is not based on an image.
			/// </summary>
			[Description("Gets or sets the size of this slider.  This is only used when the slider is not based on an image."), TypeConverter(ExpandableObjectConverter::typeid)]
			property SizeF ^Size
			{
				SizeF ^get();
				void set(SizeF ^value);
			}

			/// <summary>
			/// Gets or sets a boolean indicating whether this slider will draw itself.
			/// </summary>
			[Description("Gets or sets a boolean indicating whether this slider will draw itself.")]
			property bool Visible
			{
				bool get();
				void set(bool value);
			}



			#pragma endregion

		};
	}
}
