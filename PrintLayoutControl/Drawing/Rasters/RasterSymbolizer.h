#pragma once

#include "../LegendItem.h"
#include "IRasterSymbolizer.h"
#include "../EditorSettings.h"
#include "ShadedRelief.h"
#include "../Scheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizerOld; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IShadedRelief; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IRasterLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IColorScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class RasterEditorSettings; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created February 2008
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// RasterSymbolizer
		/// </summary>
		public ref class RasterSymbolizer : LegendItem, IRasterSymbolizer
		{
			#pragma region Events

			/// <summary>
			/// This event occurs after a new bitmap has been created to act as a texture.
			/// </summary>
		public:
			virtual event EventHandler ^ColorSchemeUpdated;

			/// <summary>
			/// Occurs when the symbology has been changed
			/// </summary>
			event EventHandler ^SymbologyChanged;

			/// <summary>
			/// Occurs if any of the properties that would contribute to bitmap construction have changed
			/// </summary>
			event EventHandler ^ColorSchemeChanged;



			#pragma endregion


			#pragma region Private Variables

		private:
			float _elevationFactor = 0;
			float _extrusion = 0;
			bool _isSmoothed = false;
			array<array<float>^> ^_hillshade;
			IFeatureSymbolizerOld ^_imageOutline;

			bool _isElevation = false;
			bool _isVisible = true;
			Color ^_noDataColor;
			bool _meshHasChanged = false;
			IRaster ^_raster;

			IShadedRelief ^_shadedRelief;
			bool _drapeVectorLayers = false;
			bool _colorSchemeHasUpdated = false;
			IRasterLayer ^_parentLayer;
			IColorScheme ^_scheme;
			float _opacity = 0;
			bool _colorSchemeHasChanged = false;
			bool _symbologyHasChanged = false;

			/// <summary>
			/// This should be set to true if the texture needs to be reloaded from a file
			/// </summary>
		public:
			property bool ColorSchemeHasUpdated
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}


			/// <summary>
			/// This should be set to true if the elevation values have changed
			/// </summary>
			property bool MeshHasChanged
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the raster symbolizer
			/// </summary>
			/// <param name="layer">The parent item</param>
			RasterSymbolizer(IRasterLayer ^layer);

			/// <summary>
			/// Creates a new instance of Raste
			/// </summary>
			RasterSymbolizer();


		private:
			void Configure();

			#pragma endregion

			#pragma region Methods




			/// <summary>
			/// Causes the raster to calculate a hillshade based on this symbolizer
			/// </summary>
		public:
			virtual void CreateHillShade() sealed;

			/// <summary>
			/// Causes the raster to calculate a hillshade using the specified progress handler
			/// </summary>
			/// <param name="progressHandler">The progress handler to use</param>
			virtual void CreateHillShade(IProgressHandler ^progressHandler) sealed;




			/// <summary>
			/// Creates a bmp from the in-memory portion of the raster.  This will be stored as a 
			/// filename with the same name as the current raster, but ends in bmp.
			/// </summary>
			/// <returns></returns>
			virtual Bitmap ^CreateBitmap() sealed;

			/// <summary>
			/// Gets the color information for a specific value.  This does not include any hillshade information.
			/// </summary>
			/// <param name="value">Specifies the value to obtain a color for.</param>
			/// <returns>A System.Drawing.Color</returns>
			virtual Color ^GetColor(double value);

			/// <summary>
			/// Sends a symbology updated event, which should cause the layer to be refreshed.
			/// </summary>
			virtual void Refresh() sealed;

			/// <summary>
			/// Creates a bitmap based on the specified RasterSymbolizer
			/// </summary>
			/// <param name="bitmap"> the bitmap to paint to</param>
			/// <param name="progressHandler">The progress handler</param>
			/// <exception cref="TopoGraphicxGIS.Main.NullLogException">rasterSymbolizer cannot be null</exception>
			virtual void PaintShadingToBitmap(Bitmap ^bitmap, IProgressHandler ^progressHandler) sealed;

			/// <summary>
			/// Indicates that the bitmap has been updated and that the colorscheme is currently
			/// synchronized with the characteristics of this symbolizer.  This also fires the
			/// ColorSchemeChanged event.
			/// </summary>
			virtual void Validate() sealed;




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean that indicates if the color has changed.
			/// </summary>
			property bool ColorSchemeHasChanged
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// If this value is true, whenever a texture is created, the vector layers are drawn onto the texture.
			/// </summary>
			property bool DrapeVectorLayers
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the editor settings class to help setup up the symbology controls appropriately.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property RasterEditorSettings ^EditorSettings
			{
				virtual RasterEditorSettings ^get() sealed new;
				virtual void set(RasterEditorSettings ^value) sealed new;
			}

			/// <summary>
			/// This is kept separate from extrusion to reduce confusion.  This is a conversion factor that will
			/// convert the units of elevation into the same units that the latitude and longitude are stored in.
			/// To convert feet to decimal degrees is around a factor of .00000274.  This is used only in the
			/// 3D-context and does not affect ShadedRelief.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the factor required to change elevation into the same horizontal and vertical units.")]
			property float ElevationFactor
			{
				virtual float get();
				virtual void set(float value);
			}


			/// <summary>
			/// A float value expression that modifies the "height" of the apparent shaded relief.  A value
			/// of 1 should show the mountains at their true elevations, presuming the ElevationFactor is 
			/// correct.  A value of 0 would be totally flat, while 2 would be twice the value.  This controls
			/// the 3D effects and has nothing to do with the creation of shaded releif on the texture.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the exageration of the natural elevation values.")]
			property float Extrusion
			{
				virtual float get();
				virtual void set(float value);
			}



			/// <summary>
			/// Gets the calculated hillshade map, or re-calculates it if something has changed
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property array<array<float>^> ^HillShade
			{
				virtual array<array<float>^> ^get() sealed;
				virtual void set(array<array<float>^> ^value) sealed;
			}



			/// <summary>
			/// Gets or sets the symbol characteristics for the border of this raster
			/// </summary>
			[Category("Symbology"), TypeConverter(FeatureSymbolizerOld::typeid), Description("Gets or sets the characteristics that control the features of the border around this raster.")]
			property IFeatureSymbolizerOld ^ImageOutline
			{
				virtual IFeatureSymbolizerOld ^get();
				virtual void set(IFeatureSymbolizerOld ^value);
			}




			/// <summary>
			/// Gets or sets a boolean that determines whether to treat the values as if they are elevation
			/// in the 3-D context.  If this is true, then it will automatically use this grid for
			/// calculating elevation values.  This does not affect ShadedRelief texture creation.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets whether this raster is an elevation raster and should use itself as the source for elevations.")]
			property bool IsElevation
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or sets whether or not this raster should render itself
			/// </summary>
			[Category("Behavior"), Description("Gets or sets whether this raster should render itself")]
			property bool IsVisible
			{
				virtual bool get();
				virtual void set(bool value);
			}




			/// <summary>
			/// Gets or sets the color to use if the value of the cell corresponds to a No-Data value
			/// </summary>
			[Category("Symbology"), Description("Gets or sets the color to use if the value of the cell corresponds to a No-Data value.")]
			property Color ^NoDataColor
			{
				virtual Color ^get() sealed;
				virtual void set(Color ^value) sealed;
			}






			/// <summary>
			/// Gets or sets the raster that should provide elevation values, but only if "IsElevation" is false.
			/// </summary>
			[ReadOnly(true), DisplayName("Elevation Raster"), Description("The raster object to use as an Elevation Grid"), ShallowCopy]
			property IRaster ^Raster
			{
				virtual IRaster ^get();
				virtual void set(IRaster ^value);
			}

			/// <summary>
			/// Gets or sets the parent layer.  This is not always used, but can be useful for symbolic editing
			/// that may require a bitmap to be drawn with draped vector layers.
			/// </summary>
			[ShallowCopy]
			property IRasterLayer ^ParentLayer
			{
				virtual IRasterLayer ^get() sealed;
				virtual void set(IRasterLayer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a float value from 0 to 1, where 1 is fully opaque while 0 is fully transparent
			/// </summary>
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}


			/// <summary>
			/// Gets or sets the characteristics of the shaded relief.  This is specifically used
			/// to control HillShade characteristics of the BitMap texture creation.
			/// </summary>
			[Category("Symbology"), Description("Gets or sets the set of characteristics that control the HillShade characteristics for the visual texture.")]
			property IShadedRelief ^ShadedRelief
			{
				virtual IShadedRelief ^get();
				virtual void set(IShadedRelief ^value);
			}

			/// <summary>
			/// Gets or sets whether or not htis raster should be anti-alliased
			/// </summary>
			property bool IsSmoothed
			{
				virtual bool get();
				virtual void set(bool value);
			}

			/// <summary>
			/// Gets or sets the raster coloring scheme.
			/// </summary>
			property IColorScheme ^Scheme
			{
				virtual IColorScheme ^get() sealed;
				virtual void set(IColorScheme ^value) sealed;
			}

			#pragma endregion

			#pragma region Protected Methods


			/// <summary>
			/// Fires the SymbologyUpdated event, which should happen after symbology choices are finalized,
			/// a new texture has been created and we are ready for an update.
			/// </summary>
		protected:
			virtual void OnColorSchemeUpdated();

			/// <summary>
			/// Fires the on color scheme changed event
			/// </summary>
			virtual void OnColorSchemeChanged();

			/// <summary>
			/// Fires the SymbologyChanged event
			/// </summary>
			virtual void OnSymbologyChange();

			#pragma endregion



		};
	}
}
