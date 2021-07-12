#pragma once

#include "TopoGraphicxGIS.Map.Map.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/26/2009 6:17:22 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Collections::ObjectModel;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
using namespace System::ComponentModel;
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Components;
using namespace TopoGraphicxGIS::Map;
namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// GeoPluginManager
		/// </summary>
		public ref class PluginManager
		{
		private:
			IMap ^_map;
			ILegend ^_legend;
			MenuStrip ^_mainMenu;
			ToolStrip ^_toolStrip;
			IProgressHandler ^_progressHandler;
			List<IMapPlugin^> ^_geoPlugins;
			List<String^> ^_directories;
			IContainer ^components;
			TokenManager ^_tokenManager;
			ToolStripContainer ^_toolStripContainer;
			Dictionary<PluginToken^, IMapPlugin^> ^_tokenPlugins;

			/// <summary>
			/// Creates a new instance of the GeoPluginManager
			/// </summary>
		public:
			PluginManager();

			/// <summary>
			/// Forces this component to add its plugin members
			/// </summary>
			void Update();



		private:
			void tsmi_Click(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Activates the specified token
			/// </summary>
			/// <param name="token">The token to activate</param>
		public:
			void ActivateToken(PluginToken ^token);

			/// <summary>
			/// Deactivates the current token, removing the plugin from the active plugins list.
			/// This isn't quite the same as unloading the plugin.
			/// </summary>
			/// <param name="token"></param>
			void DeactivateToken(PluginToken ^token);

			/// <summary>
			/// Gets the Map associated with the plugin manager
			/// </summary>
			property IMap ^Map
			{
				IMap ^get();
				void set(IMap ^value);
			}

			/// <summary>
			/// Gets the Legend (Table of Contents) associated with the plugin manager
			/// </summary>
			property ILegend ^Legend
			{
				ILegend ^get();
				void set(ILegend ^value);
			}

			/// <summary>
			/// Gets or sets the control that should become the parent of the
			/// plugin toolstrips
			/// </summary>
			property ToolStripContainer ^ToolStripContainer
			{
				ToolStripContainer ^get();
				void set(ToolStripContainer ^value);
			}

			/// <summary>
			/// Gets the Main Menu, if any, associated with the plugin manager
			/// </summary>
			property MenuStrip ^MainMenu
			{
				MenuStrip ^get();
				void set(MenuStrip ^value);
			}

			/// <summary>
			/// Gets the ToolStrip if any associated with the plugin manager,
			/// if any.
			/// </summary>
			property ToolStrip ^MainToolStrip
			{
				ToolStrip ^get();
				void set(ToolStrip ^value);
			}

			/// <summary>
			/// Gets the progress handler that is being used to display status messages.
			/// </summary>
			property IProgressHandler ^ProgressHandler
			{
				IProgressHandler ^get();
				void set(IProgressHandler ^value);
			}

			/// <summary>
			/// Gets the list of plugins
			/// </summary>
			[Browsable(false), DesignerSerializationVisibility(DesignerSerializationVisibility::Hidden)]
			property List<IMapPlugin^> ^Plugins
			{
				List<IMapPlugin^> ^get();
				void set(List<IMapPlugin^> ^value);
			}

			/// <summary>
			/// Gets or sets the list of string paths (relative to this one) to search for plugins.
			/// </summary>
			property List<String^> ^Directories
			{
				List<String^> ^get();
				void set(List<String^> ^value);
			}


			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
		private:
			void InitializeComponent();


		};
	}
}
