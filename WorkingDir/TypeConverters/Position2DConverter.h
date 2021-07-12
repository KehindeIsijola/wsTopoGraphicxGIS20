#pragma once

#include <string>
#include <vector>
#include <stdexcept>
#include <any>
#include <typeinfo>
#include "stringhelper.h"

//********************************************************************************************************
// Product Name: MapWindow.dll Alpha
// Description:  The basic module for MapWindow version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from MapWindow.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/1/2009 3:10:20 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace MapWindow;
using namespace MapWindow::Main;
using namespace MapWindow::Data;
using namespace MapWindow::Drawing;
using namespace MapWindow::Geometries;
namespace MapWindow
{
	namespace Forms
	{


		/// <summary>
		/// PointFConverter
		/// </summary>
		class Position2DConverter : public ExpandableObjectConverter
		{

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of PointFConverter
			/// </summary>
		public:
			Position2DConverter();

	//		#endregion


	//		#region Protected Methods

			/// <summary>
			/// True if the source type is a string
			/// </summary>
			/// <param name="context"></param>
			/// <param name="sourceType"></param>
			/// <returns>Boolean, true if source type is a string</returns>
			bool CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType) override;

			/// <summary>
			/// Uses a string to return a new Position2D
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <returns>A String</returns>
			std::any ConvertFrom(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value) override;

			/// <summary>
			/// Creates a string from the specified Position2D
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <param name="destinationType"></param>
			/// <returns>A Position2D</returns>
			std::any ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType) override;

	//		#endregion

		};
	}
}
