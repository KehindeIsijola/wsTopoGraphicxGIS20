#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Components { ref class TopoGraphicxGISPluginAttribute; } }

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

using namespace System;
using namespace System::Reflection;
namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// PluginToken
		/// </summary>
		public ref class PluginToken
		{
			#pragma region Private Variables

		private:
			String ^_name;
			String ^_author;
			String ^_version;
			String ^_assemblyPath;
			String ^_uniqueName;
			Type ^_pluginType;
			bool _enabled = false;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PluginToken
			/// </summary>
		public:
			PluginToken(TopoGraphicxGISPluginAttribute ^attribute, String ^assemblyPath, Type ^pluginType);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a new plugin of type TPlugin.  This can also return
			/// an interface that represents the specified plugin/provider.
			/// </summary>
			/// <typeparam name="TPlugin">The type to attempt to cast the instance member to</typeparam>
			/// <returns>An instance of the class/interface requested by TPlugin, or else null if the instance could not be created.</returns>
			generic<typename TPlugin> where TPlugin: ref class
			TPlugin CreateInstance();

			/// <summary>
			/// Gets a boolean that is true if the specified type can become the specified interface.  This does not force
			/// an instantiation and therefore should be faster than instantiating the member and doing a type check.
			/// </summary>
			/// <param name="interfaceType"></param>
			/// <returns>Boolean, true if this token can Create an Instance of hte specified interface type.</returns>
			bool CanBecome(Type ^interfaceType);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string author 
			/// </summary>
			property String ^Author
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets whether the current item is enabled.
			/// </summary>
			property bool Enabled
			{
				bool get();
				void set(bool value);
			}



			/// <summary>
			/// Gets or sets the name of the token
			/// </summary>
			property String ^Name
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the System.Type that can be instantiated by this token
			/// </summary>
			property Type ^PluginType
			{
				Type ^get();
				void set(Type ^value);
			}

			/// <summary>
			/// Gets or sets the string that should uniquely identify this plugin
			/// from any other similar plugins.  This is mainly used to save
			/// and load models with the correct tool.
			/// </summary>
			property String ^UniqueName
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the version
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
