#pragma once

#include "../Legend/Legend.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class ILegend; } }
namespace TopoGraphicxGIS { namespace Components { ref class TokenManager; } }
namespace TopoGraphicxGIS { namespace Components { ref class DataManager; } }
namespace TopoGraphicxGIS { namespace Components { ref class PluginToken; } }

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
using namespace System::ComponentModel;
using namespace System::ComponentModel::Design;
using namespace System::Windows::Forms;
using namespace System::Xml;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Map;
using namespace TopoGraphicxGIS::PluginInterfaces;
using namespace TopoGraphicxGIS::Tools;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// GeoPluginManager
		/// </summary>
		public ref class ApplicationManager : Component
		{
		private:
			IMap ^_map;
			ILegend ^_legend;
			MenuStrip ^_mainMenu;
			ToolStrip ^_toolStrip;
			IProgressHandler ^_progressHandler;
			List<IMapPlugin^> ^_geoPlugins;
			List<String^> ^_directories;
			ToolStripContainer ^_toolStripContainer;
			ToolManager ^_toolManager;
			TokenManager ^_tokenManager;
			initonly TopoGraphicxGIS::Components::DataManager ^_dataManager;

			Dictionary<PluginToken^, IExtension^> ^_activeTokens; // plugins/providers etc.
			Layout::LayoutControl ^_layoutControl;
			Timer ^loadTimer;

			/// <summary>
			/// 
			/// </summary>
		public:
			virtual ~ApplicationManager()
			{
				this->DisposeObject(true);
			}

		private protected:
			!ApplicationManager()
			{
				this->DisposeObject(false);
			}

		public:
			property Layout::LayoutControl ^LayoutControl
			{
				Layout::LayoutControl ^get();
				void set(Layout::LayoutControl ^value);
			}

			/// <summary>
			/// Creates a new instance of the GeoPluginManager
			/// </summary>
			ApplicationManager();

		private:
			void loadTimer_Tick(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Occurs after the constructor has been called, but not in the constructor itself.
			/// </summary>
		protected:
			virtual void OnLoad();




			/// <summary>
			/// Component.DesignMode doesn't always work correctly from constructors because the ISite isn't always assigned at that point.
			/// </summary>
		private:
			property bool DesignModeEx
			{
				bool get();
			}

			/// <summary>
			/// Forces this component to add its plugin members
			/// </summary>
		public:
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
			/// Gets or sets the control that is the ToolManager
			/// </summary>
			property ToolManager ^ToolManager
			{
				ToolManager ^get();
				void set(ToolManager ^value);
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
			/// Gets the list of plugins that are currently active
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
			/// Gets or sets the DataManager for the application
			/// </summary>
			[TypeConverter(ExpandableObjectConverter::typeid), DesignerSerializationVisibility(DesignerSerializationVisibility::Content)]
			property TopoGraphicxGIS::Components::DataManager ^DataManager
			{
				TopoGraphicxGIS::Components::DataManager ^get();
			}



		private:
			IContainer ^components;
			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			/// <summary> 
			/// Clean up any resources being used.
			/// </summary>
			/// <param name="disposing">true if managed resources should be disposed; otherwise, false.</param>
			void DisposeObject(bool disposing);
		};
	}
}
