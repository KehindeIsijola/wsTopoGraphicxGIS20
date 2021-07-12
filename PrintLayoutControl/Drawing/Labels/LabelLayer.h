#pragma once

#include "../Layer.h"
#include "ILabelLayer.h"
#include "../Vectors/FeatureLayer.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureChangeArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureChangeEnvelopeArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureLayer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabel; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelScheme; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class LabelDrawState; } }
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
// The Initial Developer of this Original Code is Ted Dunsford. Created 11/17/2008 8:35:34 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
using namespace System::Diagnostics;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LabelLayer
		/// </summary>
		public ref class LabelLayer : Layer, ILabelLayer
		{
			#pragma region Events

			/// <summary>
			/// Occurs after the selection has been cleared
			/// </summary>
		public:
			event EventHandler<FeatureChangeArgs^> ^SelectionCleared;

			/// <summary>
			/// Occurs after the selection is updated by the addition of new members
			/// </summary>
			event EventHandler<FeatureChangeEnvelopeArgs^> ^SelectionExtended;


			#pragma endregion

			#pragma region Private Variables

		private:
			IFeatureSet ^_featureSet;
			IFeatureLayer ^_featureLayer;
			IList<ILabel^> ^_labels;
			[Serialize("Symbology")]
			ILabelScheme ^_symbology;
			Dictionary<IFeature^, LabelDrawState^> ^_drawnStates;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LabelLayer
			/// </summary>
		public:
			LabelLayer();

			/// <summary>
			/// Creates a new layer that uses the attributes from the given featureSet
			/// </summary>
			/// <param name="inFeatureSet"></param>
			LabelLayer(IFeatureSet ^inFeatureSet);

			/// <summary>
			/// Creates a new label layer based on the features in the 
			/// </summary>
			/// <param name="inFeatureLayer"></param>
			LabelLayer(IFeatureLayer ^inFeatureLayer);

		private:
			void Configure();


			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Clears the current selection, reverting the geometries back to their
			/// normal colors.
			/// </summary>
		public:
			virtual void ClearSelection() sealed;


			/// <summary>
			/// This builds the _drawnStates based on the current label scheme.
			/// </summary>
			virtual void CreateLabels();



			///// <summary>
			///// This creates labels based on a single field without any other modifying text.
			///// </summary>
			///// <param name="fieldIndex">The integer column index in the datatable.</param>
			//public virtual void CreateLabels(int fieldIndex)
			//{
			//    SymbolGroups = new TextSymbolGroupCollection();
			//    ITextSymbolGroup sg = new TextSymbolGroup();
			//    SymbolGroups.Add(sg);
			//    _labels = new List<ILabel>();
			//    if (_featureSet.DataTable == null)
			//    {
			//        _featureSet.FillAttributes(); // load attributes the first time they are needed, not at the first load
			//    }
			//    DataTable dt = _featureSet.DataTable;
			//    if (dt.Columns.Count > fieldIndex && fieldIndex >= 0)
			//    {
			//        for (int row = 0; row < dt.Rows.Count; row++)
			//        {
			//            object value = dt.Rows[row][fieldIndex];
			//            string text = value as string;
			//            if(text == null)text = value.ToString();
			//            MapLabel ml = new MapLabel(text, _featureSet.Features[row].Envelope.Center(), Symbolizer);
			//            ml.Index = _labels.Count;
			//            sg.Add(ml);
			//            _labels.Add(ml);
			//        }
			//    }
			//}



			/// <summary>
			/// Highlights the values from a specified region.  This will not unselect any members,
			/// so if you want to select a new region instead of an old one, first use ClearSelection.
			/// This is the default selection that only tests the anchorpoint, not the entire label.
			/// </summary>
			/// <param name="region">An IEnvelope showing a 3D selection box for intersection testing.</param>
			/// <returns>True if any members were added to the current selection.</returns>
			virtual bool Select(IEnvelope ^region) sealed;

			/// <summary>
			/// Removes the features in the given region 
			/// </summary>
			/// <param name="region">the geographic region to remove the feature from the selection on this layer</param>
			/// <returns>Boolean true if any features were removed from the selection.</returns>
			bool UnSelect(IEnvelope ^region);


			#pragma endregion

			#pragma region Properties



			/// <summary>
			/// Gets or sets the dictionary that quickly identifies the category for
			/// each label.
			/// </summary>
			[ShallowCopy]
			property Dictionary<IFeature^, LabelDrawState^> ^DrawnStates
			{
				Dictionary<IFeature^, LabelDrawState^> ^get();
				void set(Dictionary<IFeature^, LabelDrawState^> ^value);
			}



			/// <summary>
			/// Gets or sets the featureSet that defines the text for the labels on this layer.
			/// </summary>
			[ShallowCopy]
			property IFeatureSet ^FeatureSet
			{
				virtual IFeatureSet ^get() sealed;
				virtual void set(IFeatureSet ^value) sealed;
			}

			/// <summary>
			/// Gets or sets an optional layer to link this layer to.  If this is specified, then drawing will
			/// be associated with this layer.  This also updates the FeatureSet property.
			/// </summary>
			[ShallowCopy]
			property IFeatureLayer ^FeatureLayer
			{
				virtual IFeatureLayer ^get() sealed;
				virtual void set(IFeatureLayer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets a valid IList of ILabels.  This can just be a List of labels, but allows for
			/// custom list development later.
			/// </summary>
			property IList<ILabel^> ^Labels
			{
				IList<ILabel^> ^get();
				void set(IList<ILabel^> ^value);
			}

			/// <summary>
			/// Gets or sets the labeling scheme as a collection of categories.
			/// </summary>
			property ILabelScheme ^Symbology
			{
				virtual ILabelScheme ^get() sealed;
				virtual void set(ILabelScheme ^value) sealed;
			}



			/// <summary>
			/// Gets or sets the selection symbolizer from the first TextSymbol group.
			/// </summary>
			[ShallowCopy]
			property ILabelSymbolizer ^SelectionSymbolizer
			{
				virtual ILabelSymbolizer ^get() sealed;
				virtual void set(ILabelSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the regular symbolizer from the first TextSymbol group.
			/// </summary>
			[ShallowCopy]
			property ILabelSymbolizer ^Symbolizer
			{
				virtual ILabelSymbolizer ^get() sealed;
				virtual void set(ILabelSymbolizer ^value) sealed;
			}


			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Fires the selection cleared event
			/// </summary>
		protected:
			virtual void OnSelectionCleared(FeatureChangeArgs ^args);


			/// <summary>
			/// Fires the selection extended event
			/// </summary>
			/// <param name="args"></param>
			virtual void OnSelectionExtended(FeatureChangeEnvelopeArgs ^args);



			#pragma endregion

		};
	}
}
