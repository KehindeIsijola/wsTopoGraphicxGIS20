#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.dll Alpha
// Description:  The basic module for TopoGraphicxGIS version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/  Alternately, you can access an earlier version of this content from
// the Net Topology Suite, which is protected by the GNU Lesser Public License
// http://www.gnu.org/licenses/lgpl.html and the sourcecode for the Net Topology Suite
// can be obtained here: http://sourceforge.net/projects/nts.
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from the Net Topology Suite
//
// The Initial Developer to integrate this code into TopoGraphicxGIS 6.0 is Ted Dunsford.
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************
using namespace System;

namespace TopoGraphicxGIS
{
	namespace Analysis
	{
		namespace Topology
		{
			namespace Utilities
			{
				/// <summary>
				/// 
				/// </summary>
				public ref class HexConverter
				{
					/// <summary>
					/// Only static methods!
					/// </summary>
				private:
					HexConverter();

					/// <summary>
					/// Convert the given numeric value (passed as string) of the base specified by <c>baseIn</c>
					/// to the value specified by <c>baseOut</c>.
					/// </summary>
					/// <param name="valueIn">Numeric value to be converted, as string.</param>
					/// <param name="baseIn">Base of input value.</param>
					/// <param name="baseOut">Base to use for conversion.</param>
					/// <returns>Converted value, as string.</returns>
				public:
					static String ^ConvertAny2Any(String ^valueIn, int baseIn, int baseOut);
				};
			}
		}
	}
}
