#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IAppInfo; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class ILayers; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IMenus; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IPlugins; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IPreviewMap; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IProject; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IReports; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IStatusBar; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IToolbar; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IUIPanel; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IUserInteraction; } }
namespace TopoGraphicxGIS { namespace PluginInterfaces { ref class IViewOld; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 11:03:34 AM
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

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// IMapWin
		/// </summary>
		public interface class IMapWin
		{


			#pragma region Methods

			/// <summary>
			/// Returns dialog title for the main window to the default "project name" title.
			/// </summary>
			void ClearCustomWindowTitle();

			/// <summary>
			/// Returns the underlying MapWinGIS activex control for advanced operations.
			/// </summary>
			property Object ^GetOCX{Object ^get();}



			/// <summary>
			///  Prompt the user to select a projection, and return the PROJ4 representation of this
			///  projection. Specify the dialog caption and an optional default projection ("" for none).
			/// </summary>
			/// <param name="DialogCaption">The text to be displayed on the dialog, e.g. "Please select a projection."</param>
			/// <param name="DefaultProjection">The PROJ4 projection string of the projection to default to, "" for none.</param>
			/// <returns></returns>
			String ^GetProjectionFromUser(String ^DialogCaption, String ^DefaultProjection);


			/// <summary>
			/// Refreshes the TopoGraphicxGIS display.
			/// </summary>
			void Refresh();

			/// <summary>
			/// Refreshes Dynamic Visibility
			/// </summary>
			void RefreshDynamicVisibility();

			/// <summary>
			/// Sets the dialog title to be displayed after the "AppInfo" name for the main window.
			/// Overrides the default "project name" title.
			/// </summary>
			void SetCustomWindowTitle(String ^NewTitleText);

			/// <summary>
			/// Displays the TopoGraphicxGIS error dialog.
			/// </summary>
			/// <param name="ex"></param>
			void ShowErrorDialog(System::Exception ^ex);

			/// <summary>
			/// Displays the TopoGraphicxGIS error dialog, sending to a specific address.
			/// </summary>
			/// <param name="ex"></param>
			/// <param name="SendEmailTo"></param>
			void ShowErrorDialog(System::Exception ^ex, String ^SendEmailTo);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Provides control over application-level settings like the app name.
			/// </summary>
			property IAppInfo ^ApplicationInfo{IAppInfo ^get();}

			/// <summary>
			/// Specify whether the full project path should be specified rather than just filename, in title bar for main window.
			/// </summary>
			property bool DisplayFullProjectPath{void set(bool value);}

			/// <summary>
			/// Gets the last error message set.  Note:  This error message could have been set at any time.
			/// </summary>
			property String ^LastError{String ^get();}

			/// <summary>
			/// Returns the <c>Layers</c> object that handles layers.
			/// </summary>
			property ILayers ^Layers{ILayers ^get();}

			/// <summary>
			/// Returns the <c>Menus</c> object that manages the menus.
			/// </summary>
			property IMenus ^Menus{IMenus ^get();}

			/// <summary>
			/// Returns the <c>Plugins</c> object that manages plugins.
			/// </summary>
			property IPlugins ^Plugins{IPlugins ^get();}

			/// <summary>
			/// Returns the <c>PreviewMap</c> object that manages the preview map.
			/// </summary>
			property IPreviewMap ^PreviewMap{IPreviewMap ^get();}

			/// <summary>
			/// Provides control over project and configuration files.
			/// </summary>
			property IProject ^Project{IProject ^get();}

			/// <summary>
			/// Provides access to report generation methods and properties.
			/// </summary>
			property IReports ^Reports{IReports ^get();}


			/// <summary>
			/// Returns the <c>StausBar</c> object that manages the status bar.
			/// </summary>
			property IStatusBar ^StatusBar{IStatusBar ^get();}

			/// <summary>
			/// Returns the <c>Toolbar</c> object that manages toolbars.
			/// </summary>
			property IToolbar ^Toolbar{IToolbar ^get();}

			/// <summary>
			/// Provides access to the user panel in the lower right of the TopoGraphicxGIS form.
			/// </summary>
			property IUIPanel ^UIPanel{IUIPanel ^get();}

			/// <summary>
			/// User-interactive functions. Used to prompt users to enter things, or otherwise prompt users.
			/// </summary>
			property IUserInteraction ^UserInteraction{IUserInteraction ^get();}

			/// <summary>
			/// Returns the <c>View</c> object that handles the map view.
			/// </summary>
			property IViewOld ^View{IViewOld ^get();}

			#pragma endregion







		};
	}
}
