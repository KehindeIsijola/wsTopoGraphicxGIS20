#pragma once

#include "IMatchable.h"
#include "IRandomizable.h"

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/29/2009 4:01:00 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IDescriptor
		/// </summary>
		public interface class IDescriptor : IMatchable, IRandomizable, ICloneable
		{


			#pragma region Methods



			/// <summary>
			/// This copies the public descriptor properties from the specified object to
			/// this object.
			/// </summary>
			/// <param name="other">An object that has properties that match the public properties on this object.</param>
			void CopyProperties(Object ^other);

			#pragma endregion





		};
	}
}
