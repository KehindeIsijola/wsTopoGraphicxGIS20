#pragma once

using namespace System;

#include "../Legend/Legend.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class IBasicMap; } }
namespace TopoGraphicxGIS { namespace Components { ref class ILegend; } }
namespace TopoGraphicxGIS { namespace Components { ref class mwStatusStrip; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/10/2009 2:13:31 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Windows::Forms;

namespace TopoGraphicxGIS
{
	namespace Components
	{
		/// <summary>
		/// PluginManager for dealing with additional plugins
		/// </summary>
		[ToolboxBitmap("PluginManager.ico")]
		public ref class PluginManager
		{
			#pragma region Private Variables
		private:
			IBasicMap ^_map;
			IBasicMap ^_previewMap;
			ILegend ^_legend;
			ToolStrip ^_mapToolStrip;
			MenuStrip ^_mapMenuStrip;
			mwStatusStrip ^_mwStatusStrip;
			bool _pluginMenuIsVisible = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructor for Plugin Manager
			/// </summary>
		public:
			PluginManager();



			#pragma endregion





			#pragma region Properties

			/// <summary>
			/// Gets or sets the Legend associated with this plugin manager
			/// </summary>
			property ILegend ^Legend
			{
				ILegend ^get();
				void set(ILegend ^value);
			}


			/// <summary>
			/// Gets or sets the Map associated with this plugin manager
			/// </summary>
			property IBasicMap ^Map
			{
				IBasicMap ^get();
				void set(IBasicMap ^value);
			}

			/// <summary>
			/// Gets or sets the MapMenuStrip associated with this plugin manager
			/// </summary>
			property MenuStrip ^MapMenuStrip
			{
				MenuStrip ^get();
				void set(MenuStrip ^value);
			}

			/// <summary>
			/// Gets or sets the MapToolStrip associated with this plugin manager
			/// </summary>
			property ToolStrip ^MapToolstrip
			{
				ToolStrip ^get();
				void set(ToolStrip ^value);
			}


			/// <summary>
			/// Gets or sets the Preview Map associated with this plugin manager
			/// </summary>
			property IBasicMap ^PreviewMap
			{
				IBasicMap ^get();
				void set(IBasicMap ^value);
			}

			/// <summary>
			/// Gets or sets the Status Strip
			/// </summary>
			property mwStatusStrip ^StatusStrip
			{
				mwStatusStrip ^get();
				void set(mwStatusStrip ^value);
			}

			/// <summary>
			/// Controls whether or not a Plugin menu will be added to the MapMenuStrip
			/// specified by this Plugin Manager
			/// </summary>
			property bool PluginMenuIsVisible
			{
				bool get();
				void set(bool value);
			}


			#pragma endregion


			#pragma region Methods





			/// <summary>
			/// Checks the dlls in the Plugins folder or any subfolder and
			/// adds a new checked menu item for each one that it finds.
			/// This can also be controlled using the PluginMenuIsVisible property.
			/// </summary>
			void AddPluginMenu();

			/// <summary>
			/// Looks for a menu named Plug-ins and removes it.
			/// Control this through the PluginMenuIsVisible property.
			/// This can also be controlled using the PluginMenuIsVisible property.
			/// </summary>
			void RemovePluginMenu();





			#pragma endregion




			/// <summary>
			/// Required designer variable.
			/// </summary>
		private:
			System::ComponentModel::IContainer ^components = nullptr;



			#pragma region Component Designer generated code

			/// <summary>
			/// Required method for Designer support - do not modify
			/// the contents of this method with the code editor.
			/// </summary>
			void InitializeComponent();

			#pragma endregion
		};
	}
}
