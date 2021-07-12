#pragma once

using namespace System;

#include "../Changeable.h"
#include "IFilterCollection.h"
#include "FilterTypes.h"
#include "SelectionModes.h"
#include "../Category.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IDrawingFilter; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2009 5:19:07 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System::Collections::Generic;
using namespace System::Diagnostics;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FilterCollection
		/// </summary>
		public ref class FilterCollection : Changeable, IFilterCollection
		{


			#pragma region Private Variables

		private:
			initonly IDrawingFilter ^_filter;
			bool _useCategory = false;
			bool _useSelection = false;
			bool _useChunks = false;
			bool _useVisibility = false;
			FilterTypes _activeType = safe_cast<FilterTypes>(0);
			bool _visible = false;
			IFeatureCategory ^_category;
			bool _selected = false;
			int _chunk = 0;
			bool _isReadOnly = false;
			SelectionModes _selectionMode = safe_cast<SelectionModes>(0);
			IEnvelope ^_envelope;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FilterCollection, where the current state of the filter is
			/// recorded as the kind of "collection" that this item belongs to.  The filter can be
			/// altered later, and this will retain the original state.
			/// </summary>
		public:
			FilterCollection(IDrawingFilter ^inFilter, FilterTypes activeType);

			/// <summary>
			/// 
			/// </summary>
			/// <param name="inFilter"></param>
			/// <param name="activeType"></param>
			/// <param name="isReadOnly"></param>
			FilterCollection(IDrawingFilter ^inFilter, FilterTypes activeType, bool isReadOnly);

		private:
			void Configure();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Adding a feature state sets the drawing state of the item to be 
			/// </summary>
			/// <param name="item">The item to add to this category</param>
			/// <exception cref="ReadOnlyException">Occurs if this list is set to read-only in the constructor</exception>
		public:
			virtual void Add(IFeature ^item) sealed;





			/// <summary>
			/// This uses extent checking (rather than full polygon intersection checking).  It will add
			/// any members that are either contained by or intersect with the specified region
			/// depending on the SelectionMode property.  The order of operation is the region
			/// acting on the feature, so Contains, for instance, would work with points.
			/// </summary>
			/// <param name="region"></param>
			/// <param name="affectedArea">The affected area of this addition</param>
			/// <returns>True if any item was actually added to the collection</returns>
			virtual bool AddRegion(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) sealed;

			/// <summary>
			/// This cycles through all the members in the current grouping and re-sets the current category
			/// back to the default setting.  In other words, if the active type is selection, then this
			/// will unselect all the features, but won't adjust any of the other categories.
			/// </summary>
			/// <exception cref="ReadOnlyException">Occurs if this list is set to read-only in the constructor</exception>
			virtual void Clear() sealed;

			/// <summary>
			/// Tests to see if the item is contained in this collection.
			/// </summary>
			/// <param name="item"></param>
			/// <returns></returns>
			virtual bool Contains(IFeature ^item) sealed;

			/// <summary>
			/// Copies each of the members of this group to the specified array
			/// </summary>
			/// <param name="array"></param>
			/// <param name="arrayIndex"></param>
			virtual void CopyTo(array<IFeature^> ^array_Renamed, int arrayIndex) sealed;

			/// <summary>
			/// Gets the enumerator for this collection.
			/// </summary>
			/// <returns></returns>
			virtual IEnumerator<IFeature^> ^GetEnumerator() sealed;
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;


			/// <summary>
			/// Removes the specified item from the subset of this classification if that category is used.
			/// Selected -> !Selected
			/// Category[>0] -> Category[0]
			/// Category[0] -> Null
			/// Visible -> !Visible
			/// Chunk -> -1  or basically a chunk index that is never drawn.
			/// </summary>
			/// <param name="item">The item to change the drawing state of</param>
			/// <returns>Boolean, false if the item does not match the current grouping</returns>
			/// <exception cref="ReadOnlyException">Occurs if this list is set to read-only in the constructor</exception>
			virtual bool Remove(IFeature ^item) sealed;





			/// <summary>
			/// Tests each member currently in the selected features based on 
			/// the SelectionMode.  If it passes, it will remove the feature from
			/// the selection.
			/// </summary>
			/// <param name="region">The geographic region to remove</param>
			/// <param name="affectedArea">A geographic area that was affected by this change.</param>
			/// <returns>Boolean, true if the collection was changed</returns>
			virtual bool RemoveRegion(IEnvelope ^region, [System::Runtime::InteropServices::Out] IEnvelope ^%affectedArea) sealed;


			/// <summary>
			/// As an example, choosing myFeatureLayer.SelectedFeatures.ToFeatureSet creates a new set.
			/// </summary>
			/// <returns>An in memory featureset that has not yet been saved to a file in any way.</returns>
			virtual FeatureSet ^ToFeatureSet() sealed;

			/// <summary>
			/// Exports the members of this collection as a list of IFeature.
			/// </summary>
			/// <returns>A List of IFeature</returns>
			virtual List<IFeature^> ^ToList() sealed;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Collections can be nested, but for instance if you have gone into category[2].SelectedFeatures and want to 
			/// remove an item, then we would expect it to show up in Category[2].UnSelectedFeatures, not in
			/// Category[0].UnselectedFeatures.  So while add necessarilly acts on every filter constraint, remove or clear only
			/// operates on the most intimate.  The ActiveType records which criteria that is.
			/// </summary>
			property FilterTypes ActiveType
			{
				FilterTypes get();
			protected:
				void set(FilterTypes value);
			}

			/// <summary>
			/// This cycles through the entire enumeration, so don't access this in every loop.
			/// </summary>
			property int Count
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// Gets the envelope that represents the features in this collection.
			/// If the collection changes, this will be invalidated automatically,
			/// and the next envelope request will re-calcualte the envelope.
			/// </summary>
			property IEnvelope ^Envelope
			{
				virtual IEnvelope ^get() sealed;
			protected:
				virtual void set(IEnvelope ^value) sealed;

			}

			/// <summary>
			/// Gets the drawing filter used by this collection.
			/// </summary>
			property IDrawingFilter ^Filter
			{
				IDrawingFilter ^get();
			}





			/// <summary>
			/// Gets the feature list of underlying features that the filter is using
			/// </summary>
		protected:
			property IFeatureList ^FeatureList
			{
				IFeatureList ^get();
			}

			/// <summary>
			/// Gets whether or not this collection can be edited with add, remove, or clear.
			/// </summary>
		public:
			property bool IsReadOnly
			{
				virtual bool get() sealed;
			protected:
				virtual void set(bool value) sealed;
			}




			#pragma endregion

			// The idea is that once a collection is established, its parameters don't change.
			// However sub-classes need to be able to tweak these to their choosing.
			#pragma region Read Only Properties

			/// <summary>
			/// Gets or sets the scheme category to use
			/// </summary>
			property IFeatureCategory ^Category
			{
				IFeatureCategory ^get();
			protected:
				void set(IFeatureCategory ^value);
			}

			/// <summary>
			/// Gets the integer chunk that the filter should use
			/// </summary>
			property int Chunk
			{
				int get();
			protected:
				void set(int value);
			}


			/// <summary>
			/// If UseSelection is true, this will get or set the boolean selection state
			/// that will be used to select values.
			/// </summary>
			property bool Selected
			{
				bool get();
			protected:
				void set(bool value);
			}


			/// <summary>
			/// Gets or sets the selection mode to use when Adding or Removing features
			/// from a specified envelope region.
			/// </summary>
			property SelectionModes SelectionMode
			{
				virtual SelectionModes get() sealed;
				virtual void set(SelectionModes value) sealed;
			}


			/// <summary>
			/// Gets or sets a boolean that indicates whether the filter should subdivide based on category.
			/// </summary>
			property bool UseCategory
			{
				bool get();
			protected:
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether we should use the chunk
			/// </summary>
			property bool UseChunks
			{
				bool get();
			protected:
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether this filter should use the Selected
			/// </summary>
			property bool UseSelection
			{
				bool get();
			protected:
				void set(bool value);
			}

			/// <summary>
			/// Gets or sets the boolean indicating whether or not this feature should be drawn.
			/// </summary>
			property bool UseVisibility
			{
				bool get();
			protected:
				void set(bool value);
			}
			/// <summary>
			/// Gets or sets a boolean that specifies whether to return visible, or hidden features if UseVisibility is true.
			/// </summary>
			property bool Visible
			{
				bool get();
			protected:
				void set(bool value);
			}



			#pragma endregion


			#pragma region Protected Methods

			/// <summary>
			/// When changes occur, this invalidates the cached envelope
			/// </summary>
			virtual void OnChanged() override;


			#pragma endregion

		private:
			IEnvelope ^GetEnvelope();

			void SetFilter();


		};
	}
}
