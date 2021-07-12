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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/11/2009 4:50:16 PM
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
		/// IProjectionCategory
		/// </summary>
		public interface class IProjectionCategory
		{


			#pragma region Properties

			/// <summary>
			/// Gets or sets the main category for this projection
			/// </summary>
			property String ^MainCategory{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the category for this projection
			/// </summary>
			property String ^Category{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the string name
			/// </summary>
			property String ^Name{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the proj4 string that defines this projection
			/// </summary>
			property String ^Proj4String{String ^get(); void set(String ^value);}

			#pragma endregion



		};
	}
}
