#pragma once

#include <string>
#include <unordered_map>
#include <stdexcept>
#include <any>
#include "exceptionhelper.h"
#include "tangible_filesystem.h"

namespace MapWindow
{
	namespace Controls
	{
		namespace Tiles
		{
		//	#region Usings
			using namespace MapWinGIS;
		//	#endregion

			#if defined(OCX_VERSION49)
			/// <summary>
			/// A wrapper class to access settings from TileProviders.xml file
			/// </summary>
			class TileSettings
			{
				// marks whether an error has occured
			private:
				static int errorCount;

		//		#region LINQ to XML
				/// <summary>
				/// Reads settings from the file
				/// </summary>
				/// <param name="tiles">Reference to the tiles class</param>
			public:
				static void Read(Tiles *tiles);

				/// <summary>
				/// Saves the state of nodes of providers tree view
				/// </summary>
				static void SaveTreeState(TreeView *tree);

				/// <summary>
				/// Reads providers from the settings
				/// </summary>
				/// <exception cref="FileNotFoundException"></exception>
				static void FillProviderTree(TreeView *tree, int selectedProvider);

				/// <summary>
				/// Creates image list associated with tree view
				/// </summary>
			private:
				static void CreateImageList(TreeView *tree);

				/// <summary>
				/// Validates XML file with settings against a schema
				/// </summary>
				/// <returns>True if the file is valid and false otherwise</returns>
			public:
				static bool Validate();

			private:
				static void ValidationHandler(std::any o, ValidationEventArgs *e);
		//		#endregion

		//		#region XML DOM Validation
				/// <summary>
				/// Tries to open XML document with settings
				/// </summary>
				/// <exception cref="FileNotFoundException"></exception>
				static bool ValidateByDom();

				/// <summary>
				/// Logs information on XML schema errors
				/// </summary>
				static void settings_ValidationEventHandler(std::any sender, System::Xml::Schema::ValidationEventArgs *e);
		//		#endregion

		//		#region Utilities
				static std::wstring GetFilename();

				static std::wstring GetSchemaName();
		//		#endregion
			};
			#endif
		}
	}
}
