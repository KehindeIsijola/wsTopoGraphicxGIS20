#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ISelectable; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureLayer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 6/16/2009 5:48:52 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// Extends the ISelectable interface with some overloads that ignore the output affected areas
		/// </summary>
		public ref class SelectableEM sealed abstract
		{

			/// <summary>
			/// Clears the selection, and ignores the affected area.
			/// </summary>
			/// <param name="self">This selectable item</param>
			/// <returns>Boolean, true if members were removed from the selection</returns>
		public:
			static bool ClearSelection(ISelectable ^self);



			/// <summary>
			/// This ignores the affected region and assumes that you want to use a selection based on 
			/// the Intersects selection mode.
			/// </summary>
			/// <param name="self">The ISelectable object</param>
			/// <param name="tolerant">The region where selection should take place</param>
			/// <returns>Boolean, true if the selected state of any members of this item were altered</returns>
			static bool InvertSelection(ISelectable ^self, IEnvelope ^tolerant, IEnvelope ^strict);

			/// <summary>
			/// Inverts the selection state of members that intersect the specified region.
			/// The affected area will be returned.
			/// </summary>
			/// <param name="self">The IFeatureLayer to modify the selection for</param>
			/// <param name="tolerant">The geographic region to modify the selection state for</param>
			/// <param name="affectedArea">The affected area to modify</param>
			/// <returns>Boolean, true if the selection state was modified by this action</returns>
			static bool InvertSelection(IFeatureLayer ^self, IEnvelope ^tolerant, IEnvelope ^strict, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);

			/// <summary>
			/// This ignores the affected region and assumes that you want to use a selection based on
			/// the Intersects selection mode.
			/// </summary>
			/// <param name="self">This ISelectable</param>
			/// <returns>Boolean, true if any items were added to the selection</returns>
			static bool Select(ISelectable ^self, IEnvelope ^tolerant, IEnvelope ^strict);

			/// <summary>
			/// Highlights the values in the specified region, and returns the affected area from the selection,
			/// which should allow for slightly faster drawing in cases where only a small area is changed.
			/// </summary>
			/// <param name="self">The IFeatureLayer from which to select features</param>
			/// <param name="region">The envelope to change</param>
			/// <param name="affectedArea">The geographic envelope of the region impacted by the selection.</param>
			/// <returns>True if any members were added to the current selection.</returns>
			static bool Select(IFeatureLayer ^self, IEnvelope ^tolerant, IEnvelope ^strict, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);

			/// <summary>
			/// This ignores the affected region and assumes that you want to use a selection based on
			/// the Intersects selection mode.
			/// </summary>
			/// <param name="self">This ISelectable</param>
			/// <param name="region">The IEnvelope that is being selected</param>
			/// <returns>Boolean, true if any items were added to the selection</returns>
			static bool UnSelect(ISelectable ^self, IEnvelope ^tolerant, IEnvelope ^strict);

			/// <summary>
			/// Un-highlights or returns the features that intersect with the specified region.  
			/// </summary>
			/// <param name="tolerant">The geographic region to modify</param>
			/// <param name="affectedArea">The geographic envelope that will be visibly impacted by the change</param>
			/// <param name="self">The IFeatureLayer from which to unselect features</param>
			/// <returns>Boolean, true if members were removed from the selection.</returns>
			static bool UnSelect(IFeatureLayer ^self, IEnvelope ^tolerant, IEnvelope ^strict, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea);



		};
	}
}
