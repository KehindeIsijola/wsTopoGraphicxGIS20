#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.PluginInterfaces.dll Alpha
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
// The Original Code is from TopoGraphicxGIS.PluginInterfaces.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in February 2008
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// IDataProvider is what you implement to expand the data handling methods of TopoGraphicxGIS
		/// </summary>
		public interface class IDataProvider
		{


			#pragma region Methods



			/// <summary>
			/// This open method is only called if this plugin has been given priority for one
			/// of the file extensions supported in the DialogReadFilter property supplied by
			/// this control.  Failing to provide a DialogReadFilter will result in this plugin
			/// being added to the list of DataProviders being supplied under the Add Other Data
			/// option in the file menu.
			/// </summary>
			/// <param name="name">A string specifying the complete path and extension of the file to open.</param>
			/// <returns>A List of IDataSets to be added to the Map.  These can also be groups of datasets.</returns>
			IDataSet ^Open(String ^name);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets a dialog read filter that lists each of the file type descriptions and file extensions, delimeted
			/// by the | symbol.  Each will appear in TopoGraphicxGIS's open file dialog filter, preceeded by the name provided
			/// on this object.
			/// </summary>
			property String ^DialogReadFilter{String ^get();}

			/// <summary>
			/// Gets a dialog filter that lists each of the file type descriptions and extensions for a Save File Dialog.
			/// Each will appear in TopoGraphicxGIS's open file dialog filter, preceeded by the name provided on this object.
			/// In addition, the same extension mapping will be used in order to pair a string driver code to the
			/// extension.
			/// </summary>
			property String ^DialogWriteFilter{String ^get();}

			/// <summary>
			/// Gets a prefereably short name that identifies this data provider.  Example might be GDAL. 
			/// This will be prepended to each of the DialogReadFilter members from this plugin.
			/// </summary>
			property String ^Name{String ^get();}

			/// <summary>
			/// Gets or sets the progess handler to use.
			/// </summary>
			property IProgressHandler ^ProgressHandler{IProgressHandler ^get(); void set(IProgressHandler ^value);}

			/// <summary>
			/// This provides a basic description of what your provider does.
			/// </summary>
			property String ^Description{String ^get();}

			#pragma endregion



		};
	}
}
