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
// The Initial Developer of this Original Code is Ted Dunsford. Created 1/20/2009 11:20:27 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections;

namespace TopoGraphicxGIS
{
	namespace PluginInterfaces
	{


		/// <summary>
		/// Project
		/// </summary>
		public interface class IProject
		{


			#pragma region Methods
			/// <summary>
			/// Loads a project file.
			/// </summary>
			/// <param name="Filename">Filename of the project to load.</param>
			/// <returns>Returns true if successful.</returns>
			bool Load(String ^Filename);

			/// <summary>
			/// Loads a project file into the current project as a subgroup.
			/// </summary>
			/// <param name="Filename">Filename of the project to load.</param>
			void LoadIntoCurrentProject(String ^Filename);


			/// <summary>
			/// Saves the current project.
			/// </summary>
			/// <param name="Filename">Filename to save the project as.</param>
			/// <returns>Returns true if successful.</returns>
			bool Save(String ^Filename);

			/// <summary>
			/// Saves the current configuration to a configuration file.
			/// </summary>
			/// <param name="Filename">The filename to save the configuration as.</param>
			/// <returns>Returns true if successful.</returns>
			bool SaveConfig(String ^Filename);



			#pragma endregion

			#pragma region Properties
			/// <summary>
			/// Returns the filename of the configuration file that was used to load the current TopoGraphicxGIS project.
			/// </summary>
			property String ^ConfigFileName{String ^get();}

			/// <summary>
			/// Returns whether the configuration file specified by the project has been loaded.
			/// </summary>
			property bool ConfigLoaded{bool get();}


			/// <summary>
			/// Returns the filename of the current project.
			/// </summary>
			property String ^FileName{String ^get();}

			/// <summary>
			/// Return or set the current map units, in the format
			/// "Meters", "Feet", etc
			/// </summary>
			property String ^MapUnits{String ^get(); void set(String ^value);}

			/// <summary>
			/// Return or set the current alternate display units, in the format
			/// "Meters", "Feet", etc
			/// </summary>
			property String ^MapUnitsAlternate{String ^get(); void set(String ^value);}


			/// <summary>
			/// Gets or sets the project modified flag.
			/// </summary>
			property bool Modified{bool get(); void set(bool value);}


			/// <summary>
			/// Return or set the current project projection, in the format
			/// "+proj=tmerc +ellps=WGS84 etc etc +datum=WGS84"
			/// </summary>
			property String ^ProjectProjection{String ^get(); void set(String ^value);}

			/// <summary>
			/// Returns an ArrayList of the recent projects (the full path to the projects)
			/// </summary>
			property ArrayList ^RecentProjects{ArrayList ^get();}

			/// <summary>
			/// Gets or sets the option to save shape-level formatting.
			/// </summary>
			property bool SaveShapeSettings{bool get(); void set(bool value);}

			#pragma endregion


















		};
	}
}
