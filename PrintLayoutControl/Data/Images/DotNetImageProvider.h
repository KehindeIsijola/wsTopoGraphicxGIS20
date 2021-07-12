#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class IImageData; } }
namespace TopoGraphicxGIS { namespace Data { ref class IDataSet; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/14/2008 8:46:23 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// DotNetImageProvider uses the standard image object to support basic image types through standard in-ram treatments.
		/// Images are not responsible for producing grid values that can be represented symbolically.
		/// </summary>
		public ref class DotNetImageProvider : IImageDataProvider
		{
			#pragma region Private Variables

		private:
			IProgressHandler ^_prog;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DotNetImageProvider
			/// </summary>
		public:
			DotNetImageProvider();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a new instance of an Image.
			/// </summary>
			/// <param name="filename">The string filename to use</param>
			/// <param name="width">The integer width in pixels</param>
			/// <param name="height">The integer height in pixels</param>
			/// <param name="inRam">Boolean, true if the entire contents should be stored in memory</param>
			/// <param name="progHandler">A Progress handler to use</param>
			/// <returns>A New IImageData object allowing access to the content of the image</returns>
			IImageData ^Create(String ^filename, int width, int height, bool inRam, IProgressHandler ^progHandler);

			/// <summary>
			/// Opens a new Image with the specified filename
			/// </summary>
			/// <param name="filename">The string file to open</param>
			/// <returns>An IImageData object</returns>
			IImageData ^Open(String ^filename);
			virtual IDataSet ^IDataProvider_Open(String ^filename) sealed = IDataProvider::Open;




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets a dialog read filter that lists each of the file type descriptions and file extensions, delimeted
			/// by the | symbol.  Each will appear in TopoGraphicxGIS's open file dialog filter, preceeded by the name provided
			/// on this object.
			/// </summary>
			property String ^DialogReadFilter
			{

				String ^get();
			}

			/// <summary>
			/// Gets a dialog filter that lists each of the file type descriptions and extensions for a Save File Dialog.
			/// Each will appear in TopoGraphicxGIS's open file dialog filter, preceeded by the name provided on this object.
			/// </summary>
			property String ^DialogWriteFilter
			{
				String ^get();
			}

			/// <summary>
			/// Gets a prefereably short name that identifies this data provider.  Example might be GDAL. 
			/// This will be prepended to each of the DialogReadFilter members from this plugin.
			/// </summary>
			property String ^Name
			{
				String ^get();
			}

			/// <summary>
			/// This provides a basic description of what your provider does.
			/// </summary>
			property String ^Description
			{
				String ^get();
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
