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
// The Initial Developer of this Original Code is Ted Dunsford. Created 7/13/2009 10:26:47 AM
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

namespace TopoGraphicxGIS
{
	namespace Projections
	{


		/// <summary>
		/// EsriString
		/// </summary>
		public interface class IEsriString
		{

			#pragma region Methods

			/// <summary>
			/// Writes the value in the format that it would appear in within a prj file
			/// </summary>
			/// <returns>The a nested portion of the total esri string.</returns>
			String ^ToEsriString();

			/// <summary>
			/// This reads the string and attempts to parse the relavent values.
			/// </summary>
			/// <param name="esriString">The string to read</param>
			void ReadEsriString(String ^esriString);




			#pragma endregion

			#pragma region Properties



			#pragma endregion



		};
	}
}
