#pragma once

#include "ResizeBehaviors.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Data { ref class ScaleBarInfo; } }
namespace TopoGraphicxGIS { namespace Data { ref class StatusBarInfo; } }
namespace TopoGraphicxGIS { namespace Data { ref class PluginInfo; } }
namespace TopoGraphicxGIS { namespace Data { ref class TryXmlDocument; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/15/2009 4:18:50 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::Xml;
using namespace System::IO;
namespace TopoGraphicxGIS
{
	namespace Data
	{


		/// <summary>
		/// ProjectDocument
		/// </summary>
		public ref class ProjectDocument
		{
			#pragma region Private Variables

		private:
			Envelope ^_extents;
			String ^_name;
			String ^_type;
			String ^_version;
			String ^_configPath;
			String ^_projection;
			String ^_mapUnits;
			ScaleBarInfo ^_scaleBar;
			ResizeBehaviors _resizeBehavior = safe_cast<ResizeBehaviors>(0);
			// private bool _showStatusBarCoords;
			StatusBarInfo ^_statusBar;
			List<PluginInfo^> ^_plugins;
			List<PluginInfo^> ^_applicationPlugins;
			TryXmlDocument ^_doc;
			Color _backColor;
			bool _useDefaultBackColor = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ProjectDocument
			/// </summary>
		public:
			ProjectDocument();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Opens a *.mwprj file.
			/// </summary>
			/// <param name="filename">The string filename of the mwprj file to parse.</param>
			virtual void Open(String ^filename);




			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the list of application plugins
			/// </summary>
			property List<PluginInfo^> ^ApplicationPlugins
			{
				List<PluginInfo^> ^get();
				void set(List<PluginInfo^> ^value);
			}

			/// <summary>
			/// Gets or sets the color to use as the background color for the map in the case where UseDefaultBackColor is false. 
			/// </summary>
			property Color BackColor
			{
				Color get();
				void set(Color value);
			}

			/// <summary>
			/// Gets or sets the string path for the configuration file to use when organizing the layout for TopoGraphicxGIS
			/// </summary>
			property String ^ConfigurationPath
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// gets or sets the extents of the project.
			/// </summary>
			property Envelope ^Extents
			{
				Envelope ^get();
				void set(Envelope ^value);
			}

			/// <summary>
			/// Gets or sets the MapUnits for this project.
			/// </summary>
			property String ^MapUnits
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the name that should appear in the caption of the project.
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the list of information controling the regular plugins.
			/// </summary>
			property List<PluginInfo^> ^Plugins
			{
				List<PluginInfo^> ^get();
				void set(List<PluginInfo^> ^value);
			}

			/// <summary>
			/// Gets or sets the projection string that should be used for the project
			/// </summary>
			property String ^Projection
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the resize behavior.
			/// </summary>
			property ResizeBehaviors ResizeBehavior
			{
				ResizeBehaviors get();
				void set(ResizeBehaviors value);
			}

			/// <summary>
			/// Gets or sets the information that controls the positioning and information about the scale bar.
			/// </summary>
			property ScaleBarInfo ^ScaleBar
			{
				ScaleBarInfo ^get();
				void set(ScaleBarInfo ^value);
			}

			/// <summary>
			/// Gets or sets the information that controls the structuring of the units in the status bar.
			/// </summary>
			property StatusBarInfo ^StatusBar
			{
				StatusBarInfo ^get();
				void set(StatusBarInfo ^value);
			}


			/// <summary>
			/// Gets a description of what type of project file this is
			/// </summary>
			property String ^Type
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets a boolean controling whether the default background color is used, or if the background
			/// color specified by this document class should be used.
			/// </summary>
			property bool UseDefaultBackColor
			{
				bool get();
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the version number of TopoGraphicxGIS used to create the project.
			/// </summary>
			property String ^Version
			{
				String ^get();
				void set(String ^value);
			}

			#pragma endregion



		};
	}
}
