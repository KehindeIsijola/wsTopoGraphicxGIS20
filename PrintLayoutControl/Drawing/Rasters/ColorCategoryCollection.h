#pragma once

using namespace System;

#include "../Scheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IColorCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IColorScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/11/2009 11:54:56 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ColorCategoryCollection
		/// </summary>
		public ref class ColorCategoryCollection : ChangeEventList<IColorCategory^>
		{

		private:
			IColorScheme ^_scheme;


			/// <summary>
			/// Default constructor for the PolygonCategoryCollection class.
			/// </summary>
		public:
			ColorCategoryCollection();

			/// <summary>
			/// Initializes a new PolygonCategoryCollection instance with the supplied scheme.
			/// </summary>
			/// <param name="scheme">The scheme to use ofr this collection.</param>
			ColorCategoryCollection(IColorScheme ^scheme);

			/// <summary>
			/// Ensures that newly added categories can navigate to higher legend items.
			/// </summary>
			/// <param name="item">The newly added legend item.</param>
		protected:
			virtual void OnInclude(IColorCategory ^item) override;






			/// <summary>
			/// Changes the parent item of the specified category
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(IColorCategory ^item) override;


			/// <summary>
			/// Gets or sets the parent scheme for this collection
			/// </summary>
		public:
			[Serialize("Scheme", ConstructorArgumentIndex = 0), ShallowCopy]
			property IColorScheme ^Scheme
			{
				IColorScheme ^get();
				void set(IColorScheme ^value);
			}

			/// <summary>
			/// Updates all of the categories so that they have a parent item that matches the
			/// schemes parent item.
			/// </summary>
			void UpdateItemParentPointers();



		};
	}
}
