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
		/// An inteface specification for any of the multiple types of IDataBlock.
		/// </summary>
		public interface class IValueGrid
		{
			/// <summary>
			/// Gets or sets a value at the 0 row, 0 column index.
			/// </summary>
			/// <param name="row">The 0 based vertical row index from the top</param>
			/// <param name="column">The 0 based horizontal column index from the left</param>
			/// <returns>An object reference to the actual value in the data member.</returns>
			property double default[int, int]{double get(int row, int column); void set(int row, int column, double value);}

			/// <summary>
			/// Boolean, gets or sets the flag indicating if the values have been changed
			/// since the last time this flag was set to false.
			/// </summary>
			property bool Updated{bool get(); void set(bool value);}



		};
	}
}
