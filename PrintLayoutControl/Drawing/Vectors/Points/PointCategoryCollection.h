#pragma once

#include "../../Scheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IPointScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 3:54:49 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// This is simply an alias to make things a tad (though not much) more understandable
		/// </summary>
		public ref class PointCategoryCollection : ChangeEventList<IPointCategory^>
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
			IPointScheme ^_scheme;



			/// <summary>
			/// Ensures that newly added categories can navigate to higher legend items.
			/// </summary>
			/// <param name="item">The newly added legend item.</param>
		protected:
			virtual void OnInclude(IPointCategory ^item) override;

			/// <summary>
			/// Ensures that items are disconnected from parent items when removed from the collection.
			/// </summary>
			/// <param name="item"></param>
			virtual void OnExclude(IPointCategory ^item) override;

			/// <summary>
			/// Overrides the OnCopy method to remove the SelectFeatures handler on the copy
			/// </summary>
			/// <param name="copy"></param>
			virtual void OnCopy(CopyList<IPointCategory^> ^copy) override;

			/// <summary>
			/// Gets or sets the parent scheme.
			/// </summary>
		public:
			property IPointScheme ^Scheme
			{
				IPointScheme ^get();
				void set(IPointScheme ^value);
			}

			/// <summary>
			/// Cycles through all the categories and resets the parent item.
			/// </summary>
		private:
			void UpdateItemParentPointers();

		};
	}
}
