#pragma once

#include "../../ILegendItem.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabel; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/18/2008 9:25:46 AM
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
	namespace Drawing
	{


		/// <summary>
		/// ITextSymbolGroup
		/// </summary>
		public interface class ITextSymbolGroup : ILegendItem
		{
			#pragma region Methods

			/// <summary>
			/// Add a new integer into this group.
			/// </summary>
			/// <param name="label">The label to be added to the group.</param>
			/// <returns>Boolean, false if the integer was already in this group.</returns>
			bool Add(ILabel ^label);


			/// <summary>
			/// Removes all the selected indices and returns them to the regular indices.
			/// This returns a list of integer indices for the labels that were changed.
			/// </summary>
			IList<int> ^Clear();

			/// <summary>
			/// Selects a single label 
			/// </summary>
			/// <param name="label">The integer label to select</param>
			void Select(int label);

			 /// <summary>
			/// Unselect a single label in this group.
			/// </summary>
			/// <param name="label">The integer label</param>
			void UnSelect(int label);

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the text symbolizer for this group of labels
			/// </summary>
			property ILabelSymbolizer ^Symbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the list of regular labels based on their index in the actual list of labels
			/// </summary>
			property IList<int> ^RegularLabels{IList<int> ^get(); void set(IList<int> ^value);}

			/// <summary>
			/// Gets or sets the list of selected labels based on their index in the actual list of labels
			/// </summary>
			property IList<int> ^SelectedLabels{IList<int> ^get(); void set(IList<int> ^value);}

			/// <summary>
			/// Gets or sets the set of symbolic characteristics that should be used for drawing selected labels.
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}



			#pragma endregion



		};
	}
}
