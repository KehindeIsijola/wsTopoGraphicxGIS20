#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/10/2009 1:52:43 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// IPlugin is the most basic interface possible, and describes each possible plugin
		/// </summary>
		public ref class TopoGraphicxGISPluginAttribute : Attribute
		{
			#pragma region Private Variables
		private:
			String ^_version;
			initonly String ^_name;
			String ^_author;
			String ^_uniqueName;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of IPlugin
			/// </summary>
		public:
			TopoGraphicxGISPluginAttribute(String ^name);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Generates a string from this attribute
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the author of this plugin
			/// </summary>
			property String ^Author
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets the name of this plugin
			/// </summary>
			property String ^Name
			{
				String ^get();
			}

			/// <summary>
			/// Gets or sets the version of the attribute
			/// </summary>
			property String ^Version
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the UniqueName for this plugin
			/// </summary>
			property String ^UniqueName
			{
				String ^get();
				void set(String ^value);
			}


			#pragma endregion



		};
	}
}
