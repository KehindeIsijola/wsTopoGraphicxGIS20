#pragma once

using namespace System;

#include "ILabelScheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/21/2009 1:35:09 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LabelScheme
		/// </summary>
		public ref class LabelScheme : ILabelScheme
		{
			#pragma region Private Variables

		private:
			[Serialize("Categories")]
			IList<ILabelCategory^> ^_categories;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LabelScheme
			/// </summary>
		public:
			LabelScheme();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Adds a category to the scheme, and also names the category with an integer that has not yet been used.
			/// </summary>
			/// <returns>A new category with a name that has not yet been used</returns>
			virtual ILabelCategory ^AddCategory() sealed;




			/// <summary>
			/// Returns the Copy, but as an object.
			/// </summary>
			/// <returns></returns>
			virtual Object ^Clone() sealed;

			/// <summary>
			/// The individual categories are copied, meaning that the text symbolizers
			/// will be new, and disconnected from the original text symbolizers of this
			/// scheme.  MemberwiseClone is used so that any subclass members appended
			/// to this will be shallow copies unless this method is overridden.
			/// </summary>
			/// <returns>A Duplicate LabelScheme, but with new, duplicated categories and symbolizers</returns>
			virtual LabelScheme ^Copy();
			virtual ILabelScheme ^ILabelScheme_Copy() sealed = ILabelScheme::Copy;
			/// <summary>
			/// Attempts to reduce the integer index representing this categories rank in the 
			/// list.  By doing this, it will be drawn sooner, and therefore subsequent
			/// layers will be drawn on top of this layer, and so it reduces the categories 
			/// priority.  If this collection does not contain the category or it is already
			/// at index 0, this will return false.
			/// </summary>
			/// <param name="category">The ILabelCategory to demote</param>
			/// <returns>Boolean, true if the demotion was successful</returns>
			virtual bool Demote(ILabelCategory ^category) sealed;

			/// <summary>
			/// This attempts to increase the numeric index, which will cause it to be drawn later, 
			/// or higher up on the cue, which means it will be drawn AFTER the previous layers,
			/// and therefore is a higher priority.  If the category does not exist in the collection
			/// or the category is already at the highest value, this returns false.
			/// </summary>
			/// <param name="category">The category to promote if possible.</param>
			/// <returns>Boolean, true if the promotion was successful</returns>
			virtual bool Promote(ILabelCategory ^category) sealed;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the Categories
			/// </summary>
			property IList<ILabelCategory^> ^Categories
			{
				virtual IList<ILabelCategory^> ^get() sealed;
				virtual void set(IList<ILabelCategory^> ^value) sealed;
			}

			#pragma endregion



		};
	}
}
