#pragma once

#include "IDrawingFilter.h"
#include "../Category.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IDrawnState; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2009 2:36:26 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// DrawingFilter
		/// </summary>
		public ref class DrawingFilter : IDrawingFilter
		{

			#pragma region Events

			/// <summary>
			/// Occurs after this filter has built its internal list of items.
			/// </summary>
		public:
			virtual event EventHandler ^Initialized;

			#pragma endregion

			#pragma region Private Variables

		private:
			IFeatureScheme ^_scheme;
			bool _isInitialized = false;
			IFeatureList ^_featureList;
			IDictionary<IFeature^, IDrawnState^> ^_drawnStates;
			bool _useCategory = false;
			IFeatureCategory ^_category;
			bool _useChunks = false;
			int _chunk = 0;
			int _chunkSize = 0;
			bool _useSelection = false;
			bool _selected = false;
			bool _useVisibility = false;
			bool _visible = false;
			int _count = 0;
			bool _countIsValid = false;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawingFilter without using any chunks.  The use chunks
			/// value will be false, and sub-categories will not be selected based on the chunk.
			/// </summary>
		public:
			DrawingFilter(IFeatureList ^features, IFeatureScheme ^scheme);

			/// <summary>
			/// Creates a new instance of DrawingFilter, sub-dividing the features into chunks.
			/// regardless of selection or category, chunks simply subdivide the filter
			/// into chunks of equal size.
			/// </summary>
			DrawingFilter(IFeatureList ^features, IFeatureScheme ^scheme, int chunkSize);

		private:
			void Configure(IFeatureList ^features, IFeatureScheme ^scheme);


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Creates a shallow copy
			/// </summary>
			/// <returns>Returns a shallow copy of this object.</returns>
		public:
			virtual Object ^Clone() sealed;

			/// <summary>
			/// This will use the filter expressions on the categories to change the categories for those members.
			/// This means that an item will be classified as the last filter that it qualifies for.
			/// </summary>
			/// <param name="scheme">The scheme of categories to apply to the drawing states</param>
			virtual void ApplyScheme(IFeatureScheme ^scheme) sealed;

			/// <summary>
			/// If UseChunks is true, this uses the index value combined with the chunk size 
			/// to calculate the chunk, and also sets the category to the [0] category and the
			/// selection state to unselected.  This can be overridden in sub-classes to come up 
			/// with a different default state.
			/// </summary>
			/// <param name="index">The integer index to get the default state of</param>
			/// <returns>An IDrawnState</returns>
			virtual IDrawnState ^GetDefaultState(int index);

			/// <summary>
			/// Gets an enumator for cycling through exclusively the features that satisfy all the listed criteria,
			/// including chunk index, selected state, and scheme category. 
			/// </summary>
			/// <returns>An Enumerator for cycling through the values</returns>
			virtual IEnumerator<IFeature^> ^GetEnumerator() sealed;
            
		private:
			void AnonymousMethod1(Object ^drawnState);
            
			Func ^AnonymousMethod2(Object ^drawnState);
            
			Func ^AnonymousMethod3(Object ^drawnState);
            
			Func ^AnonymousMethod4(Object ^drawnState);
            
			Func ^AnonymousMethod5(Object ^drawnState);
		public:
			virtual System::Collections::IEnumerator ^System_Collections_IEnumerable_GetEnumerator() sealed = System::Collections::IEnumerable::GetEnumerator;

			/// <summary>
			/// Invalidates this drawing filter, effectively eliminating all the original
			/// categories, selection statuses, and only keeps the basic chunk size.
			/// </summary>
			virtual void Invalidate() sealed;

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the scheme category to use
			/// </summary>
			property IFeatureCategory ^Category
			{
				virtual IFeatureCategory ^get() sealed;
				virtual void set(IFeatureCategory ^value) sealed;
			}

			/// <summary>
			/// Gets the integer chunk that the filter should use
			/// </summary>
			property int Chunk
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			/// <summary>
			/// Gets or sets the integer size of each chunk.  Setting this to
			/// a new value will cycle through and update the chunk on all
			/// the features.
			/// </summary>
			property int ChunkSize
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}


			/// <summary>
			/// If the drawing state for any features has changed, or else if
			/// the state of any members has changed, this will cycle through
			/// the filter members and cache a new count.  If nothing has
			/// changed, then this will simply return the cached value.
			/// </summary>
			property int Count
			{
				virtual int get() sealed;
			}


			/// <summary>
			/// Gets the default category for the scheme.
			/// </summary>
			property IFeatureCategory ^DefaultCategory
			{
				virtual IFeatureCategory ^get() sealed;
			}

			/// <summary>
			/// Gets the dictionary of drawn states that this drawing filter uses.
			/// </summary>
			property IDictionary<IFeature^, IDrawnState^> ^DrawnStates
			{
				virtual IDictionary<IFeature^, IDrawnState^> ^get() sealed;
			}

			/// <summary>
			/// Gets the underlying list of features that this drawing filter
			/// is ultimately based upon.
			/// </summary>
			property IFeatureList ^FeatureList
			{
				virtual IFeatureList ^get() sealed;
			}

			/// <summary>
			/// If chunks are being used, then this indicates the total count of chunks.
			/// Otherwise, this returns 1 as everything is effectively in one chunk.
			/// </summary>
			property int NumChunks
			{
				virtual int get() sealed;
			}

			/// <summary>
			/// If UseSelection is true, this will get or set the boolean selection state
			/// that will be used to select values.
			/// </summary>
			property bool Selected
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// This uses the feature as the key and attempts to find the specified drawn state
			/// that describes selection, chunk and category.
			/// </summary>
			/// <param name="key">The feature</param>
			/// <remarks>The strength is that if someone inserts a new member or re-orders
			/// the features in the featureset, we don't forget which ones are selected.
			/// The disadvantage is that duplicate features in the same featureset
			/// will cause an exception.</remarks>
			/// <returns></returns>
			property IDrawnState ^default[IFeature^]
			{
				IDrawnState ^get(IFeature ^key);
				void set(IFeature ^key, IDrawnState ^value);
			}

			/// <summary>
			/// This is less direct as it requires searching two indices rather than one, but
			/// allows access to the drawn state based on the feature ID.
			/// </summary>
			/// <param name="index">The integer index in the underlying featureSet.</param>
			/// <returns>The current IDrawnState for the current feature.</returns>
			property IDrawnState ^default[int]
			{
				IDrawnState ^get(int index);
				void set(int index, IDrawnState ^value);
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether the filter should subdivide based on category.
			/// </summary>
			property bool UseCategory
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether we should use the chunk
			/// </summary>
			property bool UseChunks
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean that indicates whether this filter should use the Selected
			/// </summary>
			property bool UseSelection
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the boolean indicating whether or not this feature should be drawn.
			/// </summary>
			property bool UseVisibility
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}
			/// <summary>
			/// Gets or sets a boolean that specifies whether to return visible, or hidden features if UseVisibility is true.
			/// </summary>
			property bool Visible
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}


			#pragma endregion

			#pragma region Protected Method

			/// <summary>
			/// Fires the Initialized Event
			/// </summary>
		protected:
			virtual void OnInitialize();

			#pragma endregion

			#pragma region Event Handlers

			//void features_FeatureRemoved(object sender, FeatureEventArgs e)
			//{
			//    _drawnStates.Remove(e.Feature);
			//}

			//void features_FeatureAdded(object sender, FeatureEventArgs e)
			//{
			//    IDrawnState defaultState = GetDefaultState(_featureList.Count);
			//    _drawnStates.Add(new KeyValuePair<IFeature, IDrawnState>(e.Feature, defaultState));
			//}


			#pragma endregion

			#pragma region Private Methods

			/// <summary>
			/// This block of code actually cycles through the source features, and assigns a default
			/// drawing state to each feature.  I thought duplicate features would be less of a problem
			/// then people re-ordering an indexed list at some point, so for now we are using 
			/// features to index the values.
			/// </summary>
		private:
			void DoInitialize();

			/// <summary>
			/// Updates the chunks, without changing
			/// </summary>
			void UpdateChunks();



			#pragma endregion







		};
	}
}
