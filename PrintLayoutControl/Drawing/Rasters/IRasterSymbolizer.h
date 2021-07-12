#pragma once

#include "../ILegendItem.h"
#include "../EditorSettings.h"
#include "../Scheme.h"
#include "ShadedRelief.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class RasterEditorSettings; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizerOld; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IRasterLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IColorScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IShadedRelief; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2008 3:44:36 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IRasterSymbolizer
		/// </summary>
		public interface class IRasterSymbolizer : ILegendItem
		{
			#pragma region Events

			/// <summary>
			/// This event occurs after a new bitmap has been created to act as a texture.
			/// </summary>
			event EventHandler ^ColorSchemeUpdated;




			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Creates a bmp from the in-memory portion of the raster.
			/// </summary>
			/// <returns></returns>
			Bitmap ^CreateBitmap();

			/// <summary>
			/// Causes the raster to calculate a hillshade based on this symbolizer
			/// </summary>
			void CreateHillShade();

			/// <summary>
			/// Causes the raster to calculate a hillshade using the specified progress handler
			/// </summary>
			/// <param name="progressHandler">The progress handler to use</param>
			void CreateHillShade(IProgressHandler ^progressHandler);

			/// <summary>
			/// Gets the color for a specific row and column.  This does not include any hillshade information.
			/// </summary>
			/// <param name="value">The double value to find in the colorbreaks.</param>
			/// <returns>A System.Drawing.Color</returns>
			Color ^GetColor(double value);

			/// <summary>
			/// Creates a bitmap based on the specified RasterSymbolizer
			/// </summary>
			/// <param name="bitmap"> the bitmap to paint to</param>
			/// <param name="progressHandler">The progress handler</param>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			void PaintShadingToBitmap(Bitmap ^bitmap, IProgressHandler ^progressHandler);

			/// <summary>
			/// Sends a symbology updated event, which should cause the layer to be refreshed.
			/// </summary>
			void Refresh();

			/// <summary>
			/// Indicates that the bitmap has been updated and that the colorscheme is currently
			/// synchronized with the characteristics of this symbolizer.  This also fires the
			/// ColorSchemeChanged event.
			/// </summary>
			void Validate();



			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// If this value is true, whenever a texture is created, the vector layers are drawn onto the texture.
			/// </summary>
			property bool DrapeVectorLayers{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the editor settings class to help setup up the symbology controls appropriately.
			/// </summary>
			property RasterEditorSettings ^EditorSettings{RasterEditorSettings ^get(); void set(RasterEditorSettings ^value);}

			/// <summary>
			/// This is kept separate from extrusion to reduce confusion.  This is a conversion factor that will
			/// convert the units of elevation into the same units that the latitude and longitude are stored in.
			/// To convert feet to decimal degrees is around a factor of .00000274.  This is used only in the
			/// 3D-context and does not affect ShadedRelief.
			/// </summary>
			property float ElevationFactor{float get(); void set(float value);}

			/// <summary>
			/// A float value expression that modifies the "height" of the apparent shaded relief.  A value
			/// of 1 should show the mountains at their true elevations, presuming the ElevationFactor is 
			/// correct.  A value of 0 would be totally flat, while 2 would be twice the value.  This controls
			/// the 3D effects and has nothing to do with the creation of shaded releif on the texture.
			/// </summary>
			property float Extrusion{float get(); void set(float value);}



			/// <summary>
			/// Gets the calculated hillshade map, or re-calculates it if something has changed
			/// </summary>
			property array<array<float>^> ^HillShade{array<array<float>^> ^get(); void set(array<array<float>^> ^value);}

			/// <summary>
			/// Gets or sets the symbol characteristics for the border of this raster
			/// </summary>
			property IFeatureSymbolizerOld ^ImageOutline{IFeatureSymbolizerOld ^get(); void set(IFeatureSymbolizerOld ^value);}



			/// <summary>
			/// Gets or sets a boolean that determines whether to treat the values as if they are elevation
			/// in the 3-D context.  If this is true, then it will automatically use this grid for
			/// calculating elevation values.
			/// </summary>
			property bool IsElevation{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets whether or not this raster should render itself
			/// </summary>
			property bool IsVisible{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets whether or not htis raster should be anti-alliased
			/// </summary>
			property bool IsSmoothed{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets the color to use if the value of the cell corresponds to a No-Data value
			/// </summary>
			property Color ^NoDataColor{Color ^get(); void set(Color ^value);}



			/// <summary>
			/// Gets or sets a float value from 0 to 1, where 1 is fully opaque while 0 is fully transparent
			/// </summary>
			property float Opacity{float get(); void set(float value);}

			/// <summary>
			/// Gets or sets the raster that should provide elevation values, but only if "IsElevation" is false.
			/// </summary>
			property IRaster ^Raster{IRaster ^get(); void set(IRaster ^value);}


			/// <summary>
			/// This should be set to true if the elevation values have changed
			/// </summary>
			property bool MeshHasChanged{bool get(); void set(bool value);}


			/// <summary>
			/// Gets or sets the parent layer.  This is not always used, but can be useful for symbolic editing
			/// that may require a bitmap to be drawn with draped vector layers.
			/// </summary>
			property IRasterLayer ^ParentLayer{IRasterLayer ^get(); void set(IRasterLayer ^value);}


			/// <summary>
			/// Gets or sets the coloring scheme for the raster.
			/// </summary>
			property IColorScheme ^Scheme{IColorScheme ^get(); void set(IColorScheme ^value);}

			/// <summary>
			/// Gets or sets the characteristics of the shaded relief.  This only affects the coloring, 
			/// and will not control any 3-D properties.
			/// </summary>
			property IShadedRelief ^ShadedRelief{IShadedRelief ^get(); void set(IShadedRelief ^value);}

			/// <summary>
			/// This should be set to true if the texture needs to be reloaded from a file
			/// </summary>
			property bool ColorSchemeHasUpdated{bool get(); void set(bool value);}




			#pragma endregion



		};
	}
}
