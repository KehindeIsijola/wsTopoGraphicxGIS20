#pragma once

using namespace System;

#include "../IFeatureScheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class PointCategoryCollection; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/21/2009 9:57:24 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IPointScheme
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid)]
		public interface class IPointScheme : IFeatureScheme
		{

			#pragma region Methods



			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets the list of scheme categories belonging to this scheme.
			/// </summary>
			property PointCategoryCollection ^Categories{PointCategoryCollection ^get(); void set(PointCategoryCollection ^value);}


			#pragma endregion



		};
	}
}
