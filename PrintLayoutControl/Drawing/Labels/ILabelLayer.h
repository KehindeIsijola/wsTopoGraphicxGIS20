#pragma once

using namespace System;

#include "../ILayer.h"
#include "../Vectors/FeatureLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelScheme; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 10:17:01 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ILabelLayer
		/// </summary>
		public interface class ILabelLayer : ILayer
		{


			#pragma region Methods



			 /// <summary>
			/// Clears the current selection, reverting the geometries back to their
			/// normal colors.
			/// </summary>
			void ClearSelection();


			/// <summary>
			/// Expression creates the labels based on the given string expression.  Field names in 
			/// square brackets will be replaced by the values for those fields in the FeatureSet.
			/// </summary>
			void CreateLabels();


			/// <summary>
			/// Invalidates any cached content for this layer.
			/// </summary>
			void Invalidate(); new

			/// <summary>
			/// Highlights the values from a specified region.  This will not unselect any members,
			/// so if you want to select a new region instead of an old one, first use ClearSelection.
			/// This is the default selection that only tests the anchorpoint, not the entire label.
			/// </summary>
			/// <param name="region">An IEnvelope showing a 3D selection box for intersection testing.</param>
			/// <returns>True if any members were added to the current selection.</returns>
			bool Select(IEnvelope ^region);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the featureSet that defines the text for the labels on this layer.
			/// </summary>
			property IFeatureSet ^FeatureSet{IFeatureSet ^get(); void set(IFeatureSet ^value);}

			/// <summary>
			/// Gets or sets an optional layer to link this layer to.  If this is specified, then drawing will
			/// be associated with this layer. 
			/// </summary>
			property IFeatureLayer ^FeatureLayer{IFeatureLayer ^get(); void set(IFeatureLayer ^value);}



			/// <summary>
			/// Gets or sets the symbology
			/// </summary>
			property ILabelScheme ^Symbology{ILabelScheme ^get(); void set(ILabelScheme ^value);}

			/// <summary>
			/// Gets or sets the selection symbolizer from the first TextSymbol group.
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the regular symbolizer from the first TextSymbol group.
			/// </summary>
			property ILabelSymbolizer ^Symbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}

			#pragma endregion



		};
	}
}
