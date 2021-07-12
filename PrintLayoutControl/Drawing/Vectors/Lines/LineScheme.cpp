#include "LineScheme.h"
#include "LineCategoryCollection.h"
#include "LineCategory.h"
#include "../../EditorSettings.h"
#include "ILineSymbolizer.h"
#include "../../ICategory.h"
#include "ILineCategory.h"
#include "../../RandomEM.h"
#include "../IFeatureCategory.h"
#include "LineSymbolizer.h"
#include "../ExpressionEventArgs.h"

using namespace System;
using namespace System::Collections;
using namespace System::Collections::Generic;
using namespace System::ComponentModel;
using namespace System::Data;
using namespace System::Drawing;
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

		LineScheme::LineScheme()
		{
			Configure();
		}

		LineScheme::LineScheme(IEnvelope ^extent)
		{
			Configure();
			LineCategory ^def = gcnew LineCategory(extent);
			Categories->Add(def);
		}

		void LineScheme::Configure()
		{
			_categories = gcnew LineCategoryCollection();
			InitializeCategories();
		}

		void LineScheme::InitializeCategories()
		{
			_categories->Scheme = this;
			_categories->ItemChanged += CategoriesItemChanged;
		}

		void LineScheme::CategoriesItemChanged(Object ^sender, EventArgs ^e)
		{
			OnItemChanged(sender);
		}

		List<Color^> ^LineScheme::GetDefaultColors(int count)
		{
			if (EditorSettings != nullptr)
			{
				ILineSymbolizer ^ls = dynamic_cast<ILineSymbolizer^>(EditorSettings->TemplateSymbolizer);
				if (ls != nullptr)
				{
					List<Color^> ^result = gcnew List<Color^>();
					Color ^c = ls->GetFillColor();
					for (int i = 0; i < count; i++)
					{
						result->Add(c);
					}
					return result;
				}
			}
			return FeatureScheme::GetDefaultColors(count);


		}

		void LineScheme::DrawCategory(int index, Graphics ^g, Rectangle ^bounds)
		{
			Categories[index].Symbolizer::Draw(g, bounds);
		}

		bool LineScheme::DecreaseCategoryIndex(ICategory ^category)
		{
			ILineCategory ^pc = dynamic_cast<ILineCategory^>(category);
			return pc != nullptr && Categories->DecreaseIndex(pc);
		}

		bool LineScheme::IncreaseCategoryIndex(ICategory ^category)
		{
			ILineCategory ^pc = dynamic_cast<ILineCategory^>(category);
			return pc != nullptr && Categories->IncreaseIndex(pc);
		}

		void LineScheme::AddCategory(ICategory ^category)
		{
			ILineCategory ^lc = dynamic_cast<ILineCategory^>(category);
			if (lc != nullptr)
			{
				_categories->Add(lc);
			}
		}

		void LineScheme::RemoveCategory(ICategory ^category)
		{
			ILineCategory ^lc = dynamic_cast<ILineCategory^>(category);
			if (lc != nullptr)
			{
				_categories->Remove(lc);
			}

		}

		void LineScheme::InsertCategory(int index, ICategory ^category)
		{
			ILineCategory ^lc = dynamic_cast<ILineCategory^>(category);
			if (lc != nullptr)
			{
				_categories->Insert(index, lc);
			}
		}

		void LineScheme::SuspendEvents()
		{
			_categories->SuspendEvents();
		}

		void LineScheme::ResumeEvents()
		{
			_categories->ResumeEvents();
		}

		void LineScheme::ClearCategories()
		{
			_categories->Clear();
		}

		Hashtable ^LineScheme::GenerateUniqueColors(IFeatureSet ^fs, String ^uniqueField)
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
				LineCategory ^cat = gcnew LineCategory(c, 1);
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

		IFeatureCategory ^LineScheme::CreateRandomCategory(String ^filterExpression)
		{
			LineCategory ^result = gcnew LineCategory();
			Color ^fillColor = CreateRandomColor();
			result->Symbolizer = gcnew LineSymbolizer(fillColor, 2);
			result->FilterExpression = filterExpression;
			result->LegendText = filterExpression;
			return result;
		}

		LineCategoryCollection ^LineScheme::Categories::get()
		{
			return _categories;
		}

		void LineScheme::Categories::set(LineCategoryCollection ^value)
		{
			OnExcludeCategories(_categories);
			_categories = value;
			OnIncludeCategories(_categories);
		}

		IEnumerable<IFeatureCategory^> ^LineScheme::GetCategories()
		{
			return _categories->Cast<IFeatureCategory^>();
		}

		void LineScheme::OnExcludeCategories(LineCategoryCollection ^categories)
		{
			if (categories == nullptr)
			{
				return;
			}
			categories->Scheme = nullptr;
			categories->ItemChanged -= CategoriesItemChanged;
			categories->SelectFeatures -= gcnew System::EventHandler<ExpressionEventArgs^>(this, &LineScheme::OnSelectFeatures);
		}

		void LineScheme::OnIncludeCategories(LineCategoryCollection ^categories)
		{
			if (categories == nullptr)
			{
				return;
			}
			categories->Scheme = this;
			categories->ItemChanged += CategoriesItemChanged;
			categories->SelectFeatures += gcnew System::EventHandler<ExpressionEventArgs^>(this, &LineScheme::OnSelectFeatures);
		}

		ICategory ^LineScheme::CreateNewCategory(Color ^fillColor, double size)
		{
			ILineSymbolizer ^ls = dynamic_cast<ILineSymbolizer^>(EditorSettings->TemplateSymbolizer->Copy());
			if (ls != nullptr)
			{
				ls->SetFillColor(fillColor);
				ls->SetWidth(size);
			}
			else
			{
				ls = gcnew LineSymbolizer(fillColor, size);
			}
			return gcnew LineCategory(ls);
		}
	}
}
