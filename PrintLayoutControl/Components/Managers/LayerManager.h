#pragma once

#include "ILayerManager.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ILayerManager; } }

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
using namespace System::Diagnostics;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// This can be used as a component to work as a LayerManager.  This also provides the
		/// very important DefaultLayerManager property, which is where the developer controls
		/// what LayerManager should be used for their project.
		/// </summary>
		[ToolboxBitmap("LayerManager.ico")]
		public ref class LayerManager : ILayerManager
		{

			#pragma region Private Variables

			// If this doesn't exist, a new one is created when you "get" this data manager.
		private:
			static ILayerManager ^_defaultLayerManager;
			System::ComponentModel::IContainer ^components = nullptr; //Required designer variable.
			List<ILayerProvider^> ^_layerProviders;
			IList<ILayer^> ^_activeProjectLayers;

			/// <summary>
			/// Gets or sets a temporary list of active project layers.  This is designed to house 
			/// the layers from a map frame when the property grids are shown for layers in that
			/// map frame.  This list on the DefaultLayerManager is what is used to create the
			/// list that populates dropdowns that can take a Layer as a parameter.
			/// </summary>
		public:
			property IList<ILayer^> ^ActiveProjectLayers
			{
				virtual IList<ILayer^> ^get() sealed;
				virtual void set(IList<ILayer^> ^value) sealed;
			}





		private:
			String ^_dialogReadFilter;
			String ^_rasterReadFilter;
			String ^_vectorReadFilter;
			String ^_imageReadFilter;

			String ^_dialogWriteFilter;
			String ^_rasterWriteFilter;
			String ^_vectorWriteFilter;
			String ^_imageWriteFilter;


			IProgressHandler ^_progressHandler;

			System::Collections::Generic::Dictionary<String^, ILayerProvider^> ^_preferredProviders;

			List<String^> ^_layerProviderDirectories;

			bool _loadInRam = true;



			/// <summary>
			/// Gets or sets the implemenation of ILayerManager for the project to use when
			/// accessing data.  This is THE place where the LayerManager can be replaced
			/// by a different data manager.  If you add this data manager to your
			/// project, this will automatically set itself as the DefaultLayerManager.
			/// However, since each DM will do this, you may have to control this manually
			/// if you add more than one LayerManager to the project in order to set the
			/// one that will be chosen.
			/// </summary>
		public:
			static property ILayerManager ^DefaultLayerManager
			{
				ILayerManager ^get();
				void set(ILayerManager ^value);
			}

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of the LayerManager class.  A data manager is more or less
			/// just a list of data providers to use.  The very important 
			/// LayerManager.DefaultLayerManager property controls which LayerManager will be used
			/// to load data.  By default, each LayerManager sets itself as the default in its
			/// constructor.
			/// </summary>
			LayerManager();


			#pragma endregion


			#pragma region Methods

			/// <summary>
			/// Checks a dialog filter and returns a list of just the extensions.
			/// </summary>
			/// <param name="DialogFilter">The Dialog Filter to read extensions from</param>
			/// <returns>A list of extensions</returns>
			virtual List<String^> ^GetSupportedExtensions(String ^DialogFilter);

			/// <summary>
			/// This opens a file, but populates the dialog filter with only raster formats.
			/// </summary>
			/// <returns>An IRaster with the data from the file specified in an open file dialog</returns>
			virtual IRasterLayer ^OpenRasterLayer();

			/// <summary>
			/// This opens a file, but populates the dialog filter with only raster formats.
			/// </summary>
			/// <returns>An IFeatureSet with the data from the file specified in a dialog</returns>
			virtual IFeatureLayer ^OpenVectorLayer();

			/// <summary>
			/// This attempts to open the specified raster file and returns an associated layer
			/// </summary>
			/// <param name="filename">The string filename to open</param>
			/// <returns>An IRaster with the data from the file specified in an open file dialog</returns>
			virtual IRasterLayer ^OpenRasterLayer(String ^filename);

			/// <summary>
			/// This attempts to open the specified vector file and returns an associated layer
			/// </summary>
			/// <param name="filename">the string filename to open</param>
			/// <returns>An IFeatureSet with the data from the file specified in a dialog</returns>
			virtual IFeatureLayer ^OpenVectorLayer(String ^filename);

			/// <summary>
			/// This opens a file, but populates the dialog filter with only raster formats.
			/// </summary>
			/// <returns>for now an ILayerSet</returns>
			virtual ILayer ^OpenImageLayer();

			/// <summary>
			/// Opens a new layer and automatically adds it to the specified container.
			/// </summary>
			/// <param name="container">The container (usually a LayerCollection) to add to</param>
			/// <returns>The layer after it has been created and added to the container</returns>
			virtual ILayer ^OpenLayer(ICollection<ILayer^> ^container);

			/// <summary>
			/// This launches an open file dialog and attempts to load the specified file.
			/// </summary>
			/// <param name="progressHandler">Specifies the progressHandler to receive progress messages.  This value overrides the property on this DataManager.</param>
			/// <returns>A Layer</returns>
			virtual ILayer ^OpenLayer(IProgressHandler ^progressHandler);

			/// <summary>
			/// This launches an open file dialog and attempts to load the specified file.
			/// </summary>
			/// <returns>A Layer created from the file</returns>
			virtual ILayer ^OpenLayer();




			/// <summary>
			/// Attempts to call the open filename method for any ILayerProvider plugin
			/// that matches the extension on the string.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			virtual ILayer ^OpenLayer(String ^filename);

			/// <summary>
			/// Opens a new layer and automatically adds it to the specified container.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="container">The container (usually a LayerCollection) to add to</param>
			/// <returns>The layer after it has been created and added to the container</returns>
			virtual ILayer ^OpenLayer(String ^filename, ICollection<ILayer^> ^container);

			/// <summary>
			/// This launches an open file dialog and attempts to load the specified file.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="progressHandler">Specifies the progressHandler to receive progress messages.  This value overrides the property on this DataManager.</param>
			/// <returns>A Layer</returns>
			virtual ILayer ^OpenLayer(String ^filename, IProgressHandler ^progressHandler);

			/// <summary>
			/// Attempts to call the open filename method for any ILayerProvider plugin
			/// that matches the extension on the string.
			/// </summary>
			/// <param name="filename">A String filename to attempt to open.</param>
			/// <param name="inRam">A boolean value that if true will attempt to force a load of the data into memory.  This value overrides the property on this LayerManager.</param>
			/// <param name="container">A container to open this layer in</param>
			/// <param name="progressHandler">Specifies the progressHandler to receive progress messages.  This value overrides the property on this LayerManager.</param>
			/// <returns>An ILayer</returns>
			virtual ILayer ^OpenLayer(String ^filename, bool inRam, ICollection<ILayer^> ^container, IProgressHandler ^progressHandler);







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
			virtual IRasterLayer ^CreateRasterLayer(String ^name, String ^driverCode, int xSize, int ySize, int numBands, Type ^dataType, array<String^> ^options);


			#pragma endregion

			#pragma region Properties



			// May make this invisible if we can
			/// <summary>
			/// Gets or sets the list of ILayerProviders that should be used in the project.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<ILayerProvider^> ^LayerProviders
			{
				virtual List<ILayerProvider^> ^get();
				virtual void set(List<ILayerProvider^> ^value);
			}



			/// <summary>
			/// Gets or sets the path (either as a full path or as a path relative to
			/// the TopoGraphicxGIS.dll) to search for plugins that implement the ILayerProvider interface.
			/// </summary>
			[Category("Providers"), Description("Gets or sets the list of string path names that should be used to search for ILayerProvider interfaces.")]
			property List<String^> ^LayerProviderDirectories
			{
				virtual List<String^> ^get();
				virtual void set(List<String^> ^value);
			}




			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open files.")]
			property String ^DialogReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save files.")]
			property String ^DialogWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files that are specifically raster formats.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open rasters.")]
			property String ^RasterReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save rasters.")]
			property String ^RasterWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open vectors.")]
			property String ^VectorReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save vectors.")]
			property String ^VectorWriteFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the dialog read filter to use for opening data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when using this data manager is used to open images.")]
			property String ^ImageReadFilter
			{
				virtual String ^get();
				virtual void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the dialog write filter to use for saving data files.
			/// </summary>
			[Category("Filters"), Description("Gets or sets the string that should be used when this data manager is used to save images.")]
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
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}


			/// <summary>
			/// Gets or sets a dictionary of ILayerProviders with corresponding extensions.  The 
			/// standard order is to try to load the data using a PreferredProvider.  If that
			/// fails, then it will check the list of dataProviders, and finally, if that fails,
			/// it will check the plugin Layer Providers in directories.
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property System::Collections::Generic::Dictionary<String^, ILayerProvider^> ^PreferredProviders
			{
				virtual System::Collections::Generic::Dictionary<String^, ILayerProvider^> ^get();
				virtual void set(System::Collections::Generic::Dictionary<String^, ILayerProvider^> ^value);
			}

			/// <summary>
			/// Gets or sets a progress handler for any open operations that are intiated by this 
			/// LayerManager and don't override this value with an IProgressHandler specified in the parameters.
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
			virtual event EventHandler<TopoGraphicxGIS::Main::LayerProviders^> ^DirectoryProvidersLoaded;

			/// <summary>
			/// Triggers the DirectoryProvidersLoaded event
			/// </summary>
		protected:
			virtual void OnProvidersLoaded(List<ILayerProvider^> ^list);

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
			/// a plugin LayerProvider.
			/// </summary>
			/// <returns>A list of just the newly added LayerProviders from this method.</returns>
		public:
			virtual List<ILayerProvider^> ^LoadProvidersFromDirectories();

			/// <summary>
			/// Given a string filename for the "*.dll" file, this will attempt to load any classes that implement the
			/// ILayerProvder interface.
			/// </summary>
			/// <param name="filename">The string path of the assembly to load from.</param>
			/// <returns>A list that contains only the providers that were just loaded.  This may be a list of count 0, but shouldn't return null.</returns>
			virtual List<ILayerProvider^> ^LoadProvidersFromAssembly(String ^filename);



			#pragma endregion
		};
	}
}
