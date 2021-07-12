#pragma once

#include "IDataManager.h"
#include "DataFormats.h"
#include "/TopoGraphicxGIS20/PluginInterfaces/IDataProvider.h"
#include "/TopoGraphicxGIS20/Data/Vectors/FeatureSet.h"
#include "/TopoGraphicxGIS20/Data/Vectors/ShapefileDataProvider.h"
#include "/TopoGraphicxGIS20/Data/Rasters/BinaryRasterProvider.h"
#include "/TopoGraphicxGIS20/Data/Images/DotNetImageProvider.h"


//C# TO C++ CONVERTER NOTE: Forward class declarations:
//namespace TopoGraphicxGIS { namespace Components { ref class IDataManager; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/21/2008 9:28:29 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::IO;
using namespace System::Reflection;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::PluginInterfaces;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// This can be used as a component to work as a DataManager.  This also provides the
		/// very important DefaultDataManager property, which is where the developer controls
		/// what DataManager should be used for their project.
		/// </summary>
		public ref class DataManager : IDataManager
		{
			#pragma region Private Variables

			// If this doesn't exist, a new one is created when you "get" this data manager.
		private:
			static IDataManager ^_defaultDataManager;
			IContainer ^components; //Required designer variable.
			List<IDataProvider^> ^_dataProviders;

			String ^_dialogReadFilter;
			String ^_rasterReadFilter;
			String ^_vectorReadFilter;
			String ^_imageReadFilter;

			String ^_dialogWriteFilter;
			String ^_rasterWriteFilter;
			String ^_vectorWriteFilter;
			String ^_imageWriteFilter;
			bool _defaultDirectoryAdded = false;

			IProgressHandler ^_progressHandler;

			Dictionary<String^, IDataProvider^> ^_preferredProviders;

			List<String^> ^_dataProviderDirectories;

			bool _loadInRam = true;

			/// <summary>
			/// Gets the componetns for this manager
			/// </summary>
		public:
			property IContainer ^Components
			{
				IContainer ^get();
			}

			/// <summary>
			/// Gets or sets the implemenation of IDataManager for the project to use when
			/// accessing data.  This is THE place where the DataManager can be replaced
			/// by a different data manager.  If you add this data manager to your
			/// project, this will automatically set itself as the DefaultDataManager.
			/// However, since each DM will do this, you may have to control this manually
			/// if you add more than one DataManager to the project in order to set the
			/// one that will be chosen.
			/// </summary>
			static property IDataManager ^DefaultDataManager
			{
				IDataManager ^get();
				void set(IDataManager ^value);
			}

			/// <summary>
			/// Gets a boolean indicating whether or not the default directory has been added
			/// </summary>
			property bool DefaultDirectoryAdded
			{
				bool get();
			}
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the DataManager class.  A data manager is more or less
			/// just a list of data providers to use.  The very important 
			/// DataManager.DefaultDataManager property controls which DataManager will be used
			/// to load data.  By default, each DataManager sets itself as the default in its
			/// constructor.
			/// </summary>
			DataManager();

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Loads the "Plugins" directory
			/// </summary>
		public:
			void LoadDefaultDirectories();

			/// <summary>
			/// Creates a new class of vector that matches the given filename.
			/// </summary>
			/// <param name="filename">The string filename from which to create a vector.</param>
			/// <param name="featureType">Specifies the type of feature for this vector file</param>
			/// <returns>An IFeatureSet that allows working with the dataset.</returns>
			virtual IFeatureSet ^CreateVector(String ^filename, FeatureTypes ^featureType) sealed;

			/// <summary>
			/// Creates a new class of vector that matches the given filename.
			/// </summary>
			/// <param name="filename">The string filename from which to create a vector.</param>
			/// <param name="featureType">Specifies the type of feature for this vector file</param>
			/// <param name="progHandler">Overrides the default progress handler with the specified progress handler</param>
			/// <returns>An IFeatureSet that allows working with the dataset.</returns>
			virtual IFeatureSet ^CreateVector(String ^filename, FeatureTypes ^featureType, IProgressHandler ^progHandler) sealed;


			/// <summary>
			/// Checks a dialog filter and returns a list of just the extensions.
			/// </summary>
			/// <param name="DialogFilter">The Dialog Filter to read extensions from</param>
			/// <returns>A list of extensions</returns>
			virtual List<String^> ^GetSupportedExtensions(String ^DialogFilter);

			/// <summary>
			/// This can help determine what kind of file format a file is, without actually opening the file.
			/// </summary>
			/// <param name="filename"></param>
			/// <returns></returns>
			virtual DataFormats GetFileFormat(String ^filename);

			/// <summary>
			/// Instead of opening the specified file, this simply determines the correct 
			/// provider, and requests that the provider check the feature type for vector
			/// formats.
			/// </summary>
			/// <param name="filename"></param>
			/// <returns></returns>
			virtual FeatureTypes ^GetFeatureType(String ^filename);

			/// <summary>
			/// This opens a file, but populates the dialog filter with only raster formats.
			/// </summary>
			/// <returns>An IRaster with the data from the file specified in an open file dialog</returns>
			virtual IRaster ^OpenRaster();

			/// <summary>
			/// Opens the specified filename, returning an IRaster.  This will return null if a manager 
			/// either returns the wrong data format.
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <returns>An IRaster loaded from the specified file.</returns>
			virtual IRaster ^OpenRaster(String ^filename);

			/// <summary>
			/// Opens the specified filename, returning an IRaster.  This will return null if a manager 
			/// either returns the wrong data format.
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <param name="inRam">boolean, true if this should be loaded into ram</param>
			/// <param name="prog">a progress interface</param>
			/// <returns>An IRaster loaded from the specified file</returns>
			virtual IRaster ^OpenRaster(String ^filename, bool inRam, IProgressHandler ^prog);

			/// <summary>
			/// Opens a specified file as an IFeatureSet
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <param name="inRam">boolean, true if this should be loaded into ram</param>
			/// <param name="prog">a progress interface</param>
			/// <returns>An IFeatureSet loaded from the specified file</returns>
			virtual IFeatureSet ^OpenVector(String ^filename, bool inRam, IProgressHandler ^prog);


			/// <summary>
			/// This opens a file, but populates the dialog filter with only raster formats.
			/// </summary>
			/// <returns>An IFeatureSet with the data from the file specified in a dialog</returns>
			virtual IFeatureSet ^OpenVector();


			/// <summary>
			/// This opens a file, but populates the dialog filter with only raster formats.
			/// </summary>
			/// <returns>for now an IDataSet</returns>
			virtual IImageData ^OpenImage();

			/// <summary>
			/// Opens the file as an Image and returns an IImageData object for interacting with the file.
			/// </summary>
			/// <param name="filename">The string filename</param>
			/// <returns>An IImageData object</returns>
			virtual IImageData ^OpenImage(String ^filename);

			/// <summary>
			/// Opens the file as an Image and returns an IImageData object
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <param name="progressHandler">The progressHandler to receive progress updates</param>
			/// <returns>An IImageData</returns>
			virtual IImageData ^OpenImage(String ^filename, IProgressHandler ^progressHandler);


			/// <summary>
			/// This launches an open file dialog and attempts to load the specified file.
			/// </summary>
			virtual IDataSet ^OpenFile();

			/// <summary>
			/// This launches an open file dialog that allows loading of several files at once 
			/// and returns the datasets in a list.
			/// </summary>
			/// <returns>A list of all the files that were opened</returns>
			virtual List<IDataSet^> ^OpenFiles();


			/// <summary>
			/// Attempts to call the open filename method for any IDataProvider plugin
			/// that matches the extension on the string.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			virtual IDataSet ^OpenFile(String ^filename);

			/// <summary>
			/// Attempts to call the open filename method for any IDataProvider plugin
			/// that matches the extension on the string.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="inRam">A boolean value that if true will attempt to force a load of the data into memory.  This value overrides the property on this DataManager.</param>
			virtual IDataSet ^OpenFile(String ^filename, bool inRam);


			/// <summary>
			/// Attempts to call the open filename method for any IDataProvider plugin
			/// that matches the extension on the string.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="inRam">A boolean value that if true will attempt to force a load of the data into memory.  This value overrides the property on this DataManager.</param>
			/// <param name="progressHandler">Specifies the progressHandler to receive progress messages.  This value overrides the property on this DataManager.</param>
			virtual IDataSet ^OpenFile(String ^filename, bool inRam, IProgressHandler ^progressHandler);

			/// <summary>
			/// Creates a new image using an appropriate data provider
			/// </summary>
			/// <param name="filename">The string filename to open an image for</param>
			/// <param name="width">The integer width in pixels</param>
			/// <param name="height">The integer height in pixels</param>
			/// <returns>An IImageData interface allowing access to image data</returns>
			virtual IImageData ^CreateImage(String ^filename, int width, int height);


			/// <summary>
			/// Creates a new image using an appropriate data provider
			/// </summary>
			/// <param name="filename">The string filename to open an image for</param>
			/// <param name="width">The integer width in pixels</param>
			/// <param name="height">The integer height in pixels</param>
			/// <param name="inRam">Boolean, true if the entire file should be created in memory</param>
			/// <returns>An IImageData interface allowing access to image data</returns>
			virtual IImageData ^CreateImage(String ^filename, int width, int height, bool inRam);

			/// <summary>
			/// Creates a new image using an appropriate data provider
			/// </summary>
			/// <param name="filename">The string filename to open an image for</param>
			/// <param name="width">The integer width in pixels</param>
			/// <param name="height">The integer height in pixels</param>
			/// <param name="inRam">Boolean, true if the entire file should be created in memory</param>
			/// <param name="progHandler">A Progress handler</param>
			/// <returns>An IImageData interface allowing access to image data</returns>
			virtual IImageData ^CreateImage(String ^filename, int width, int height, bool inRam, IProgressHandler ^progHandler);



			/// <summary>
			/// Creates a new raster using the specified raster provider and the Data Manager's Progress Handler,
			/// as well as its LoadInRam property.
			/// </summary>
			/// <param name="name">The filename of the new file to create.</param>
			/// <param name="driverCode">The string code identifying the driver to use to create the raster.  If no code is specified
			/// the manager will attempt to match the extension with a code specified in the Dialog write filter.</param>
			/// <param name="xSize">The number of columns in the raster</param>
			/// <param name="ySize">The number of rows in the raster</param>
			/// <param name="numBands">The number of bands in the raster</param>
			/// <param name="dataType">The data type for the raster</param>
			/// <param name="options">Any additional, driver specific options for creation</param>
			/// <returns>An IRaster representing the created raster.</returns>
			virtual IRaster ^CreateRaster(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options);

			#pragma endregion

		private:
			String ^GetDriverFromExtension(String ^extension, String ^dialogWriteFilter);


			#pragma region Properties

			// May make this invisible if we can
			/// <summary>
			/// Gets or sets the list of IDataProviders that should be used in the project.
			/// </summary>
		public:
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<IDataProvider^> ^DataProviders
			{
				virtual List<IDataProvider^> ^get();
				virtual void set(List<IDataProvider^> ^value);
			}


			/// <summary>
			/// Gets or sets the path (either as a full path or as a path relative to
			/// the TopoGraphicxGIS.dll) to search for plugins that implement the IDataProvider interface.
			/// </summary>
			[Category("Providers"), Description("Gets or sets the list of string path names that should be used to search for IDataProvider interfaces.")]
			property List<String^> ^DataProviderDirectories
			{
				virtual List<String^> ^get();
				virtual void set(List<String^> ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open files."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^DialogReadFilter
			{
				virtual String ^get();
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save files."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^DialogWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files that are specifically raster formats.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open rasters."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^RasterReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save rasters."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^RasterWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open vectors."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^VectorReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save vectors."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^VectorWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open images."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^ImageReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save images."), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property String ^ImageWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Sets the default condition for how this data manager should try to load layers.
			/// This will be overridden if the inRam property is specified as a parameter.
			/// </summary>
			[Category("Behavior"), Description("Gets or sets the default condition for subsequent load operations which may be overridden by specifying inRam in the parameters.")]
			property bool LoadInRam
			{
				bool get();
				void set(bool value);
			}


			/// <summary>
			/// Gets or sets a dictionary of IDataProviders with corresponding extensions.  The 
			/// standard order is to try to load the data using a PreferredProvider.  If that
			/// fails, then it will check the list of dataProviders, and finally, if that fails,
			/// it will check the plugin Data Providers in directories.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property Dictionary<String^, IDataProvider^> ^PreferredProviders
			{
				virtual Dictionary<String^, IDataProvider^> ^get();
				virtual void set(Dictionary<String^, IDataProvider^> ^value);
			}

			/// <summary>
			/// Gets or sets a progress handler for any open operations that are intiated by this 
			/// DataManager and don't override this value with an IProgressHandler specified in the parameters.
			/// </summary>
			[Category("Handlers"), Description("Gets or sets the object that implements the IProgressHandler interface for recieving status messages."), TypeConverter(mwStatusStrip::typeid)]
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get();
				virtual void set(IProgressHandler ^value);
			}

			#pragma endregion

			#pragma region Events

			/// <summary>
			/// Occurs after the directory providers have been loaded into the project.
			/// </summary>
			virtual event EventHandler<DataProviders^> ^DirectoryProvidersLoaded;

			/// <summary>
			/// Triggers the DirectoryProvidersLoaded event
			/// </summary>
		protected:
			virtual void OnProvidersLoaded(List<IDataProvider^> ^list);

			#pragma endregion

			#pragma region Private Functions

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();


			/// <summary>
			/// This should be called once all the permitted directories have been set in the code.
			/// This will not affect the PreferredProviders or the general list of Providers.
			/// These automatically have the lowest priority and will only be used if nothing
			/// else works.  Use the PreferredProviders to force preferential loading of 
			/// a plugin DataProvider.
			/// </summary>
			/// <returns>A list of just the newly added DataProviders from this method.</returns>
		public:
			virtual List<IDataProvider^> ^LoadProvidersFromDirectories();

			/// <summary>
			/// Given a string filename for the "*.dll" file, this will attempt to load any classes that implement the
			/// IDataProvder interface.
			/// </summary>
			/// <param name="filename">The string path of the assembly to load from.</param>
			/// <returns>A list that contains only the providers that were just loaded.  This may be a list of count 0, but shouldn't return null.</returns>
			virtual List<IDataProvider^> ^LoadProvidersFromAssembly(String ^filename);

			#pragma endregion
		};
	}
}
