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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/31/2009 2:16:31 PM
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
using namespace System::ComponentModel;
using namespace System::Drawing::Design;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// CategoryCollectionConverter
		/// </summary>
		public ref class CategoryCollectionConverter : CollectionConverter
		{
			#pragma region Private Variables

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CategoryCollectionConverter
			/// </summary>
		public:
			CategoryCollectionConverter();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Converts the collection to a string
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <param name="destinationType"></param>
			/// <returns></returns>
			virtual Object ^ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType) override;

			/// <summary>
			/// Determines how to convert from an interface
			/// </summary>
			/// <param name="context"></param>
			/// <param name="sourceType"></param>
			/// <returns></returns>
			virtual bool CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType) override;

			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
