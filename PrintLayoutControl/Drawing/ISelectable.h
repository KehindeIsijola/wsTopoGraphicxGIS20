#pragma once

#include "Vectors/SelectionModes.h"
#include "C:/TopoGraphicxGIS20/PrintLayoutControl/Geometries/Envelope.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureLayerSelectionEventArgs; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 5/18/2009 2:23:17 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// This supports the FeatureLayer event SelectionChanged, for both groups and feature layers, or 
		/// any other layer that supports both an ISelection and inhertits from IFeatureLayer.
		/// </summary>
		public interface class ISelectable
		{
			#pragma region Events


			/// <summary>
			/// Occurs when the selection changes on this layer.
			/// </summary>
			event EventHandler<FeatureLayerSelectionEventArgs^> ^SelectionChanging;

			/// <summary>
			/// OCcurs after all of the layers have been updated with new selection content.
			/// </summary>
			event EventHandler ^SelectionChanged;

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Removes any members from existing in the selected state
			/// </summary>
			bool virtual ClearSelection(/*[System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);

			/// <summary>
			/// Adds any members found in the specified region to the selected state as long as SelectionEnabled is set to true.
			/// </summary>
			/// <param name="tolerant">The geographic region where selection occurs</param>
			/// <param name="mode">The selection mode</param>
			/// <param name="affectedArea">The envelope affected area</param>
			/// <returns>Boolean, true if any members were added to the selection</returns>
			bool Select(Envelope tolerant, Envelope strict, SelectionModes mode,/* [System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);

			/// <summary>
			/// Inverts the selected state of any members in the specified region.
			/// </summary>
			/// <param name="tolerant">The geographic region to invert the selected state of members</param>
			/// <param name="mode">The selection mode determining how to test for intersection</param>
			/// <param name="affectedArea">The geographic region encapsulating the changed members</param>
			/// <returns>boolean, true if members were changed by the selection process.</returns>
			bool InvertSelection(Envelope tolerant, Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);

			/// <summary>
			/// Removes any members found in the specified region from the selection
			/// </summary>
			/// <param name="tolerant">The geographic region to investigate</param>
			/// <param name="mode">The selection mode to use for selecting items</param>
			/// <param name="affectedArea">The geographic region containing all the shapes that were altered</param>
			/// <returns>Boolean, true if any members were removed from the selection</returns>
			bool UnSelect(Envelope tolerant, Envelope strict, SelectionModes mode, /*[System::Runtime::InteropServices::Out]*/ Envelope ^affectedArea);



			#pragma endregion


			#pragma region Properties

			/// <summary>
			/// Gets or sets the boolean indicating whether this item is actively supporting selection
			/// </summary>
			property bool SelectionEnabled{bool get(); void set(bool value);}


			#pragma endregion

		};
	}
}
