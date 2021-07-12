#pragma once

#include "../../Scheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPolygonScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/26/2009 2:54:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// This is simply an alias to make things a tad (though not much) more understandable
		/// </summary>
		public ref class PolygonCategoryCollection : ChangeEventList<IPolygonCategory^>
		{
			/// <summary>
			/// Occurs when a category indicates that its filter expression should be used
			/// to select its members.
			/// </summary>
		public:
			event EventHandler<ExpressionEventArgs^> ^SelectFeatures;


			/// <summary>
			/// Instructs the parent layer to select features matching the specified expression
			/// </summary>
			/// <param name="e">The event args</param>
			/// <param name="sender">The object sender</param>
		protected:
			virtual void OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e);


		private:
			IPolygonScheme ^_scheme;


			/// <summary>
			/// Default constructor for the PolygonCategoryCollection class.
			/// </summary>
		public:
			PolygonCategoryCollection();

			/// <summary>
			/// Initializes a new PolygonCategoryCollection instance with the supplied scheme.
			/// </summary>
			/// <param name="scheme">The scheme to use ofr this collection.</param>
			PolygonCategoryCollection(IPolygonScheme ^scheme);

			/// <summary>
			/// Ensures that newly added categories can navigate to higher legend items.
			/// </summary>
			/// <param name="item">The newly added legend item.</param>
		protected:
			virtual void OnInclude(IPolygonCategory ^item) override;

			/// <summary>
			/// Overrides the copy behavior to remove the now unnecessary SelecTFeatures event handler.
			/// </summary>
			/// <param name="copy"></param>
			virtual void OnCopy(CopyList<IPolygonCategory^> ^copy) override;




			/// <summary>
			/// Changes the parent item of the specified category
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(IPolygonCategory ^item) override;


			/// <summary>
			/// Gets or sets the parent scheme for this collection
			/// </summary>
		public:
			[Serialize("Scheme", ConstructorArgumentIndex = 0), ShallowCopy]
			property IPolygonScheme ^Scheme
			{
				IPolygonScheme ^get();
				void set(IPolygonScheme ^value);
			}


		private:
			void UpdateItemParentPointers();


		};
	}
}
