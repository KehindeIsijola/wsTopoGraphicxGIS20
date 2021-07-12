#pragma once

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/24/2009 4:57:39 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace TopoGraphicxGIS::Data;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IDrawingFilter
		/// </summary>
		public interface class IDrawingFilter : IEnumerable<IFeature^>, ICloneable
		{
			/// <summary>
			/// Occurs after this filter has built its internal list of items.
			/// </summary>
			event EventHandler ^Initialized;

			#pragma region Methods

			/// <summary>
			/// This will set all values to the default (0) category.  Then, it will use the filter
			/// expressions on the remaining categories to change the categories for those members.
			/// This means that an item will be classified as the last filter that it qualifies for.
			/// </summary>
			/// <param name="scheme">The scheme of categories to apply to the drawing states</param>
			void ApplyScheme(IFeatureScheme ^scheme);

			/// <summary>
			/// Invalidates this drawing filter, forcing a re-creation
			/// of the entire dictionary from the source featureset.
			/// This should only be done if changes are made to the
			/// feature list while SuspendChanges on the list is true.
			/// </summary>
			void Invalidate();



			/// <summary>
			/// If UseChunks is true, this uses the index value combined with the chunk size 
			/// to calculate the chunk, and also sets the category to the [0] category and the
			/// selection state to unselected.  This can be overridden in sub-classes to come up 
			/// with a different default state.
			/// </summary>
			/// <param name="index">The integer index to get the default state of</param>
			/// <returns>An IDrawnState</returns>
			IDrawnState ^GetDefaultState(int index);

			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the scheme category to use
			/// </summary>
			property IFeatureCategory ^Category{IFeatureCategory ^get(); void set(IFeatureCategory ^value);}

			/// <summary>
			/// Gets the integer chunk that the filter should use
			/// </summary>
			property int Chunk{int get(); void set(int value);}

			/// <summary>
			/// Gets or sets the integer size of each chunk.  Setting this to
			/// a new value will cycle through and update the chunk on all
			/// the features.
			/// </summary>
			property int ChunkSize{int get(); void set(int value);}

			/// <summary>
			/// If the drawing state for any features has changed, or else if
			/// the state of any members has changed, this will cycle through
			/// the filter members and cache a new count.  If nothing has
			/// changed, then this will simply return the cached value.
			/// </summary>
			property int Count{int get();}



			/// <summary>
			/// Gets the default category for the scheme.
			/// </summary>
			property IFeatureCategory ^DefaultCategory{IFeatureCategory ^get();}

			/// <summary>
			/// Gets the dictionary of drawn states that this drawing filter uses.
			/// </summary>
			property IDictionary<IFeature^, IDrawnState^> ^DrawnStates{IDictionary<IFeature^, IDrawnState^> ^get();}

			/// <summary>
			/// Gets the underlying list of features that this drawing filter
			/// is ultimately based upon.
			/// </summary>
			property IFeatureList ^FeatureList{IFeatureList ^get();}

			/// <summary>
			/// If chunks are being used, then this indicates the total count of chunks.
			/// Otherwise, this returns 1 as everything is effectively in one chunk.
			/// </summary>
			property int NumChunks{int get();}

			/// <summary>
			/// If UseSelection is true, this will get or set the boolean selection state
			/// that will be used to select values.
			/// </summary>
			property bool Selected{bool get(); void set(bool value);}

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
			property IDrawnState ^default[IFeature^]{IDrawnState ^get(IFeature ^key); void set(IFeature ^key, IDrawnState ^value);}

			/// <summary>
			/// This is less direct as it requires searching two indices rather than one, but
			/// allows access to the drawn state based on the feature ID.
			/// </summary>
			/// <param name="index">The integer index in the underlying featureSet.</param>
			/// <returns>The current IDrawnState for the current feature.</returns>
			property IDrawnState ^default[int]{IDrawnState ^get(int index); void set(int index, IDrawnState ^value);}

			/// <summary>
			/// Gets or sets a boolean that indicates whether we should use the chunk
			/// </summary>
			property bool UseChunks{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets a boolean that indicates whether this filter should use the Selected
			/// </summary>
			property bool UseSelection{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets a boolean that indicates whether the filter should subdivide based on category.
			/// </summary>
			property bool UseCategory{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets a boolean that indicates whether the filter should consider the IsVisible property
			/// </summary>
			property bool UseVisibility{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets a boolean that specifies whether to return visible, or hidden features if UseVisibility is true.
			/// </summary>
			property bool Visible{bool get(); void set(bool value);}



			#pragma endregion

		};
	}
}
