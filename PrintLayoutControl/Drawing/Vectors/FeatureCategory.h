#pragma once

#include "../Category.h"
#include "IFeatureCategory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class EditorSettings; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 1:54:18 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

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


		/// <summary>
		/// A Scheme category does not reference individual members or indices, but simply describes a symbolic representation that
		/// can be used by an actual category.
		/// </summary>
		[TypeConverter(ExpandableObjectConverter::typeid), Serializable]
		public ref class FeatureCategory : Category, IFeatureCategory
		{
			/// <summary>
			/// Occurs when the select features context menu is clicked.
			/// </summary>
		public:
			virtual event EventHandler<ExpressionEventArgs^> ^SelectFeatures;



			#pragma region Private Variables

		private:
			IFeatureSymbolizer ^_featureSymbolizer;
			IFeatureSymbolizer ^_selectionSymbolizer;
			String ^_filterExpression;
			MenuItem ^_mnuSelectFeatures;
			MenuItem ^_mnuRemoveMe;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FeatureSchemeCategory
			/// </summary>
		public:
			FeatureCategory();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Makes it so that if there are any pre-existing listeners to the SelectFeatuers
			/// event when creating a clone of this object, those listeners are removed.
			/// They should be added correctly when the cloned item is added to the collection,
			/// after being cloned.
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Descriptor ^copy) override;

			/// <summary>
			/// Forces the creation of an entirely new context menu list.  That way, we are not
			/// pointing to an event handler in the previous parent.
			/// </summary>
		public:
			void CreateContextMenuItems();

		private:
			void RemoveCategoryClicked(Object ^sender, EventArgs ^e);

			void SelectFeaturesClicked(Object ^sender, EventArgs ^e);

			/// <summary>
			/// Fires the SelectFeatures event
			/// </summary>
		protected:
			virtual void OnSelectFeatures();


			/// <summary>
			/// Applies the minimum and maximum in order to create the filter expression.  This will also
			/// count the members that match the specified criteria.
			/// </summary>
			/// <returns>The integer count of the members selected by this expression</returns>
		public:
			virtual void ApplyMinMax(EditorSettings ^settings) override;




			/// <summary>
			/// Controls what happens in the legend when this item is instructed to draw a symbol.
			/// </summary>
			/// <param name="g"></param>
			/// <param name="box"></param>
			virtual void LegendSymbol_Painted(Graphics ^g, Rectangle ^box) override;

			/// <summary>
			/// Queries this layer and the entire parental tree up to the map frame to determine if
			/// this layer is within the selected layers.
			/// </summary>
			virtual bool IsWithinLegendSelection() sealed;
			/// <summary>
			/// This gets a single color that attempts to represent the specified
			/// category.  For polygons, for example, this is the fill color (or central fill color)
			/// of the top pattern.  If an image is being used, the color will be gray.
			/// </summary>
			/// <returns>The System.Color that can be used as an approximation to represent this category.</returns>
			virtual Color ^GetColor();

			/// <summary>
			/// This applies the color to the top symbol stroke or pattern.
			/// </summary>
			/// <param name="color">The System.Drawing.Color to apply</param>
			virtual void SetColor(Color ^color);

			/// <summary>
			/// In some cases, it is useful to simply be able to show an approximation of the actual expression.
			/// This also removes brackets from the field names to make it slightly cleaner.
			/// </summary>
			virtual void DisplayExpression() sealed;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the symbolizer used for this category.
			/// </summary>
			[Serialize("Symbolizer")]
			property IFeatureSymbolizer ^Symbolizer
			{
				virtual IFeatureSymbolizer ^get() sealed;
				virtual void set(IFeatureSymbolizer ^value) sealed;
			}

		private:
			void Symbolizer_ItemChanged(Object ^sender, EventArgs ^e);



			/// <summary>
			/// Gets or sets the symbolizer used for this category
			/// </summary>
		public:
			[Serialize("SelectionSymbolizer")]
			property IFeatureSymbolizer ^SelectionSymbolizer
			{
				virtual IFeatureSymbolizer ^get() sealed;
				virtual void set(IFeatureSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or set the filter expression that is used to add members to generate a category based on this scheme.
			/// </summary>
			[Description("Gets or set the filter expression that is used to add members to generate a category based on this scheme."), Editor(ExpressionEditor::typeid, UITypeEditor::typeid), Serialize("FilterExpression")]
			property String ^FilterExpression
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}



			#pragma endregion



		};
	}
}
