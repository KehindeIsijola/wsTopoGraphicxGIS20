#pragma once

#include "IMapPluginArgs.h"
#include "../Components/Map.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Map { ref class IMap; } }
namespace TopoGraphicxGIS { namespace Map { ref class IMapPlugin; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/26/2009 5:56:54 PM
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
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoPluginArgs
		/// </summary>
		public ref class GeoPluginArgs : IMapPluginArgs
		{
			#pragma region Private Variables

		private:
			IMap ^_map;
			ILegend ^_legend;
			IProgressHandler ^_progressHandler;
			MenuStrip ^_mainMenu;
			ToolStrip ^_mainToolStrip;
			List<IMapPlugin^> ^_plugins;
			ToolStripContainer ^_toolStripContainer;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of GeoPluginArgs
			/// </summary>
		public:
			GeoPluginArgs();
			/// <summary>
			/// Creates a new instance of the GeoPluginArgs
			/// </summary>
			/// <param name="map">Each Manager is associated with a single map</param>
			/// <param name="legend">The legend</param>
			/// <param name="mainMenu">The main menu</param>
			/// <param name="mainToolStrip">The main toolstrip</param>
			/// <param name="progressHandler">The progress handler</param>
			/// <param name="plugins">The list of plugins controlled by the manager</param>
			/// <param name="toolStripContainer">The container where any toolstrips should be added</param>
			GeoPluginArgs(IMap ^map, ILegend ^legend, MenuStrip ^mainMenu, ToolStrip ^mainToolStrip, IProgressHandler ^progressHandler, List<IMapPlugin^> ^plugins, ToolStripContainer ^toolStripContainer);

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the Map associated with the plugin manager
			/// </summary>
			property IMap ^Map
			{
				virtual IMap ^get() sealed;
			}

			/// <summary>
			/// Gets the Legend (Table of Contents) associated with the plugin manager
			/// </summary>
			property ILegend ^Legend
			{
				virtual ILegend ^get() sealed;
			}

			/// <summary>
			/// Gets the Main Menu, if any, associated with the plugin manager
			/// </summary>
			property MenuStrip ^MainMenu
			{
				virtual MenuStrip ^get() sealed;
			}

			/// <summary>
			/// Gets the ToolStrip if any associated with the plugin manager,
			/// if any.
			/// </summary>
			property ToolStrip ^MainToolStrip
			{
				virtual ToolStrip ^get() sealed;
			}

			/// <summary>
			/// Gets the progress handler that is being used to display status messages.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				virtual IProgressHandler ^get() sealed;
			}

			/// <summary>
			/// Gets the list of plugins
			/// </summary>
			property List<IMapPlugin^> ^Plugins
			{
				virtual List<IMapPlugin^> ^get() sealed;
			}

			/// <summary>
			/// Gets the actual container for the tool strips
			/// </summary>
			property ToolStripContainer ^ToolStripContainer
			{
				virtual ToolStripContainer ^get() sealed;
			}

			#pragma endregion



		};
	}
}
