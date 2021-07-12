#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 11:09:38 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Drawing;

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// AppInfo
		/// </summary>
		public interface class IAppInfo
		{

			#pragma region Properties

			/// <summary>
			/// The name of the main application.
			/// </summary>
			property String ^ApplicationName{String ^get(); void set(String ^value);}

			/// <summary>
			/// The default directory for file dialogs
			/// </summary>
			property String ^DefaultDir{String ^get(); void set(String ^value);}

			/// <summary>
			/// The icon to be displayed as the default form icon
			/// </summary>
			property Icon ^FormIcon{Icon ^get(); void set(Icon ^value);}

			/// <summary>
			/// The path to the help file to be displayed from the Help menu.
			/// </summary>
			property String ^HelpFilePath{String ^get(); void set(String ^value);}


			/// <summary>
			/// Whether or not to show a welcome screen (overriding the Splash Screen)
			/// </summary>
			property bool ShowWelcomeScreen{bool get(); void set(bool value);}

			/// <summary>
			/// The image to be displayed on the splash screen.
			/// </summary>
			property Image ^SplashPicture{Image ^get(); void set(Image ^value);}


			/// <summary>
			/// How long the splash screen should be displayed
			/// </summary>
			property double SplashTime{double get(); void set(double value);}

			/// <summary>
			/// The URL to be displayed on the Help->About dialog.
			/// </summary>
			property String ^URL{String ^get(); void set(String ^value);}

			/// <summary>
			/// Whether to display a splash screen on starting the application
			/// </summary>
			property bool UseSplashScreen{bool get(); void set(bool value);}

			/// <summary>
			/// The name of the plugin responsible for displaying a custom welcome screen
			/// in response to the WELCOME_SCREEN message.
			/// </summary>
			property String ^WelcomePlugin{String ^get(); void set(String ^value);}

			#pragma endregion





















		};
	}
}
