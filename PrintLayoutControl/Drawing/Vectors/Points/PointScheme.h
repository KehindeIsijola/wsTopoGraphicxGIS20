#pragma once

#include "../FeatureScheme.h"
#include "IPointScheme.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class PointCategoryCollection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ICategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 3:52:22 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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


		/// <summary>
		/// PointScheme
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), Serializable]
		public ref class PointScheme : FeatureScheme, IPointScheme
		{
			#pragma region Private Variables

		private:
			PointCategoryCollection ^_categories;


			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointScheme with no categories added to the list yet.
			/// </summary>
		public:
			PointScheme();





			/// <summary>
			/// creates a new instance of the PointScheme, but assigns the specified symbolizer
			/// as the symbolizer to use on a single default category.
			/// </summary>
			/// <param name="extent">The geographic point size for the default will be 1/100th the specified extent</param>
			PointScheme(IEnvelope ^extent);

		private:
			void Configure();


			void CategoriesItemChanged(Object ^sender, EventArgs ^e);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// If possible, use the template to control the colors.  Otherwise, just use the default
			/// settings for creating "unbounded" colors.
			/// </summary>
			/// <param name="count">The integer count.</param>
			/// <returns>The List of colors</returns>
		protected:
			virtual List<Color^> ^GetDefaultColors(int count) override;

			/// <summary>
			/// Calculates the unique colors as a scheme 
			/// </summary>
			/// <param name="fs">The featureset with the data table definition</param>
			/// <param name="uniqueField">The unique field</param>
		public:
			Hashtable ^GenerateUniqueColors(IFeatureSet ^fs, String ^uniqueField);

			/// <summary>
			/// Draws the regular symbolizer for the specified cateogry to the specified graphics 
			/// surface in the specified bounding rectangle.
			/// </summary>
			/// <param name="index">The integer index of the feature to draw.</param>
			/// <param name="g">The System.Drawing.Graphics object to draw to</param>
			/// <param name="bounds">The rectangular bounds to draw in</param>
			virtual void DrawCategory(int index, Graphics ^g, Rectangle ^bounds) override;

			/// <summary>
			/// Adds a new scheme, assuming that the new scheme is the correct type.
			/// </summary>
			/// <param name="category">The category to add</param>
			virtual void AddCategory(ICategory ^category) override;

			/// <summary>
			/// Reduces the index value of the specified category by 1 by
			/// exchaning it with the category before it.  If there is no
			/// category before it, then this does nothing.
			/// </summary>
			/// <param name="category">The category to decrease the index of</param>
			virtual bool DecreaseCategoryIndex(ICategory ^category) override;

			/// <summary>
			/// Re-orders the specified member by attempting to exchange it with the next higher
			/// index category.  If there is no higher index, this does nothing.
			/// </summary>
			/// <param name="category">The category to increase the index of</param>
			virtual bool IncreaseCategoryIndex(ICategory ^category) override;


			/// <summary>
			/// Removes the specified category
			/// </summary>
			/// <param name="category">The category to insert</param>
			virtual void RemoveCategory(ICategory ^category) override;

			/// <summary>
			/// Inserts the category at the specified index
			/// </summary>
			/// <param name="index">The integer index where the category should be inserted</param>
			/// <param name="category">The category to insert</param>
			virtual void InsertCategory(int index, ICategory ^category) override;


			/// <summary>
			/// Suspends the category events
			/// </summary>
			virtual void SuspendEvents() override;

			/// <summary>
			/// Resumes the category events
			/// </summary>
			virtual void ResumeEvents() override;

			/// <summary>
			/// Clears the categories
			/// </summary>
			virtual void ClearCategories() override;

			/// <summary>
			/// Uses the settings on this scheme to create a random category.
			/// </summary>
			/// <returns>A new IFeatureCategory</returns>
			virtual IFeatureCategory ^CreateRandomCategory(String ^filterExpression) override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolic categories as a valid IPointSchemeCategoryCollection.
			/// </summary>
			[Description("Gets the list of categories."), TypeConverter(CategoryCollectionConverter::typeid), Editor(PointCategoryCollectionEditor::typeid, UITypeEditor::typeid), Serialize("Categories")]
			property PointCategoryCollection ^Categories
			{
				virtual PointCategoryCollection ^get() sealed;
				virtual void set(PointCategoryCollection ^value) sealed;
			}

			/// <summary>
			/// Handle the event un-wiring and scheme update for the old categories
			/// </summary>
			/// <param name="categories">The category collection to update.</param>
		protected:
			virtual void OnExcludeCategories(PointCategoryCollection ^categories);

			/// <summary>
			/// Handle the event wiring and scheme update for the new categories.
			/// </summary>
			/// <param name="categories">The category collection to update</param>
			virtual void OnIncludeCategories(PointCategoryCollection ^categories);

			/// <summary>
			/// Gets the point categories cast as FeatureCategories.  This is enumerable,
			/// but should be thought of as a copy of the original, not the original itself.
			/// </summary>
			/// <returns></returns>
		public:
			virtual IEnumerable<IFeatureCategory^> ^GetCategories() override;

			/// <summary>
			/// Creates the category using a random fill color
			/// </summary>
			/// <param name="fillColor">The base color to use for creating the category</param>
			/// <param name="size">The double size of the larger dimension of the point.</param>
			/// <returns>A new polygon category</returns>
			virtual ICategory ^CreateNewCategory(Color ^fillColor, double size) override;


			#pragma endregion



		};
	}
}
