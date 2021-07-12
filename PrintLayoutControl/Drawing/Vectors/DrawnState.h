#pragma once

using namespace System;

#include "IDrawnState.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IDrawnState; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2009 10:11:33 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// DrawFeatures simply group the feature with characteristics like selected and category for easier tracking.
		/// </summary>
		public ref class DrawnState : IDrawnState
		{
			#pragma region Private Variables

		private:
			bool _isSelected = false;
			IFeatureCategory ^_category;
			int _chunk = 0;
			bool _isVisible = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of DrawnState class that helps to narrow down the features to be drawn.
			/// </summary>
		public:
			DrawnState();

			/// <summary>
			/// Creates a new instance of a DrawnState class for subdividing features.
			/// </summary>
			/// <param name="category">A category that the feature belongs to</param>
			/// <param name="selected">Boolean, true if the feature is currently selected</param>
			/// <param name="chunk">An integer chunk that this feature should belong to</param>
			/// <param name="visible">A boolean indicating whether this feature is visible or not</param>
			DrawnState(IFeatureCategory ^category, bool selected, int chunk, bool visible);


			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the scheme category
			/// </summary>
			property IFeatureCategory ^SchemeCategory
			{
				virtual IFeatureCategory ^get() sealed;
				virtual void set(IFeatureCategory ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a boolean, true if this feature is currently selected
			/// </summary>
			property bool IsSelected
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets whether this feature is currently being drawn.
			/// </summary>
			property bool IsVisible
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// Gets or sets the integer chunk that this item belongs to.
			/// </summary>
			property int Chunk
			{
				virtual int get() sealed;
				virtual void set(int value) sealed;
			}

			#pragma endregion

			/// <summary>
			/// Not entirely sure about using these features this way.  It might not work well with interfaces.
			/// </summary>
			/// <returns></returns>
			virtual int GetHashCode() override;


			/// <summary>
			/// Takes any object, but attempts to compare it with values as an IDrawnState.  If it can satisfy
			/// the IDrawnState interface and all the values are the same then this returns true.
			/// </summary>
			/// <param name="obj"></param>
			/// <returns></returns>
			virtual bool Equals(Object ^obj) override;

			/// <summary>
			/// Overrides the standard equal operator 
			/// </summary>
			/// <param name="u"></param>
			/// <param name="v"></param>
			/// <returns></returns>
			static bool operator == (DrawnState ^u, IDrawnState ^v);

			/// <summary>
			/// Overrides the not-equal to operator
			/// </summary>
			/// <param name="u"></param>
			/// <param name="v"></param>
			/// <returns></returns>
			static bool operator != (DrawnState ^u, IDrawnState ^v);
		};
	}
}
