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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/1/2009 3:10:20 PM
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
using namespace System::Drawing::Design;
using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Forms
	{


		/// <summary>
		/// PointFConverter
		/// </summary>
		public ref class Position2DConverter : ExpandableObjectConverter
		{

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointFConverter
			/// </summary>
		public:
			Position2DConverter();

			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// True if the source type is a string
			/// </summary>
			/// <param name="context"></param>
			/// <param name="sourceType"></param>
			/// <returns>Boolean, true if source type is a string</returns>
			virtual bool CanConvertFrom(ITypeDescriptorContext ^context, Type ^sourceType) override;

			/// <summary>
			/// Uses a string to return a new Position2D
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <returns>A String</returns>
			virtual Object ^ConvertFrom(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value) override;

			/// <summary>
			/// Creates a string from the specified Position2D
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <param name="destinationType"></param>
			/// <returns>A Position2D</returns>
			virtual Object ^ConvertTo(ITypeDescriptorContext ^context, System::Globalization::CultureInfo ^culture, Object ^value, Type ^destinationType) override;

			#pragma endregion

		};
	}
}
