#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFilterCollection; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 3/24/2009 8:43:21 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FilterCollectionEM
		/// </summary>
		public ref class FilterCollectionEM sealed abstract
		{

			#pragma region Methods

			/// <summary>
			/// Adds all the features in the specified range.  This will throw an exception if the
			/// the features are not already in the feature list, since this is simply trying 
			/// to select those features.
			/// </summary>
			/// <param name="self">The IFilterCollection to add the range to</param>
			/// <param name="features">The features being selected.</param>
		public:
			static void AddRange(IFilterCollection ^self, IEnumerable<IFeature^> ^features);

			/// <summary>
			/// This uses extent checking (rather than full polygon intersection checking).  It will add
			/// any members that are either contained by or intersect with the specified region
			/// depending on the SelectionMode property.  The order of operation is the region
			/// acting on the feature, so Contains, for instance, would work with points.
			/// </summary>
			/// <param name="self"></param>
			/// <param name="region"></param>
			/// <returns>True if any item was actually added to the collection</returns>
			static bool AddRegion(IFilterCollection ^self, IEnvelope ^region);

			/// <summary>
			/// Removes the entire list of features
			/// </summary>
			/// <param name="self">The IFilterCollection to remove the range from</param>
			/// <param name="features">The enumerable collection of IFeatures.</param>
			static void RemoveRange(IFilterCollection ^self, IEnumerable<IFeature^> ^features);


			/// <summary>
			/// Tests each member currently in the selected features based on 
			/// the SelectionMode.  If it passes, it will remove the feature from
			/// the selection.
			/// </summary>
			/// <param name="self">The IFilterCollection that this should be applied to</param>
			/// <param name="region">The geographic region to remove</param>
			/// <returns>Boolean, true if the collection was changed</returns>
			static bool RemoveRegion(IFilterCollection ^self, IEnvelope ^region);


			#pragma endregion


		};
	}
}
