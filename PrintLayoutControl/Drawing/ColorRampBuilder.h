#pragma once

#include "IColorRampBuilder.h"
#include "ColorSchemes.h"
#include "GradientModels.h"
#include "Rasters/ColorScheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IColorRampBuilder; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/29/2008 8:44:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Xml;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ColorRampBuilder
		/// </summary>
		public ref class ColorRampBuilder : IColorRampBuilder
		{
			#pragma region Events

			/// <summary>
			/// Occurs when the symbology has been changed
			/// </summary>
		public:
			event EventHandler ^SymbologyChanged;

			/// <summary>
			/// Occurs if any of the properties that would contribute to bitmap construction have changed
			/// </summary>
			event EventHandler ^ColorSchemeChanged;

			#pragma endregion


			#pragma region Private Variables

		private:
			IColorBreakList ^_colorBreaks;
			ColorSchemes _colorScheme = safe_cast<ColorSchemes>(0);
			bool _symbologyHasChanged = false;
			initonly double _maximum;
			initonly double _minimum;
			float _opacity = 0;
			GradientModels _gradientModel = safe_cast<GradientModels>(0);
			NumberFormats ^_numberFormat;
			int _decimalCount = 0;
			bool _colorSchemeHasChanged = false;
			ILegendItem ^_parent;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates this item as a base class to be fleshed out later.
			/// </summary>
		protected:
			ColorRampBuilder();

			/// <summary>
			/// This can be used by derivative classes to create a new, empty instance of a ColorRampBuilder
			/// where Minimum and Maximum are overridden.
			/// </summary>
			ColorRampBuilder(ILegendItem ^parent);



			/// <summary>
			/// Creates a new instance of ColorRampBuilder
			/// </summary>
			/// <param name="maximum">THe maximum value</param>
			/// <param name="minimum">The minimum value</param>
		public:
			ColorRampBuilder(double minimum, double maximum);

			/// <summary>
			/// Creates a new instance of ColorRampBuilder
			/// </summary>
			/// <param name="minimum">The minimum value</param>
			/// <param name="maximum">The maximum value</param>
			/// <param name="parent">The legend item to use as a parent</param>
			ColorRampBuilder(double minimum, double maximum, ILegendItem ^parent);



		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This creates a colorbreak with the specified range, but all the other
			/// characteristics of this ColorRampBuilder, like NumberFormat and Decimal Count and Gradient style.
			/// </summary>
			/// <param name="value">The single value to use when creating the new colorbreak.</param>
		public:
			virtual IRasterCategory ^AddColorBreak(IComparable ^value);

			/// <summary>
			/// This creates a colorbreak with the specified range, but all the other
			/// characteristics of this ColorRampBuilder, like NumberFormat and Decimal Count and Gradient style.
			/// </summary>
			/// <param name="startValue">The start value.  If this is lower than endValue, it will become the low value, otherwise, it will become the high value.</param>
			/// <param name="endValue">The end Value.  If this is lower than startValue, it will become the low value, otherwise, it will become the high value.</param>
			virtual IRasterCategory ^AddColorBreak(IComparable ^startValue, IComparable ^endValue);

			/// <summary>
			/// This creates a deep clone of the member because the typical case wants a "backup" of the
			/// colorscheme.  
			/// </summary>
			virtual Object ^Clone() sealed;

			/// <summary>
			/// This creates a deep clone of the member because the typical case wants a "backup" of the
			/// colorscheme.  
			/// </summary>
			/// <returns>An IColorRampBuilder with a duplicate set of colorbreaks, maxima, minima etc.</returns>
			virtual IColorRampBuilder ^Copy() sealed;

			/// <summary>
			/// Creates a hue ramp.  The specified fromColor provides the saturation and lightness
			/// and starting/ending hue to use.
			/// </summary>
			/// <param name="numBreaks">The integer number of breaks to included in the hue ramp.</param>
			/// <param name="fromColor">The color to provide the lightness and saturation for the ramp.</param>
			/// <param name="isContinuous">If this is false, each break has one value.  If it is true, then each break is a range of colors.</param>
			/// <param name="isAscending">If this is true, increasing values get increasing hue</param>
			virtual void CreateHueRamp(int numBreaks, Color ^fromColor, bool isContinuous, bool isAscending);



			/// <summary>
			/// Opens color scheme settings from a mwleg file
			/// </summary>
			/// <param name="filename">The mwleg file to open.</param>
			virtual void Open(String ^filename);

			/// <summary>
			/// Saves color scheme settings 
			/// </summary>
			/// <param name="filename">the mwleg file to save to</param>
			virtual void Save(String ^filename);

			/// <summary>
			/// Creates the specified number of breaks that subdivide the range of raster values into
			/// the specified number of colorbreaks.  The breaks will use LowColor for the lowest
			/// colors and range to HighColor for the highest colors.
			/// </summary>
			/// <param name="numBreaks">The integer number of colorbreaks to create</param>
			/// <param name="LowColor">The color matching the low values of the color ramp</param>
			/// <param name="HighColor">The color matching the high values of the color ramp</param>
			/// <param name="isContinuous">If this is false, each break has one value.  If it is true, then each break is a range of colors.</param>
			virtual void CreateRamp(int numBreaks, Color ^LowColor, Color ^HighColor, bool isContinuous);

			/// <summary>
			/// Creates numBreaks that are randomply colored.
			/// </summary>
			/// <param name="numBreaks">The integer count of the number of breaks to create</param>
			virtual void CreateRandomBreaks(int numBreaks);

			/// <summary>
			/// Creates a saturation ramp.  The specified fromColor provides the saturation and lightness
			/// to use.  If isStepped is true, each break only has one color.  If it is false,
			/// then each break transitions smoothly from one color to the next.
			/// </summary>
			/// <param name="numBreaks">The integer number of breaks to included in the hue ramp.</param>
			/// <param name="fromColor">The color to provide the lightness and saturation for the ramp.</param>
			/// <param name="isContinuous">If this is false, each break has one value.  If it is true, then each break is a range of colors.</param>
			/// <param name="isAscending">If this is true, increasing values get increasing saturation</param>
			virtual void CreateSaturationRamp(int numBreaks, Color ^fromColor, bool isContinuous, bool isAscending);


			/// <summary>
			/// Clears any existing color breaks in the ColorBreaks list and divides the range from Minimum to Maximum
			/// int numBreaks equal breaks.  It then uses fromColor for the hue and saturation values, but then
			/// changes the lightness value in equal steps.
			/// </summary>
			/// <param name="numBreaks">The integer number of color breaks to create.</param>
			/// <param name="fromColor">The color to use for the hue and saturation.</param>
			/// <param name="isContinuous">If this is false, each break has one value.  If it is true, then each break is a range of colors.</param>
			/// <param name="isAscending">If this is true, increasing values get increasing brightness.</param>
			virtual void CreateShadingRamp(int numBreaks, Color ^fromColor, bool isContinuous, bool isAscending);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the ILegendItem to use as the parent for all of the color breaks.
			/// </summary>
			property ILegendItem ^Parent
			{
				virtual ILegendItem ^get() sealed;
				virtual void set(ILegendItem ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a list of colorbreaks
			/// </summary>
			[Category("Symbology"), TypeConverter(Forms::GeneralTypeConverter::typeid), Description("Gets or sets the list of colors or color ranges that should be applied to this raster.")]
			property IColorBreakList ^ColorBreaks
			{
				// This is overridden in subclasses, so _defaultColorbreaks is only used for the generic class.
				virtual IColorBreakList ^get();
				virtual void set(IColorBreakList ^value);
			}

			/// <summary>
			/// Setting this will clear the existing colorbreaks and re-create the values to match the setting.
			/// If a built in ColorScheme has not yet been set, this simply returns null.
			/// </summary>
			[Category("Symbology"), Description("Gets or sets the colorbreaks to a pre-configured color scheme.")]
			property ColorSchemes ColorScheme
			{
				virtual ColorSchemes get() sealed;
				virtual void set(ColorSchemes value) sealed;
			}

			/// <summary>
			/// If this is true, then the raster bitmap should be re-calculated.
			/// </summary>
			[Browsable(false)]
			property bool ColorSchemeHasChanged
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the number of zeros after the decimal for any new colorbreaks
			/// </summary>
			property int DecimalCount
			{
				virtual int get();
				virtual void set(int value);
			}

			/// <summary>
			/// Gets or sets the technique to use when controlling how bi-valued ranges distribute
			/// the color spread.  
			/// </summary>
			[Category("Symbology"), Description("Gets or sets the technique to use when controlling how bi-valued colorbreaks distribute the color spread.")]
			property GradientModels GradientModel
			{
				virtual GradientModels get();
				virtual void set(GradientModels value);
			}

			/// <summary>
			/// Gets whether or not this symbolizer has been altered since the last time a bitmap was created using this symbolizer.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool SymbologyHasChanged
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets the maximum double value for this color ramp builder.  This is either set in the constructor or else
			/// is overridden to be calculated from the underlying data format.
			/// </summary>
			[Category("Behavior"), Description("Gets the maximum double value for this color ramp builder.")]
			property double Maximum
			{
				virtual double get();
			}

			/// <summary>
			/// Gets the minimum double value for this color ramp builder.  This is either set in the constructor or else
			/// is overridden to be calculated from the underlying data format.
			/// </summary>
			[Category("Behavior"), Description("Gets the minimum double value for this color ramp builder.")]
			property double Minimum
			{
				virtual double get();
			}

			/// <summary>
			/// Gets or sets a float value from 0 to 1, where 1 is fully opaque while 0 is fully transparent
			/// </summary>
			[Category("Symbology"), Description("Gets or sets the factor required to change elevation into the same horizontal and vertical units.")]
			property float Opacity
			{
				virtual float get();
				virtual void set(float value);
			}

			/// <summary>
			/// Gets or sets the number format for new colorbreaks created by this object.
			/// Setting this will also update all the colorbreaks contained by this object.
			/// </summary>
			property NumberFormats ^NumberFormat
			{
				virtual NumberFormats ^get();
				virtual void set(NumberFormats ^value);
			}







			#pragma endregion

			#pragma region Event Handlers

		private:
			void _colorBreaks_ItemChanged(Object ^sender, EventArgs ^e);

			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// Fires the on color scheme changed event
			/// </summary>
		protected:
			virtual void OnColorSchemeChanged();

			/// <summary>
			/// Fires the SymbologyChanged event
			/// </summary>
			virtual void OnSymbologyChange();


			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Returns an integer that ranges from 0 to 255.  If value is larger than 255, the value will be equal to 255.
			/// If the value is smaller than 255, it will be equal to 255.
			/// </summary>
			/// <param name="value">A Double value to convert.</param>
			/// <returns>An integer ranging from 0 to 255</returns>
		private:
			static int ByteRange(double value);


			#pragma endregion

		};
	}
}
