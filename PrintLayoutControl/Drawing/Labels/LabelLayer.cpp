#include "LabelLayer.h"
#include "../FeatureChangeArgs.h"
#include "../FeatureChangeEnvelopeArgs.h"
#include "../Vectors/IFeatureLayer.h"
#include "Obsolete/ILabel.h"
#include "ILabelScheme.h"
#include "LabelDrawState.h"
#include "LabelScheme.h"
#include "ILabelCategory.h"
#include "ILabelSymbolizer.h"
#include "LabelCategory.h"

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

		LabelLayer::LabelLayer()
		{
			Configure();
		}

		LabelLayer::LabelLayer(IFeatureSet ^inFeatureSet)
		{
			_featureSet = inFeatureSet;
			Configure();
		}

		LabelLayer::LabelLayer(IFeatureLayer ^inFeatureLayer)
		{
			_featureSet = inFeatureLayer->DataSet;
			_featureLayer = inFeatureLayer;
			Configure();
		}

		void LabelLayer::Configure()
		{
			if (_featureSet != nullptr)
			{
				Envelope = _featureSet->Envelope;
			}
			_symbology = gcnew LabelScheme();

		}

		void LabelLayer::ClearSelection()
		{

		}

		void LabelLayer::CreateLabels()
		{
			_drawnStates = gcnew Dictionary<IFeature^, LabelDrawState^>();
			if (_featureSet == nullptr)
			{
				return;
			}
			DataTable ^dt = _featureSet->DataTable; // if working correctly, this should auto-populate
			if (Symbology == nullptr)
			{
				return;
			}

			for each (ILabelCategory ^category in Symbology->Categories)
			{
				List<IFeature^> ^features;
				if (category->FilterExpression != nullptr)
				{
					features = FeatureSet->SelectByAttribute(category->FilterExpression);
				}
				else
				{
					features = FeatureSet->Features.ToList();
				}

				for each (IFeature ^feature in features)
				{
					if (_drawnStates->ContainsKey(feature))
					{
						_drawnStates[feature] = gcnew LabelDrawState(category);
					}
					else
					{
						_drawnStates->Add(feature, gcnew LabelDrawState(category));
					}

				}

			}



			//string rowExpression = expression;
			//List<string> fieldNames = new List<string>();

			//// Only worry about a row by row substitution for fields that are actually used.
			//foreach (DataColumn dc in dt.Columns)
			//{
			//    string fieldName = "[" + dc.ColumnName + "]";
			//    if(expression.Contains(fieldName))
			//    {
			//        fieldNames.Add(fieldName);
			//    }
			//}
			//for (int row = 0; row < dt.Rows.Count; row++)
			//{
			//    rowExpression = expression;
			//    foreach (string fieldName in fieldNames)
			//    {
			//        object value = dt.Rows[row][fieldName];
			//        string text = value as string;
			//        if(text == null)text = value.ToString();
			//        rowExpression = rowExpression.Replace(fieldName, text);
			//        MapLabel ml = new MapLabel(rowExpression, _featureSet.Features[row].Envelope.Center(), Symbolizer);
			//        ml.Index = _labels.Count;
			//        sg.Add(ml);
			//        _labels.Add(ml);
			//    }
			//}
		}

		bool LabelLayer::Select(IEnvelope ^region)
		{
			List<IFeature^> ^features = FeatureSet->Select(region);
			if (features->Count == 0)
			{
				return false;
			}
			for each (IFeature ^feature in features)
			{
				_drawnStates[feature]->Selected = true;
			}
			return true;
		}

		bool LabelLayer::UnSelect(IEnvelope ^region)
		{
			List<IFeature^> ^features = FeatureSet->Select(region);
			if (features->Count == 0)
			{
				return false;
			}
			for each (IFeature ^feature in features)
			{
				_drawnStates[feature]->Selected = false;
			}
			return true;
		}

		Dictionary<IFeature^, LabelDrawState^> ^LabelLayer::DrawnStates::get()
		{
			return _drawnStates;
		}

		void LabelLayer::DrawnStates::set(Dictionary<IFeature^, LabelDrawState^> ^value)
		{
			_drawnStates = value;
		}

		IFeatureSet ^LabelLayer::FeatureSet::get()
		{
			return _featureSet;
		}

		void LabelLayer::FeatureSet::set(IFeatureSet ^value)
		{
			_featureSet = value;
		}

		IFeatureLayer ^LabelLayer::FeatureLayer::get()
		{
			return _featureLayer;
		}

		void LabelLayer::FeatureLayer::set(IFeatureLayer ^value)
		{
			_featureLayer = value;
			_featureSet = _featureLayer->DataSet;
		}

		IList<ILabel^> ^LabelLayer::Labels::get()
		{
			return _labels;
		}

		void LabelLayer::Labels::set(IList<ILabel^> ^value)
		{
			_labels = value;
		}

		ILabelScheme ^LabelLayer::Symbology::get()
		{
			return _symbology;
		}

		void LabelLayer::Symbology::set(ILabelScheme ^value)
		{
			_symbology = value;
			CreateLabels(); // update the drawn state with the new categories
		}

		ILabelSymbolizer ^LabelLayer::SelectionSymbolizer::get()
		{
			if (_symbology == nullptr)
			{
				return nullptr;
			}
			if (_symbology->Categories == nullptr)
			{
				return nullptr;
			}
			if (_symbology->Categories->Count == 0)
			{
				return nullptr;
			}
			return _symbology->Categories[0]->SelectionSymbolizer;
		}

		void LabelLayer::SelectionSymbolizer::set(ILabelSymbolizer ^value)
		{
			if (_symbology == nullptr)
			{
				_symbology = gcnew LabelScheme();
			}
			if (_symbology->Categories == nullptr)
			{
				_symbology->Categories = gcnew BaseList<ILabelCategory^>();
			}
			if (_symbology->Categories->Count == 0)
			{
				_symbology->Categories->Add(gcnew LabelCategory());
			}
			_symbology->Categories[0]->SelectionSymbolizer = value;
		}

		ILabelSymbolizer ^LabelLayer::Symbolizer::get()
		{
			if (_symbology == nullptr)
			{
				return nullptr;
			}
			if (_symbology->Categories == nullptr)
			{
				return nullptr;
			}
			if (_symbology->Categories->Count == 0)
			{
				return nullptr;
			}
			return _symbology->Categories[0]->Symbolizer;
		}

		void LabelLayer::Symbolizer::set(ILabelSymbolizer ^value)
		{
			if (_symbology == nullptr)
			{
				_symbology = gcnew LabelScheme();
			}
			if (_symbology->Categories == nullptr)
			{
				_symbology->Categories = gcnew BaseList<ILabelCategory^>();
			}
			if (_symbology->Categories->Count == 0)
			{
				_symbology->Categories->Add(gcnew LabelCategory());
			}
			_symbology->Categories[0]->Symbolizer = value;
		}

		void LabelLayer::OnSelectionCleared(FeatureChangeArgs ^args)
		{
			SelectionCleared(this, args);
		}

		void LabelLayer::OnSelectionExtended(FeatureChangeEnvelopeArgs ^args)
		{
			SelectionExtended(this, args);
		}
	}
}
