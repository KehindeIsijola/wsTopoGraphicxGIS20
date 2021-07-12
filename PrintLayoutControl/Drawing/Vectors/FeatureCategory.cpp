#include "FeatureCategory.h"
#include "ExpressionEventArgs.h"
#include "IFeatureSymbolizer.h"
#include "../SymbolModes.h"
#include "../LegendType.h"
#include "../Descriptor.h"
#include "../EditorSettings.h"
#include "FeatureEditorSettings.h"
#include "IntervalSnapMethods.h"
#include "../Range.h"
#include "../ILayer.h"

using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System;
using namespace System::ComponentModel;
using namespace TopoGraphicxGIS::Forms;
using namespace System::Drawing::Design;
using namespace TopoGraphicxGIS::Serialization;
using namespace System::Windows::Forms;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		FeatureCategory::FeatureCategory()
		{
			Category::LegendSymbolMode = SymbolModes::Symbol;
			LegendType = LegendTypes::Symbol;
			CreateContextMenuItems();
		}

		void FeatureCategory::OnCopy(Descriptor ^copy)
		{
			FeatureCategory ^cat = dynamic_cast<FeatureCategory^>(copy);
			if (cat != nullptr && cat->SelectFeatures != nullptr)
			{
				for each (auto handler in cat->SelectFeatures.GetInvocationList())
				{
					cat->SelectFeatures -= safe_cast<EventHandler<ExpressionEventArgs^>^>(handler);
				}
			}
			if (cat != nullptr)
			{
				cat->CreateContextMenuItems();
			}
			Category::OnCopy(copy);
		}

		void FeatureCategory::CreateContextMenuItems()
		{
			Category::ContextMenuItems = gcnew List<MenuItem^>();
			_mnuRemoveMe = gcnew MenuItem("Remove Catgory", RemoveCategoryClicked);
			_mnuSelectFeatures = gcnew MenuItem("Select Features", SelectFeaturesClicked);
			Category::ContextMenuItems->Add(_mnuRemoveMe);
			Category::ContextMenuItems->Add(_mnuSelectFeatures);
		}

		void FeatureCategory::RemoveCategoryClicked(Object ^sender, EventArgs ^e)
		{
			OnRemoveItem();
		}

		void FeatureCategory::SelectFeaturesClicked(Object ^sender, EventArgs ^e)
		{
			OnSelectFeatures();
		}

		void FeatureCategory::OnSelectFeatures()
		{
			SelectFeatures(this, gcnew ExpressionEventArgs(_filterExpression));
		}

		void FeatureCategory::ApplyMinMax(EditorSettings ^settings)
		{

			Category::ApplyMinMax(settings);
			FeatureEditorSettings ^fs = dynamic_cast<FeatureEditorSettings^>(settings);
			if (fs == nullptr)
			{
				return;
			}
			String ^field = "[" + fs->FieldName->ToUpper() + "]";
			if (!String::IsNullOrEmpty(fs->NormField))
			{
				field += "/[" + fs->NormField->ToUpper() + "]";
			}
			IntervalSnapMethods method = settings->IntervalSnapMethod;
			int digits = settings->IntervalRoundingDigits;
			LegendText = Range->ToString(method, digits);
			_filterExpression = Range->ToExpression(field);
		}

		void FeatureCategory::LegendSymbol_Painted(Graphics ^g, Rectangle ^box)
		{
			_featureSymbolizer->Draw(g, box);
		}

		bool FeatureCategory::IsWithinLegendSelection()
		{
			if (IsSelected)
			{
				return true;
			}
			ILayer ^lyr = dynamic_cast<ILayer^>(GetParentItem());
			while (lyr != nullptr)
			{
				if (lyr->IsSelected)
				{
					return true;
				}
				lyr = dynamic_cast<ILayer^>(lyr->GetParentItem());
			}
			return false;

		}

		Color ^FeatureCategory::GetColor()
		{
			return Color::Gray;
		}

		void FeatureCategory::SetColor(Color ^color)
		{
			return;
		}

		void FeatureCategory::DisplayExpression()
		{
			String ^exp = _filterExpression;
			if (exp != nullptr)
			{
				exp = exp->Replace("[", "");
				exp = exp->Replace("]", "");
			}
			LegendText = exp;
		}

		IFeatureSymbolizer ^FeatureCategory::Symbolizer::get()
		{
			return _featureSymbolizer;
		}

		void FeatureCategory::Symbolizer::set(IFeatureSymbolizer ^value)
		{
			if (_featureSymbolizer != nullptr)
			{
				_featureSymbolizer->ItemChanged -= Symbolizer_ItemChanged;
			}
			if (_featureSymbolizer != value && value != nullptr)
			{
				value->ItemChanged += Symbolizer_ItemChanged;
				value->SetParentItem(this);
			}
			_featureSymbolizer = value;
			OnItemChanged();
		}

		void FeatureCategory::Symbolizer_ItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged();
		}

		IFeatureSymbolizer ^FeatureCategory::SelectionSymbolizer::get()
		{
			return _selectionSymbolizer;
		}

		void FeatureCategory::SelectionSymbolizer::set(IFeatureSymbolizer ^value)
		{
			if (_selectionSymbolizer != nullptr)
			{
				_selectionSymbolizer->ItemChanged -= Symbolizer_ItemChanged;
			}
			if (_selectionSymbolizer != value && value != nullptr)
			{
				value->ItemChanged += Symbolizer_ItemChanged;
				value->SetParentItem(this);
			}
			_selectionSymbolizer = value;
			OnItemChanged();
		}

		String ^FeatureCategory::FilterExpression::get()
		{
			return _filterExpression;
		}

		void FeatureCategory::FilterExpression::set(String ^value)
		{
			_filterExpression = value;
		}
	}
}
