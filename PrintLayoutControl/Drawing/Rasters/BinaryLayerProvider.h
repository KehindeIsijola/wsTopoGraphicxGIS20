#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IRasterLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/8/2008 10:52:42 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace System::Collections::Generic;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// BinaryLayerProvider
		/// </summary>
		public ref class BinaryLayerProvider : IRasterLayerProvider
		{
			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of a BinaryLayerProvider
			/// </summary>
		public:
			BinaryLayerProvider();


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a new BinaryRasterLayer
			/// </summary>
			/// <returns>IRasterLayer</returns>
			IRasterLayer ^Create(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options);


			/// <summary>
			/// Opens an existing raster and returns a layer containing it
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <param name="inRam">Opens in ram</param>
			/// <param name="container">A container to automatically add this layer to</param>
			/// <param name="progressHandler">Returns progress</param>
			/// <returns>An ILayer</returns>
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
