#include "PolygonScheme.h"
#include "PolygonCategoryCollection.h"
#include "../../RandomEM.h"
#include "PolygonCategory.h"
#include "../../EditorSettings.h"
#include "IPolygonSymbolizer.h"
#include "../../ICategory.h"
#include "IPolygonCategory.h"
#include "../ExpressionEventArgs.h"
#include "../IFeatureCategory.h"
#include "../../ColorEM.h"
#include "PolygonSymbolizer.h"
#include "Patterns/GradientTypes.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Collections;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Serialization;
using namespace TopoGraphicxGIS::Main;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PolygonScheme::PolygonScheme()
		{
			Configure();
		}

		PolygonScheme::PolygonScheme(IFeatureSet ^fs, String ^uniqueField)
		{
			GenerateUniqueColors(fs, uniqueField);
		}

		Hashtable ^PolygonScheme::GenerateUniqueColors(IFeatureSet ^fs, String ^uniqueField)
		{
			Hashtable ^result = gcnew Hashtable(); // a hashtable of colors
			DataTable ^dt = fs->DataTable;
			ArrayList ^vals = gcnew ArrayList();
			int i = 0;
			for each (DataRow ^row in dt->Rows)
			{
				if (uniqueField != "FID")
				{

					if (vals->Contains(row[uniqueField]) == false)
					{
						vals->Add(row[uniqueField]);
					}
				}
				else
				{
					vals->Add(i);
					i++;
				}
			}

			Random ^rnd = gcnew Random();
			for each (Object ^item in vals)
			{
				Color ^c = TopoGraphicxGIS::Drawing::RandomEM::NextColor(rnd);
				while (result->ContainsKey(c))
				{
				   c = TopoGraphicxGIS::Drawing::RandomEM::NextColor(rnd);
				}
				PolygonCategory ^cat = gcnew PolygonCategory(c, c, 1);
				String ^flt = "[" + uniqueField + "] = ";
				if (uniqueField == "FID")
				{
					flt += item;
				}
				else
				{
					if (dt->Columns[uniqueField]->DataType == String::typeid)
					{
						flt += "'" + item + "'";
					}
					else
					{
						flt += item->ToString();
					}
				}
				cat->FilterExpression = flt;
				Categories->Add(cat);
				result->Add(c, item);
			}
			return result;
		}

		PolygonScheme::PolygonScheme(IEnvelope ^extent)
		{
			Configure();
			PolygonCategory ^def = gcnew PolygonCategory(extent);
			Categories->Add(def);
		}

		void PolygonScheme::Configure()
		{
			_categories = gcnew PolygonCategoryCollection();
			OnIncludeCategories(_categories);
		}

		void PolygonScheme::CategoriesItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged(sender);
		}

		List<Color^> ^PolygonScheme::GetDefaultColors(int count)
		{
			if (EditorSettings != nullptr)
			{
				IPolygonSymbolizer ^ps = dynamic_cast<IPolygonSymbolizer^>(EditorSettings->TemplateSymbolizer);
				if (ps != nullptr)
				{
					List<Color^> ^result = gcnew List<Color^>();
					Color ^c = ps->GetFillColor();
					for (int i = 0; i < count; i++)
					{
						result->Add(c);
					}
					return result;
				}
			}
			return FeatureScheme::GetDefaultColors(count);


		}

		void PolygonScheme::DrawCategory(int index, Graphics ^g, Rectangle ^bounds)
		{
			Categories[index].Symbolizer::Draw(g, bounds);
		}

		void PolygonScheme::AddCategory(ICategory ^category)
		{
			IPolygonCategory ^pc = dynamic_cast<IPolygonCategory^>(category);
			if (pc != nullptr)
			{
				_categories->Add(pc);
			}
		}

		bool PolygonScheme::DecreaseCategoryIndex(ICategory ^category)
		{
			IPolygonCategory ^pc = dynamic_cast<IPolygonCategory^>(category);
			return pc != nullptr && Categories->DecreaseIndex(pc);
		}

		bool PolygonScheme::IncreaseCategoryIndex(ICategory ^category)
		{
			IPolygonCategory ^pc = dynamic_cast<IPolygonCategory^>(category);
			return pc != nullptr && Categories->IncreaseIndex(pc);
		}

		void PolygonScheme::InsertCategory(int index, ICategory ^category)
		{
			IPolygonCategory ^pc = dynamic_cast<IPolygonCategory^>(category);
			if (pc != nullptr)
			{
				_categories->Insert(index, pc);
			}
		}

		void PolygonScheme::RemoveCategory(ICategory ^category)
		{
			IPolygonCategory ^pc = dynamic_cast<IPolygonCategory^>(category);
			if (pc != nullptr)
			{
				_categories->Remove(pc);
			}

		}

		void PolygonScheme::SuspendEvents()
		{
			_categories->SuspendEvents();
		}

		void PolygonScheme::ResumeEvents()
		{
			_categories->ResumeEvents();
		}

		void PolygonScheme::ClearCategories()
		{
			_categories->Clear();
		}

		PolygonCategoryCollection ^PolygonScheme::Categories::get()
		{
			return _categories;
		}

		void PolygonScheme::Categories::set(PolygonCategoryCollection ^value)
		{
			OnExcludeCategories(_categories);
			_categories = value;
			OnIncludeCategories(_categories);
		}

		void PolygonScheme::OnExcludeCategories(PolygonCategoryCollection ^categories)
		{
			if (categories == nullptr)
			{
				return;
			}
			categories->Scheme = nullptr;
			categories->ItemChanged -= CategoriesItemChanged;
			categories->SelectFeatures -= gcnew System::EventHandler<ExpressionEventArgs^>(this, &PolygonScheme::OnSelectFeatures);
		}

		void PolygonScheme::OnIncludeCategories(PolygonCategoryCollection ^categories)
		{
			if (categories == nullptr)
			{
				return;
			}
			categories->Scheme = this;
			categories->SelectFeatures += gcnew System::EventHandler<ExpressionEventArgs^>(this, &PolygonScheme::OnSelectFeatures);
			categories->ItemChanged += CategoriesItemChanged;
		}

		IEnumerable<IFeatureCategory^> ^PolygonScheme::GetCategories()
		{

			IEnumerable<IFeatureCategory^> ^result = _categories->Cast<IFeatureCategory^>();
			return result;

		}

		ICategory ^PolygonScheme::CreateNewCategory(Color ^fillColor, double size)
		{
			PolygonCategory ^result = gcnew PolygonCategory();
			if (EditorSettings->UseGradient)
			{
				result->Symbolizer = gcnew PolygonSymbolizer(TopoGraphicxGIS::Drawing::ColorEM::Lighter(fillColor, .2f), TopoGraphicxGIS::Drawing::ColorEM::Darker(fillColor, .2f), EditorSettings->GradientAngle, GradientTypes::Linear, TopoGraphicxGIS::Drawing::ColorEM::Darker(fillColor, .5f), 1);
			}
			else
			{
				if (EditorSettings->TemplateSymbolizer != nullptr)
				{
					result->Symbolizer = dynamic_cast<IPolygonSymbolizer^>(EditorSettings->TemplateSymbolizer->Copy());
					result->SetColor(fillColor);
				}
				else
				{
					result->Symbolizer = gcnew PolygonSymbolizer(fillColor, TopoGraphicxGIS::Drawing::ColorEM::Darker(fillColor, .5f));
				}
			}
			return result;
		}

		IFeatureCategory ^PolygonScheme::CreateRandomCategory(String ^filterExpression)
		{
			PolygonCategory ^result = gcnew PolygonCategory();
			Color ^fillColor = CreateRandomColor();
			if (EditorSettings->UseGradient)
			{
				result->Symbolizer = gcnew PolygonSymbolizer(TopoGraphicxGIS::Drawing::ColorEM::Lighter(fillColor, .2f), TopoGraphicxGIS::Drawing::ColorEM::Darker(fillColor, .2f), EditorSettings->GradientAngle, GradientTypes::Linear, TopoGraphicxGIS::Drawing::ColorEM::Darker(fillColor, .5f), 1);
			}
			else
			{
				result->Symbolizer = gcnew PolygonSymbolizer(fillColor, TopoGraphicxGIS::Drawing::ColorEM::Darker(fillColor, .5f));
			}
			result->FilterExpression = filterExpression;
			result->LegendText = filterExpression;
			return result;
		}
	}
}
