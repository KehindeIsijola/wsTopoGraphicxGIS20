#pragma once

using namespace System;

//C# TO C++ CONVERTER NOTE: Forward class declarations:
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/23/2009 10:26:39 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// IDrawnFeature
		/// </summary>
		public interface class IDrawnState
		{


			#pragma region Methods

			#pragma endregion

			#pragma region Properties
			/// <summary>
			/// Gets or sets the integer chunk that this item belongs to.
			/// </summary>
			property int Chunk{int get(); void set(int value);}

			/// <summary>
			/// Gets or sets the scheme category
			/// </summary>
			property IFeatureCategory ^SchemeCategory{IFeatureCategory ^get(); void set(IFeatureCategory ^value);}

			/// <summary>
			/// Gets or sets a boolean, true if this feature is currently selected
			/// </summary>
			property bool IsSelected{bool get(); void set(bool value);}

			/// <summary>
			/// Gets or sets whether this feature is currently being drawn.
			/// </summary>
			property bool IsVisible{bool get(); void set(bool value);}


			#pragma endregion



		};
	}
}
