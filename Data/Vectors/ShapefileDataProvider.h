#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IFeatureSet; } }
namespace TopoGraphicxGIS { namespace Data { ref class IDataSet; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/21/2008 2:52:59 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::PluginInterfaces;

namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// ShapefileDataProvider
		/// </summary>
		public ref class ShapefileDataProvider : VectorProvider
		{

		private:
			IProgressHandler ^_progressHandler;

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ShapefileDataProvider
			/// </summary>
		public:
			ShapefileDataProvider();

			#pragma endregion



			#pragma region Methods

			/// <summary>
			/// This tests the specified file in order to determine what type of vector the file contains.
			/// This returns unspecified if the file format is not supported by this provider.
			/// </summary>
			/// <param name="filename">The string filename to test</param>
			/// <returns>A FeatureType clarifying what sort of features are stored on the data type.</returns>
			virtual FeatureTypes ^GetFeatureType(String ^filename);

			/// <summary>
			/// This open method is only called if this plugin has been given priority for one
			/// of the file extensions supported in the DialogReadFilter property supplied by
			/// this control.  Failing to provide a DialogReadFilter will result in this plugin
			/// being added to the list of DataProviders being supplied under the Add Other Data
			/// option in the file menu.
			/// </summary>
			/// <param name="filename">A string specifying the complete path and extension of the file to open.</param>
			/// <returns>A List of IDataSets to be added to the Map.  These can also be groups of datasets.</returns>
			virtual IFeatureSet ^Open(String ^filename);
			virtual IDataSet ^IDataProvider_Open(String ^filename) sealed = IDataProvider::Open;

			/// <summary>
			/// This create new method implies that this provider has the priority for creating a new file.
			/// An instance of the dataset should be created and then returned.  By this time, the filename
			/// will already be checked to see if it exists, and deleted if the user wants to overwrite it.
			/// </summary>
			/// <param name="filename">The string filename for the new instance</param>
			/// <param name="featureType">Point, Line, Polygon etc.  Sometimes this will be specified, sometimes it will be "Unspecified"</param>
			/// <param name="inRam">Boolean, true if the dataset should attempt to store data entirely in ram</param>
			/// <param name="progressHandler">An IProgressHandler for status messages.</param>
			/// <returns>An IRaster</returns>
			virtual IFeatureSet ^CreateNew(String ^filename, FeatureTypes ^featureType, bool inRam, IProgressHandler ^progressHandler);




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
			/// Gets or sets the progress handler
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
