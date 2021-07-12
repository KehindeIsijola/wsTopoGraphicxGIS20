#include "CategoriesDataGridView.h"

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;
namespace TopoGraphicxGIS
{
	namespace Components
	{

		CategoriesDataGridView::CategoriesDataGridView()
		{
			Initialize();
		}

		void CategoriesDataGridView::Initialize()
		{
			RowHeadersVisible = false;
			AddColumns();
		}

		void CategoriesDataGridView::AddColumns()
		{
			if (!_columnsAdded)
			{

				// 'show' check box column
				_colShow = gcnew DataGridViewCheckBoxColumn();
				_colShow->HeaderText = "show";
				_colShow->Name = "showColumn";
				_colShow->AutoSizeMode = DataGridViewAutoSizeColumnMode::AllCells;
				Columns->Add(_colShow);

				// 'symbol preview' image column
				_colSymbol = gcnew DataGridViewTextBoxColumn();
				_colSymbol->HeaderText = "symbol";
				_colSymbol->Name = "symbolColumn";
				Columns->Add(_colSymbol);

				// 'values ' check box column
				_colValues = gcnew DataGridViewTextBoxColumn();
				_colValues->HeaderText = "values";
				_colValues->Name = "valuesColumn";
				Columns->Add(_colValues);

				// 'labels' check box column
				_colLabels = gcnew DataGridViewTextBoxColumn();
				_colLabels->HeaderText = "labels";
				_colLabels->Name = "labelsColumn";
				Columns->Add(_colLabels);

				_columnsAdded = true;
			}
		}

		FeatureCategoryCollection ^CategoriesDataGridView::Categories::get()
		{
			return _categories;
		}

		void CategoriesDataGridView::Categories::set(FeatureCategoryCollection ^value)
		{
			_categories = value;
		}

		Boolean CategoriesDataGridView::HasUniqueValues::get()
		{
			return _hasUniqueValues;
		}

		void CategoriesDataGridView::HasUniqueValues::set(Boolean value)
		{
			_hasUniqueValues = value;
			if (_hasUniqueValues)
			{
				_colValues->HeaderText = "value";
			}
			else
			{
				_colValues->HeaderText = "values";
			}
		}
	}
}
