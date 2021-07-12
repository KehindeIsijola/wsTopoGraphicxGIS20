#pragma once

//********************************************************************************************************
// Product Name: TopoGraphicxGIS.Components.CategoriesViewer.dll Alpha
// Description:  The basic module for TopoGraphicxGIS.Components.CategoriesViewer version 6.0
//********************************************************************************************************
// The contents of this file are subject to the Mozilla Public License Version 1.1 (the "License"); 
// you may not use this file except in compliance with the License. You may obtain a copy of the License at 
// http://www.mozilla.org/MPL/ 
//
// Software distributed under the License is distributed on an "AS IS" basis, WITHOUT WARRANTY OF 
// ANY KIND, either expressed or implied. See the License for the specificlanguage governing rights and 
// limitations under the License. 
//
// The Original Code is from TopoGraphicxGIS.Components.CategoriesViewer.dll version 6.0
//
// The Initial Developer of this Original Code is Jiri Kadlec. Created 5/14/2009 4:12:16 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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


		/// <summary>
		/// CategoriesDataGridView
		/// </summary>
		public ref class CategoriesDataGridView : DataGridView
		{
			#pragma region Events

			#pragma endregion

			#pragma region Private Variables

		private:
			FeatureCategoryCollection ^_categories;
			bool _hasUniqueValues = false;
			DataGridViewCheckBoxColumn ^_colShow;
			DataGridViewTextBoxColumn ^_colSymbol;
			DataGridViewTextBoxColumn ^_colValues;
			DataGridViewTextBoxColumn ^_colLabels;
			bool _columnsAdded = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of CategoriesDataGridView
			/// </summary>
		public:
			CategoriesDataGridView();

			#pragma endregion

			#pragma region Methods


			/// <summary>
			/// Initializes the data grid view columns
			/// </summary>
		private:
			void Initialize();

			#pragma endregion

			/// <summary>
			/// Adds the columns to the data grid view.
			/// The columns are 'show', 'values', 'label', 'caption'
			/// </summary>
			void AddColumns();

			#pragma region Properties

			/// <summary>
			/// Gets or sets the collection of categories displayed in this table
			/// </summary>
		public:
			property FeatureCategoryCollection ^Categories
			{
				FeatureCategoryCollection ^get();
				void set(FeatureCategoryCollection ^value);
			}

			/// <summary>
			/// indicates whether the categories displayed in this table have unique values or 
			/// ranges
			/// </summary>
			property Boolean HasUniqueValues
			{
				Boolean get();
				void set(Boolean value);
			}

			#pragma endregion

			#pragma region Protected Methods



			#pragma endregion

		};
	}
}
