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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/18/2009 2:09:24 PM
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

namespace TopoGraphicxGIS
{
	namespace Map
	{


		/// <summary>
		/// DuplicationPreventer
		/// </summary>
		public ref class DuplicationPreventer sealed abstract
		{
		private:
			static constexpr int X = 0;
			static constexpr int Y = 1;

			#pragma region Methods

			/// <summary>
			/// Cycles through the PointF points, where necessary and removes duplicate points 
			/// that are found at the integer level.
			/// </summary>
			/// <param name="points"></param>
			/// <returns></returns>
		public:
			static List<Point^> ^Clean(List<PointF^> ^points);

			/// <summary>
			/// Cleans the list of points by removing duplicates
			/// </summary>
			/// <param name="points"></param>
			/// <returns></returns>
			static List<Point^> ^Clean(List<array<double>^> ^points);

			#pragma endregion


		};
	}
}
