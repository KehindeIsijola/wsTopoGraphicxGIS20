#pragma once

using namespace System;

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 8/27/2008 8:28:18 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::ComponentModel;
namespace TopoGraphicxGIS
{
	namespace Geometries
	{


		/// <summary>
		/// ISize interface for expressing a length in the X, Y or Z directions
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class ISize
		{

			#pragma region Properties

			/// <summary>
			/// Gets or sets the size in the x direction or longitude
			/// </summary>
			property double XSize{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets the size in the y direction or latitude
			/// </summary>
			property double YSize{double get(); void set(double value);}

			/// <summary>
			/// Gets or sets the size in the z direction or altitude
			/// </summary>
			property double ZSize{double get(); void set(double value);}


			#pragma endregion



		};
	}
}
