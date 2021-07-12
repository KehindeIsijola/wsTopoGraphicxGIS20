#pragma once

#include "RasterDataTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IDataSet; } }
namespace TopoGraphicxGIS { namespace Data { ref class IRaster; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/21/2008 2:18:46 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// BinaryDataProvider
		/// </summary>
		public ref class BinaryRasterProvider : IRasterProvider
		{
			#pragma region Private Variables

		private:
			IProgressHandler ^_progressHandler;

			#pragma endregion

			#pragma region Constructors



			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// A Non-File based open.  If no DialogReadFilter is provided, TopoGraphicxGIS will call
			/// this method when this plugin is selected from the Add Other Data option in the
			/// file menu.
			/// </summary>
		public:
			virtual List<IDataSet^> ^Open();

			/// <summary>
			/// This open method is only called if this plugin has been given priority for one
			/// of the file extensions supported in the DialogReadFilter property supplied by
			/// this control.  Failing to provide a DialogReadFilter will result in this plugin
			/// being added to the list of DataProviders being supplied under the Add Other Data
			/// option in the file menu.
			/// </summary>
			/// <param name="filename">A string specifying the complete path and extension of the file to open.</param>
			/// <returns>An IDataSet to be added to the Map.  These can also be groups of datasets.</returns>
			virtual IRaster ^Open(String ^filename);
			virtual IDataSet ^IDataProvider_Open(String ^filename) sealed = IDataProvider::Open;


			/// <summary>
			/// This create new method implies that this provider has the priority for creating a new file.
			/// An instance of the dataset should be created and then returned.  By this time, the filename
			/// will already be checked to see if it exists, and deleted if the user wants to overwrite it.
			/// </summary>
			/// <param name="name">The string filename for the new instance</param>
			/// <param name="dataType">The data type to use for the raster</param>
			/// <param name="driverCode">The string short name of the driver for creating the raster</param>
			/// <param name="numBands">The number of bands to create in the raster</param>
			/// <param name="xSize">The number of columns in the raster</param>
			/// <param name="ySize">The number of rows in the raster</param>
			/// <param name="options">The options to be used.</param>
			/// <returns>An IRaster</returns>
			IRaster ^Create(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options);

			/// <summary>
			/// Reads a binary header to determine the appropriate data type
			/// </summary>
			static RasterDataTypes GetDataType(String ^filename);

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

			/// <summary>
			/// Gets or sets the control or method that should report on progress
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				IProgressHandler ^get();
				void set(IProgressHandler ^value);
			}

			#pragma endregion
		};
	}
}
