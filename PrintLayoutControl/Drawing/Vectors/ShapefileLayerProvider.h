#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/8/2008 11:25:56 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ShapefileLayerProvider
		/// </summary>
		public ref class ShapefileLayerProvider : VectorLayerProvider
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Not Implemented yet
			/// </summary>
			/// <param name="filename"></param>
			/// <param name="featureType"></param>
			/// <param name="inRam"></param>
			/// <param name="container"></param>
			/// <param name="progressHandler"></param>
			/// <returns></returns>
		public:
			IFeatureLayer ^CreateNew(String ^filename, FeatureTypes ^featureType, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);

			/// <summary>
			/// Opens a shapefile, but returns it as a FeatureLayer
			/// </summary>
			/// <param name="filename">The string filename</param>
			/// <param name="inRam">Boolean, if this is true it will attempt to open the entire layer in memory.</param>
			/// <param name="container">A container to hold this layer.</param>
			/// <param name="progressHandler">The progress handler that should receive status messages</param>
			/// <returns>An IFeatureLayer</returns>
			ILayer ^OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets a dialog read filter that lists each of the file type descriptions and file extensions, delimeted
			/// by the | symbol.  Each will appear in TopoGraphicxGIS's open file dialog filter, preceeded by the name provided
			/// on this object.
			/// </summary>
			property String ^DialogReadFilter
			{
				virtual String ^get();
			}

			/// <summary>
			/// Gets a dialog filter that lists each of the file type descriptions and extensions for a Save File Dialog.
			/// Each will appear in TopoGraphicxGIS's open file dialog filter, preceeded by the name provided on this object.
			/// </summary>
			property String ^DialogWriteFilter
			{
				virtual String ^get();
			}

			/// <summary>
			/// Gets a prefereably short name that identifies this data provider.  Example might be GDAL. 
			/// This will be prepended to each of the DialogReadFilter members from this plugin.
			/// </summary>
			property String ^Name
			{
				virtual String ^get();
			}

			/// <summary>
			/// This is a basic description that will fall next to your plugin in the Add Other Data dialog.
			/// This will only be shown if your plugin does not supply a DialogReadFilter.
			/// </summary>
			property String ^Description
			{
				virtual String ^get();
			}

			#pragma endregion










		};
	}
}
