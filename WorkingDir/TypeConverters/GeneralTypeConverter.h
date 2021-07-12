#pragma once

#include <string>
#include <any>
#include <typeinfo>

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/1/2008 6:00:50 PM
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
		/// PropertyGridTypeConverter
		/// </summary>
		class GeneralTypeConverter : public StringConverter
		{
			/// <summary>
			/// CanConvertTo
			/// </summary>
			/// <param name="context"></param>
			/// <param name="destinationType"></param>
			/// <returns></returns>
		public:
			bool CanConvertTo(ITypeDescriptorContext *context, std::type_info destinationType) override;

			/// <summary>
			/// 
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <param name="destinationType"></param>
			/// <returns></returns>
			std::any ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType) override;

			/// <summary>
			/// Can convert from
			/// </summary>
			/// <param name="context"></param>
			/// <param name="sourceType"></param>
			/// <returns></returns>
			bool CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType) override;


		};
	}
}
