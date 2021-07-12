#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The core libraries for the TopoGraphicxGIS 6.0 project.
//
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is TopoGraphicxGIS.dll
//
// The Initial Developer of this Original Code is Ted Dunsford. Created in February, 2008.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;
using namespace System::Collections::Generic;
using namespace System::Text;

namespace TopoGraphicxGIS
{
	namespace Data
	{
		/// <summary>
		/// A public interface definition for a single row of values that should be supported
		/// by any of the generic data row types.
		/// </summary>
		public interface class IValueRow
		{
			/// <summary>
			/// Gets or sets the value in the position of column.
			/// </summary>
			/// <param name="cell">The 0 based integer column index to access on this row.</param>
			/// <returns>An object reference to the actual data value, which can be many types.</returns>
			property double default[int]{double get(int cell); void set(int cell, double value);}



		};
	}
}
