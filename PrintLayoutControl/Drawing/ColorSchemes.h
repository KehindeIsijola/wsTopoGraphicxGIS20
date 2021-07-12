#pragma once

using namespace System;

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
// The Original Code is from TopoGraphicxGIS.dll version 6.0
//
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2008 12:57:15 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Drawing
	{
		/// <summary>
		/// RasterColorSchemes
		/// </summary>
		public enum class ColorSchemes
		{
			/// <summary>
			/// DeadSea
			/// </summary>
			DeadSea,
			/// <summary>
			/// Desert
			/// </summary>
			Desert,
			/// <summary>
			/// Fall Leaves
			/// </summary>
			FallLeaves,
			/// <summary>
			/// Glacier
			/// </summary>
			Glaciers,
			/// <summary>
			/// Highway
			/// </summary>
			Highway,
			/// <summary>
			/// Meadow
			/// </summary>
			Meadow,
			/// <summary>
			/// Summer Mountains
			/// </summary>
			Summer_Mountains,
			/// <summary>
			/// Valley Fires
			/// </summary>
			Valley_Fires
		};
	}
}
