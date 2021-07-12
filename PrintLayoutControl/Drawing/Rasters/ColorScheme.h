#pragma once

#include "../Scheme.h"
#include "IColorScheme.h"
#include "../ColorSchemes.h"
#include "../EditorSettings.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ColorCategoryCollection; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ICategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class RasterEditorSettings; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 10/11/2009 11:43:53 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Main;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ColorScheme
		/// </summary>
		public ref class ColorScheme : Scheme, IColorScheme
		{
			#pragma region Private Variables

		private:
			ColorCategoryCollection ^_categories;
			float _opacity = 0;



			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of ColorScheme
			/// </summary>
		public:
			ColorScheme();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Returns an integer that ranges from 0 to 255.  If value is larger than 255, the value will be equal to 255.
			/// If the value is smaller than 255, it will be equal to 255.
			/// </summary>
			/// <param name="value">A Double value to convert.</param>
			/// <returns>An integer ranging from 0 to 255</returns>
		private:
			static int ByteRange(double value);


		public:
			virtual void ApplyScheme(ColorSchemes scheme, IRaster ^raster) sealed;

			/// <summary>
			/// Creates the category using a random fill color
			/// </summary>
			/// <param name="fillColor">The base color to use for creating the category</param>
			/// <param name="size">For points this is the larger dimension, for lines this is the largest width</param>
			/// <returns>A new IFeatureCategory that matches the type of this scheme</returns>
			virtual ICategory ^CreateNewCategory(Color ^fillColor, double size) override;

			/// <summary>
			/// Creates the categories for this scheme based on statistics and values 
			/// sampled from the specified raster.
			/// </summary>
			/// <param name="raster">The raster to use when creating categories</param>
			virtual void CreateCategories(IRaster ^raster) sealed;

			/// <summary>
			/// Gets the values from the raster.  If MaxSampleCount is less than the
			/// number of cells, then it randomly samples the raster with MaxSampleCount
			/// values.  Otherwise it gets all the values in the raster.
			/// </summary>
			/// <param name="raster">The raster to sample</param>
			virtual void GetValues(IRaster ^raster) sealed;

			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the floating point value for the opacity 
			/// </summary>
			property float Opacity
			{
				virtual float get() sealed;
				virtual void set(float value) sealed;
			}

			/// <summary>
			/// Gets or sets the raster categories
			/// </summary>
			property ColorCategoryCollection ^Categories
			{
				virtual ColorCategoryCollection ^get() sealed;
				virtual void set(ColorCategoryCollection ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the raster editor settings assiciated with this scheme.
			/// </summary>
			property RasterEditorSettings ^EditorSettings
			{
				virtual RasterEditorSettings ^get() sealed new;
				virtual void set(RasterEditorSettings ^value) sealed new;
			}

			/// <summary>
			/// Uses the settings on this scheme to create a random category.
			/// </summary>
			/// <returns>A new IFeatureCategory</returns>
			virtual ICategory ^CreateRandomCategory() override;

		protected:
			virtual void OnSetParentItem(ILegendItem ^value) override;


			#pragma endregion



			/// <summary>
			/// Draws the category in the specified location.
			/// </summary>
			/// <param name="index"></param>
			/// <param name="g"></param>
			/// <param name="bounds"></param>
		public:
			virtual void DrawCategory(int index, Graphics ^g, Rectangle ^bounds) override;

			/// <summary>
			/// Adds the specified category
			/// </summary>
			/// <param name="category"></param>
			virtual void AddCategory(ICategory ^category) override;

			/// <summary>
			/// Attempts to decrease the index value of the specified category, and returns
			/// true if the move was successful.
			/// </summary>
			/// <param name="category">The category to decrease the index of</param>
			/// <returns></returns>
			virtual bool DecreaseCategoryIndex(ICategory ^category) override;

			/// <summary>
			/// Removes the specified category
			/// </summary>
			/// <param name="category"></param>
			virtual void RemoveCategory(ICategory ^category) override;

			/// <summary>
			/// Inserts the item at the specified index
			/// </summary>
			/// <param name="index"></param>
			/// <param name="category"></param>
			virtual void InsertCategory(int index, ICategory ^category) override;

			/// <summary>
			/// Attempts to increase the position of the specified category, and returns true
			/// if the index increase was successful.
			/// </summary>
			/// <param name="category">The category to increase the position of</param>
			/// <returns>Boolean, true if the item's position was increased</returns>
			virtual bool IncreaseCategoryIndex(ICategory ^category) override;

			/// <summary>
			/// Suspends the change item event from firing as the list is being changed
			/// </summary>
			virtual void SuspendEvents() override;

			/// <summary>
			/// Allows the ChangeItem event to get passed on when changes are made
			/// </summary>
			virtual void ResumeEvents() override;

			/// <summary>
			/// Clears the categories
			/// </summary>
			virtual void ClearCategories() override;
		};
	}
}
