#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/10/2009 1:39:44 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::IO;
using namespace System::Reflection;
using namespace TopoGraphicxGIS::PluginInterfaces;

namespace TopoGraphicxGIS
{
	namespace Components
	{


		/// <summary>
		/// This is the base manager that handles the plug-in tokenization for the various
		/// plug-ins that are offered through TopoGraphicxGIS.
		/// </summary>
		public ref class TokenManager
		{
			#pragma region Private Variables

		private:
			List<String^> ^_directory;
			List<String^> ^_assembly;
			List<PluginToken^> ^_tokens;

			#pragma endregion



			#pragma region Methods

			/// <summary>
			/// Searches the directory in an effort to find providers/plugins of type TPlugin
			/// </summary>
		public:
			virtual void UpdateStore();

			/// <summary>
			/// Obtains a list of all the plugins that instantiate classes that match the 
			/// specified input type.
			/// </summary>
			generic<typename TPlugin> where TPlugin: ref class
			List<TPlugin> ^GetPlugins();

			/// <summary>
			/// Includes plugins from the specified directory
			/// </summary>
			/// <param name="directoryPath"></param>
			void UpdateDirectory(String ^directoryPath);

			/// <summary>
			/// Includes plugins from the specified assembly
			/// </summary>
			/// <param name="assemblyPath"></param>
			void UpdateAssembly(String ^assemblyPath);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the full paths of the specific assembly to attempt to load.
			/// </summary>
			property List<String^> ^Assemblies
			{
				List<String^> ^get();
				void set(List<String^> ^value);
			}


			/// <summary>
			/// Gets or sets the directories to search for the specified plugin provider.
			/// </summary>
			property List<String^> ^Directories
			{
				List<String^> ^get();
				void set(List<String^> ^value);
			}


			/// <summary>
			/// Gets the list of plugin tokens
			/// </summary>
			property List<PluginToken^> ^Tokens
			{
				List<PluginToken^> ^get();
			}


			#pragma endregion



		};
	}
}
