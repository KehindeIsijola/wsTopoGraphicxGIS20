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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/27/2009 6:09:24 PM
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
		/// DynamicVisibilityTypeConverter
		/// </summary>
		class DynamicVisibilityTypeConverter : public StringConverter
		{
	//		#region Private Variables

	//		#endregion

	//		#region Constructors

			/// <summary>
			/// Creates a new instance of DynamicVisibilityTypeConverter
			/// </summary>
		public:
			DynamicVisibilityTypeConverter();

	//		#endregion

	//		#region Methods

			/// <summary>
			/// Returns true if we are converting to strings
			/// </summary>
			/// <param name="context"></param>
			/// <param name="destinationType"></param>
			/// <returns></returns>
			bool CanConvertTo(ITypeDescriptorContext *context, std::type_info destinationType) override;

			/// <summary>
			/// Return
			/// </summary>
			/// <param name="context"></param>
			/// <param name="culture"></param>
			/// <param name="value"></param>
			/// <param name="destinationType"></param>
			/// <returns></returns>
			std::any ConvertTo(ITypeDescriptorContext *context, System::Globalization::CultureInfo *culture, std::any value, std::type_info destinationType) override;

			/// <summary>
			/// Returns true if we are converting from boolean
			/// </summary>
			/// <param name="context"></param>
			/// <param name="sourceType"></param>
			/// <returns></returns>
			bool CanConvertFrom(ITypeDescriptorContext *context, std::type_info sourceType) override;

	//		#endregion

	//		#region Properties



	//		#endregion



		};
	}
}
