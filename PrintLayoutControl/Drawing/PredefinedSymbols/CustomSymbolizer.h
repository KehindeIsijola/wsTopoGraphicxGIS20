#pragma once

#include "ICustomSymbolizer.h"
#include "SymbolizerTypes.h"
#include "../Category.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Drawing.PredefinedSymbols.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Drawing.CustomSymbolizer version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Drawing.PredefinedSymbols.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/21/2009 4:18:14 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace System::Xml;
using namespace System::Xml::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// This is a custom (predefined) symbolizer which is displayed in the 'Predefined symbol' control.
		/// </summary>
		[Serializable]
		public ref class CustomSymbolizer : ICustomSymbolizer
		{
			#pragma region Private Variables

		private:
			String ^_name;
			String ^_categoryName;
			IFeatureSymbolizer ^_symbolizer;
			SymbolizerTypes _type = safe_cast<SymbolizerTypes>(0);
			String ^_uniqueName;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Constructs a new instance of a custom symbolizer
			/// </summary>
		public:
			CustomSymbolizer();

			/// <summary>
			/// Creates a new instance of CustomSymbolizer
			/// </summary>
			CustomSymbolizer(IFeatureSymbolizer ^symbolizer, String ^uniqueName, String ^name, String ^categoryName);

			#pragma endregion

			#pragma region Methods

		private:
			SymbolizerTypes GetSymbolType(IFeatureSymbolizer ^symbolizer);

			#pragma endregion

			#pragma region Properties

			#pragma endregion


			#pragma region ICustomSymbolizer Members

			/// <summary>
			/// Jiri's code to save to XML
			/// </summary>
			/// <param name="xmlDataSource">The xml data source to load the symbology from</param>
		public:
			virtual void SaveToXml(String ^xmlDataSource) sealed;

			/// <summary>
			/// Jiri's code to load from XML
			/// </summary>
			/// <param name="xmlDataSource">The xml Data source to load the symbology from</param>
			/// <param name="uniqueName">A Unique name for the symbology item</param>
			virtual void LoadFromXml(String ^xmlDataSource, String ^uniqueName) sealed;

			/// <summary>
			/// Jiri's code to load from XML
			/// </summary>
			/// <param name="xmlDataSource">The xml Data source to load the symbology from</param>
			/// <param name="group">The organizational group or category</param>
			/// <param name="name">The string name within the specified group or category</param>
			virtual void LoadFromXml(String ^xmlDataSource, String ^group, String ^name) sealed;

			/// <summary>
			/// Gets or sets the symbolizer for this predifined symbolizer
			/// </summary>
			property IFeatureSymbolizer ^Symbolizer
			{
				virtual IFeatureSymbolizer ^get() sealed;
				virtual void set(IFeatureSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string name for this predefined symbolizer
			/// </summary>
			property String ^Name
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string group for this predefined symbolizer
			/// </summary>
			property String ^Category
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the unique name for this predefined symbolizer.
			/// </summary>
			property String ^UniqueName
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// The type of the symbolizer (point, line, polygon)
			/// </summary>
			property SymbolizerTypes SymbolType
			{
				virtual SymbolizerTypes get() sealed;
			}

			#pragma endregion
		};
	}
}
