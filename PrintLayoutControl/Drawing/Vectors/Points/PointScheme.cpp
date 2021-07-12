#include "PointScheme.h"
#include "PointCategoryCollection.h"
#include "PointCategory.h"
#include "../../EditorSettings.h"
#include "IPointSymbolizer.h"
#include "../../RandomEM.h"
#include "Symbols/PointTypes.h"
#include "../../ICategory.h"
#include "IPointCategory.h"
#include "../IFeatureCategory.h"
#include "PointSymbolizer.h"
#include "../ExpressionEventArgs.h"
#include "../../Size2D.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
using namespace System::Drawing::Design;
using namespace System::Linq;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Forms;
using namespace TopoGraphicxGIS::Geometries;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{

		PointScheme::PointScheme()
		{
			Configure();
			PointCategory ^def = gcnew PointCategory();
			Categories->Add(def);
		}

		PointScheme::PointScheme(IEnvelope ^extent)
		{
			Configure();
			PointCategory ^def = gcnew PointCategory(extent);
			Categories->Add(def);
		}

		void PointScheme::Configure()
		{
			_categories = gcnew PointCategoryCollection();
			OnIncludeCategories(_categories);
		}

		void PointScheme::CategoriesItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged(sender);
		}

		List<Color^> ^PointScheme::GetDefaultColors(int count)
		{
			if (EditorSettings != nullptr)
			{
				IPointSymbolizer ^ps = dynamic_cast<IPointSymbolizer^>(EditorSettings->TemplateSymbolizer);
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

		Hashtable ^PointScheme::GenerateUniqueColors(IFeatureSet ^fs, String ^uniqueField)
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
				PointCategory ^cat = gcnew PointCategory(c, PointShapes::Rectangle, 10);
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

		void PointScheme::DrawCategory(int index, Graphics ^g, Rectangle ^bounds)
		{
			Categories[index].Symbolizer::Draw(g, bounds);
		}

		void PointScheme::AddCategory(ICategory ^category)
		{
			IPointCategory ^pc = dynamic_cast<IPointCategory^>(category);
			if (pc != nullptr)
			{
				_categories->Add(pc);
			}
		}

		bool PointScheme::DecreaseCategoryIndex(ICategory ^category)
		{
			IPointCategory ^pc = dynamic_cast<IPointCategory^>(category);
			return pc != nullptr && Categories->DecreaseIndex(pc);
		}

		bool PointScheme::IncreaseCategoryIndex(ICategory ^category)
		{
			IPointCategory ^pc = dynamic_cast<IPointCategory^>(category);
			return pc != nullptr && Categories->IncreaseIndex(pc);
		}

		void PointScheme::RemoveCategory(ICategory ^category)
		{
			IPointCategory ^pc = dynamic_cast<IPointCategory^>(category);
			if (pc != nullptr)
			{
				_categories->Remove(pc);
			}

		}

		void PointScheme::InsertCategory(int index, ICategory ^category)
		{
			IPointCategory ^pc = dynamic_cast<IPointCategory^>(category);
			if (pc != nullptr)
			{
				_categories->Insert(index, pc);
			}
		}

		void PointScheme::SuspendEvents()
		{
			_categories->SuspendEvents();
		}

		void PointScheme::ResumeEvents()
		{
			_categories->ResumeEvents();
		}

		void PointScheme::ClearCategories()
		{
			_categories->Clear();
		}

		IFeatureCategory ^PointScheme::CreateRandomCategory(String ^filterExpression)
		{
			PointCategory ^result = gcnew PointCategory();
			Color ^fillColor = CreateRandomColor();
			result->Symbolizer = gcnew PointSymbolizer(fillColor, PointShapes::Ellipse, 10);
			result->FilterExpression = filterExpression;
			result->LegendText = filterExpression;
			return result;
		}

		PointCategoryCollection ^PointScheme::Categories::get()
		{
			return _categories;
		}

		void PointScheme::Categories::set(PointCategoryCollection ^value)
		{
			OnExcludeCategories(_categories);
			_categories = value;
			OnIncludeCategories(_categories);
		}

		void PointScheme::OnExcludeCategories(PointCategoryCollection ^categories)
		{
			if (categories == nullptr)
			{
				return;
			}
			categories->Scheme = nullptr;
			categories->ItemChanged -= CategoriesItemChanged;
			categories->SelectFeatures -= gcnew System::EventHandler<ExpressionEventArgs^>(this, &PointScheme::OnSelectFeatures);
		}

		void PointScheme::OnIncludeCategories(PointCategoryCollection ^categories)
		{
			if (categories == nullptr)
			{
				return;
			}
			categories->Scheme = this;
			categories->ItemChanged += CategoriesItemChanged;
			categories->SelectFeatures += gcnew System::EventHandler<ExpressionEventArgs^>(this, &PointScheme::OnSelectFeatures);
		}

		IEnumerable<IFeatureCategory^> ^PointScheme::GetCategories()
		{
			return _categories->Cast<IFeatureCategory^>();
		}

		ICategory ^PointScheme::CreateNewCategory(Color ^fillColor, double size)
		{

			IPointSymbolizer ^ps = ((dynamic_cast<IPointSymbolizer^>(EditorSettings->TemplateSymbolizer->Copy())) != nullptr) ? dynamic_cast<IPointSymbolizer^>(EditorSettings->TemplateSymbolizer->Copy()) : gcnew PointSymbolizer(fillColor, PointShapes::Ellipse, size);
			ps->SetFillColor(fillColor);
			Size2D ^oSize = ps->GetSize();
			double rat = size / Math::Max(oSize->Width, oSize->Height);
			ps->SetSize(gcnew Size2D(rat * oSize->Width, rat * oSize->Height));
			return gcnew PointCategory(ps);
		}
	}
}
