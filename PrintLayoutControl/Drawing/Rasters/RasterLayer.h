#pragma once

#include "../Layer.h"
#include "IRasterLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IRasterSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2008 3:42:21 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::IO;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Drawing;
using namespace System::Linq;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Projections;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// A raster layer describes using a single raster, and the primary application will be using this as a texture.
		/// </summary>
		public ref class RasterLayer : Layer, IRasterLayer
		{




			#pragma region Private Variables



		private:
			IRasterSymbolizer ^_symbolizer;

			String ^_legendText;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Opens the specified filename using the layer manager.
			/// </summary>
			/// <param name="filename"></param>
		public:
			virtual ~RasterLayer()
			{
				this->DisposeObject(true);
			}

		private protected:
			!RasterLayer()
			{
				this->DisposeObject(false);
			}

		public:
			RasterLayer(String ^filename);

			/// <summary>
			/// Opens the specified filename and automatically creates a raster that can be used by this raster layer.
			/// </summary>
			/// <param name="filename">The string filename to use in order to open the file</param>
			/// <param name="inProgressHandler">The progress handler to show progress messages</param>
			RasterLayer(String ^filename, IProgressHandler ^inProgressHandler);

			/// <summary>
			/// Opens the specified filename and automatically creates a raster that can be used by this raster layer.
			/// </summary>
			/// <param name="filename">The string filename to use in order to open the file</param>
			/// <param name="container">The IContainer like a Layers List to contain this item.</param>
			/// <param name="inProgressHandler">The progress handler to show progress messages</param>
			RasterLayer(String ^filename, IProgressHandler ^inProgressHandler, ICollection<ILayer^> ^container);

			/// <summary>
			/// Creates a new raster layer using the progress handler defined on the DefaultLayerManager
			/// </summary>
			/// <param name="raster">The raster to create this layer for</param>
			RasterLayer(IRaster ^raster);

			/// <summary>
			/// Creates a new Raster Layer
			/// </summary>
			/// <param name="raster">The raster data to use</param>
			/// <param name="container">The IContainer that is being used</param>
			/// <param name="inProgressHandler">The IProgressHandler for progress messages</param>
			RasterLayer(IRaster ^raster, IProgressHandler ^inProgressHandler, ICollection<ILayer^> ^container);

			/// <summary>
			/// Creates a new instance of RasterLayer
			/// </summary>
			/// <param name="raster">The Raster</param>
			/// <param name="inProgressHandler">The Progress handler for any status updates</param>
			RasterLayer(IRaster ^raster, IProgressHandler ^inProgressHandler);


		private:
			void Configure(IRaster ^raster);


			#pragma endregion

			#pragma region Methods







			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);


			/// <summary>
			/// Creates a bmp texture and saves it to the same filename as the raster, but with a bmp ending.
			/// This also generates a bpw world file for the texture.
			/// </summary>
		public:
			virtual void WriteBitmap() sealed;

			/// <summary>
			/// Creates a bmp texture and saves it to the same filename as the raster but with a bmp ending.
			/// This also generates a bpw world file for the texture.
			/// </summary>
			/// <param name="progressHandler">An implementation of IProgressHandler to recieve status messages</param>
			virtual void WriteBitmap(IProgressHandler ^progressHandler) sealed;

			/// <summary>
			///  Creates a bmp texture and saves it to the specified filename.  The filename should end in bmp.
			///  This also generates a bpw world file for the texture.
			/// </summary>
			/// <param name="filename">The string filename to write to</param>
			virtual void WriteBitmap(String ^filename) sealed;

			/// <summary>
			/// Creates a bmp texture and saves it to the specified filename.  The filename should end in bmp.
			/// This also generates a bpw world file for the texture.
			/// </summary>
			/// <param name="filename">The string filename to write to</param>
			/// <param name="progressHandler">The progress handler for creating a new bitmap.</param>
			/// <exception cref="TopoGraphicxGIS.Main.FileCantBeDeletedException">The file could not be deleted because it is in use by another application.</exception>
			virtual void WriteBitmap(String ^filename, IProgressHandler ^progressHandler) sealed;


			/// <summary>
			/// Handles the situation for exporting the layer as a new source.
			/// </summary>
		protected:
			virtual void OnExportData() override;



			#pragma endregion

			#pragma region properties

			/// <summary>
			/// Gets or sets the boundaries of the raster.
			/// </summary>
		public:
			[Category("Bounds"), Description("Shows more detail about the geographic position of the raster."), Editor(Forms::PropertyGridEditor::typeid, System::Drawing::Design::UITypeEditor::typeid), TypeConverter(Forms::GeneralTypeConverter::typeid)]
			property IRasterBounds ^Bounds
			{
				virtual IRasterBounds ^get();
				virtual void set(IRasterBounds ^value);

			}

			/// <summary>
			/// Gets the geographic height of the cells for this raster (North-South)
			/// </summary>
			[Category("Raster Properties"), Description("The geographic width of each cell in this raster.")]
			property double CellHeight
			{
				virtual double get();
			}


			/// <summary>
			/// Gets the geographic width of the cells for this raster (East-West)
			/// </summary>
			[Category("Raster Properties"), Description("The geographic width of each cell in this raster.")]
			property double CellWidth
			{
				virtual double get();
			}

			/// <summary>
			/// Gets or sets whether this should appear as checked in the legend.  This is also how the
			/// layer will
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property bool Checked
			{
				virtual bool get() override;
				virtual void set(bool value) override;
			}

			/// <summary>
			/// Gets the data type of the values in this raster.
			/// </summary>
			[Category("Raster Properties"), Description("The numeric data type of the values in this raster.")]
			property Type ^DataType
			{
				virtual Type ^get() sealed;
			}





			/// <summary>
			/// Gets the eastern boundary of this raster.
			/// </summary>
			[Category("Bounds"), Description("The East boundary of this raster.")]
			property double East
			{
				virtual double get();
			}



			/// <summary>
			/// This is a conversion factor that is required in order to convert the elevation units into the same units as the geospatial projection for the latitude and logitude values of the grid.
			/// </summary>
			[DisplayName("Elevation Factor"), Category("Symbology"), Description("This is a conversion factor that is required in order to convert the elevation units into the same units as the geospatial projection for the latitude and logitude values of the grid.")]
			property float ElevationFactor
			{
				virtual float get();
				virtual void set(float value);
			}

			/// <summary>
			/// Obtains an envelope
			/// </summary>
			/// <returns></returns>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() override;
			}

			/// <summary>
			/// Gets the exageration beyond normal elevation values.  A value of 1 is normal elevation, a vlaue of 0 would be flat,
			/// while a value of 2 would be twice the normal elevation.  This applies to the three-dimensional rendering and is
			/// not related to the shaded relief pattern created by the texture.
			/// </summary>
			[DisplayName("Extrusion"), Category("Symbology"), Description("the exageration beyond normal elevation values.  A value of 1 is normal elevation, a vlaue of 0 would be flat, while a value of 2 would be twice the normal elevation.  This applies to the three-dimensional rendering and is not related to the shaded relief pattern created by the texture.")]
			property float Extrusion
			{
				virtual float get();
				virtual void set(float value);
			}



			/// <summary>
			/// Gets the filename where this raster is saved.
			/// </summary>
			[Category("Raster Properties"), Description("The filename of this raster.")]
			property String ^Filename
			{
				virtual String ^get();
			}



			/// <summary>
			/// If this is false, then the drawing function will not render anything.
			/// Warning!  This will also prevent any execution of calculations that take place
			/// as part of the drawing methods and will also abort the drawing methods of any
			/// sub-members to this IRenderable.
			/// </summary>
			[Category("Symbology"), DisplayName("Visible"), Description("Controls whether or not this layer will be drawn.")]
			property bool IsVisible
			{
				virtual bool get() override;
				virtual void set(bool value) override;
			}

			/// <summary>
			/// Gets or sets the complete list of legend items contained within this legend item
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property IEnumerable<ILegendItem^> ^LegendItems
			{
				virtual IEnumerable<ILegendItem^> ^get() override;
			}




			/// <summary>
			/// The text that will appear in the legend 
			/// </summary>
			[Category("Appearance"), DisplayName("Caption"), Description(" The text that will appear in the legend")]
			property String ^LegendText
			{
				virtual String ^get() override;
				virtual void set(String ^value) override;
			}


			/// <summary>
			/// Gets the maximum value of this raster.  If this is an elevation raster, this is also the top.
			/// </summary>
			[Category("Raster Properties"), Description("The maximum value of this raster.  If this is an elevation raster, this is also the top.")]
			property double Maximum
			{
				virtual double get();
			}

			/// <summary>
			/// Gets the minimum value of this raster.  If this is an elevation raster, this is also the bottom.
			/// </summary>
			[Category("Raster Properties"), Description("The minimum value of this raster.  If this is an elevation raster, this is also the bottom.")]
			property double Minimum
			{
				virtual double get();
			}

			/// <summary>
			/// Gets the value that is used when no actual data exists for the specified location.
			/// </summary>
			[Category("Raster Properties"), Description("The value that is used when no actual data exists for the specified location.")]
			property double NoDataValue
			{
				virtual double get();
			}

			/// <summary>
			/// Gets the northern boundary of this raster.
			/// </summary>
			[Category("Bounds"), Description("The North boundary of this raster.")]
			property double North
			{
				virtual double get();
			}



			/// <summary>
			/// Gets the number of bands in this raster.
			/// </summary>
			[DisplayName("Number of Bands"), Category("Raster Properties"), Description("Gets the number of bands in this raster.")]
			property int NumBands
			{
				virtual int get();
			}
			/// <summary>
			/// Gets the number of columns in this raster.
			/// </summary>
			[DisplayName("Number of Columns"), Category("Raster Properties"), Description("Gets the number of columns in this raster.")]
			property int NumColumns
			{
				virtual int get();
			}
			/// <summary>
			/// Gets the number of rows in this raster.
			/// </summary>
			[DisplayName("Number of Rows"), Category("Raster Properties"), Description("Gets the number of rows in this raster.")]
			property int NumRows
			{
				virtual int get();
			}

			/// <summary>
			/// Gets the geographic projection that this raster is using.
			/// </summary>
			[Category("Raster Properties"), Description("The geographic projection that this raster is using.")]
			property ProjectionInfo ^Projection
			{
				virtual ProjectionInfo ^get();
			}


			/// <summary>
			/// Gets or sets the underlying dataset
			/// </summary>
			[Category("Data"), DisplayName("Raster Properties"), TypeConverter(Forms::GeneralTypeConverter::typeid), Editor(Forms::PropertyGridEditor::typeid, System::Drawing::Design::UITypeEditor::typeid), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden), Description("This gives access to more comprehensive information about the underlying data."), ShallowCopy]
			property IRaster ^DataSet
			{
				virtual IRaster ^get() sealed new;
				virtual void set(IRaster ^value) sealed new;
			}



			/// <summary>
			/// Gets or sets the collection of symbolzier properties to use for this raster.
			/// </summary>
			[Category("Symbology"), DisplayName("Color Scheme"), Editor(Forms::RasterColorSchemeEditor::typeid, System::Drawing::Design::UITypeEditor::typeid), TypeConverter(Forms::GeneralTypeConverter::typeid), ShallowCopy]
			property IRasterSymbolizer ^Symbolizer
			{
				virtual IRasterSymbolizer ^get() sealed;
				virtual void set(IRasterSymbolizer ^value) sealed;
			}



			/// <summary>
			/// Gets the southern boundary of this raster.
			/// </summary>
			[Category("Bounds"), Description("The South boundary of this raster.")]
			property double South
			{
				virtual double get();
			}


			/// <summary>
			/// Gets the western boundary of this raster.
			/// </summary>
			[Category("Bounds"), Description("The West boundary of this raster.")]
			property double West
			{
				virtual double get();
			}

			#pragma endregion



			#pragma region Event Handlers

		private:
			void _symbolizer_SymbologyUpdated(Object ^sender, EventArgs ^e);

			#pragma endregion

		};
	}
}
