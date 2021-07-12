#pragma once

#include "../Scheme.h"
#include "IFeatureScheme.h"
#include "../EditorSettings.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ExpressionEventArgs; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureCategory; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class FeatureEditorSettings; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class Descriptor; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILegendItem; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ICategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 2/20/2009 2:00:23 PM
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
using namespace System::Windows::Forms;
using namespace TopoGraphicxGIS::Serialization;
namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// FeatureScheme
		/// </summary>
		public ref class FeatureScheme abstract : Scheme, IFeatureScheme
		{
			/// <summary>
			/// Occurs when a category indicates that its filter expression should be used
			/// to select its members.
			/// </summary>
		public:
			virtual event EventHandler<ExpressionEventArgs^> ^SelectFeatures;



			#pragma region Private Variables


		private:
			bool _appearsInLegend = false;
			UITypeEditor ^_propertyEditor;






			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of FeatureScheme
			/// </summary>
		protected:
			FeatureScheme();

			#pragma endregion

			#pragma region Methods






			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets a boolean that indicates whether or not the legend should draw this item as a categorical
			/// tier in the legend.  If so, it will allow the LegendText to be visible as a kind of group for the
			/// categories.  If not, the categories will appear directly below the layer.
			/// </summary>
		public:
			[Category("Behavior"), Description("Gets or sets a boolean that indicates whether or not the legend should draw this item as a grouping")]
			[Serialize("AppearsInLegend")]
			property bool AppearsInLegend
			{
				virtual bool get() sealed;
				virtual void set(bool value) sealed;
			}

			/// <summary>
			/// When using this scheme to define the symbology, these individual categories will be referenced in order to
			/// create genuine categories (that will be cached).
			/// </summary>
			virtual IEnumerable<IFeatureCategory^> ^GetCategories() abstract;

			/// <summary>
			/// Gets or sets the dialog settings
			/// </summary>
			property FeatureEditorSettings ^EditorSettings
			{
				virtual FeatureEditorSettings ^get() sealed new;
				virtual void set(FeatureEditorSettings ^value) sealed new;
			}

			/// <summary>
			/// Gets or sets the UITypeEditor to use for editing this FeatureScheme
			/// </summary>
			property UITypeEditor ^PropertyEditor
			{
				virtual UITypeEditor ^get() sealed;
			protected:
				virtual void set(UITypeEditor ^value) sealed;
			}





			#pragma endregion

			#pragma region Protected Methods

			/// <summary>
			/// Special handling of not copying the parent during a copy operation
			/// </summary>
			/// <param name="copy"></param>
		protected:
			virtual void OnCopy(Descriptor ^copy) override;
			/// <summary>
			/// Handles the special case of not copying the parent during an on copy properties operation
			/// </summary>
			/// <param name="source"></param>
			virtual void OnCopyProperties(Object ^source) override;

			/// <summary>
			/// An enumerable of LegendItems allowing the true members to be cycled through.
			/// </summary>
		public:
			[ShallowCopy]
			property IEnumerable<ILegendItem^> ^LegendItems
			{
				virtual IEnumerable<ILegendItem^> ^get() override;
			}


			/// <summary>
			/// Queries this layer and the entire parental tree up to the map frame to determine if
			/// this layer is within the selected layers.
			/// </summary>
			virtual bool IsWithinLegendSelection() sealed;

			/// <summary>
			/// Ensures that the parentage gets set properly in the event that
			/// this scheme is not appearing in the legend.
			/// </summary>
			/// <param name="value"></param>
		protected:
			virtual void OnSetParentItem(ILegendItem ^value) override;








			#pragma endregion

			#pragma region Symbology Methods

			/// <summary>
			/// Before attempting to create categories using a color ramp, this must be calculated
			/// to updated the cache of values that govern statistics and break placement.
			/// </summary>
			/// <param name="table">The data table to use.</param>
		public:
			void GetValues(DataTable ^table);



			/// <summary>
			/// Gets a list of all unique values of the attribute field.
			/// </summary>
		private:
			static List<Break^> ^GetUniqueValues(String ^fieldName, DataTable ^table);

			/// <summary>
			/// This keeps the existing categories, but uses the current scheme settings to apply
			/// a new color to each of the symbols.
			/// </summary>
		public:
			virtual void RegenerateColors() sealed;

			/// <summary>
			/// Creates categories either based on unique values, or classification method.
			/// If the method is 
			/// </summary>
			/// <param name="table">The System.DataTable to that has the data values to use</param>
			virtual void CreateCategories(DataTable ^table) sealed;







			/// <summary>
			/// This checks the type of the specified field whether it's a string field
			/// </summary>
		private:
			static bool CheckFieldType(String ^fieldName, DataTable ^table);

			void CreateUniqueCategories(String ^fieldName, DataTable ^table);




			/// <summary>
			/// Uses the settings on this scheme to create a random category.
			/// </summary>
			/// <returns>A new IFeatureCategory</returns>
			/// <param name="filterExpression">The filter expression to use</param>
		public:
			virtual IFeatureCategory ^CreateRandomCategory(String ^filterExpression);

			/// <summary>
			/// This simply ensures that we are creating the appropriate empty filter expression version
			/// of create random category.
			/// </summary>
			/// <returns></returns>
			virtual ICategory ^CreateRandomCategory() override;


			/// <summary>
			/// Instructs the parent layer to select features matching the specified expression
			/// </summary>
			/// <param name="e">The event args</param>
			/// <param name="sender">The object sender</param>
		protected:
			virtual void OnSelectFeatures(Object ^sender, ExpressionEventArgs ^e);


			/// <summary>
			/// Uses the current settings to generate a random color between the start and end color.
			/// </summary>
			/// <returns>A Randomly created color that is within the bounds of this scheme.</returns>
			Color ^CreateRandomColor();

			/// <summary>
			/// This replaces the constant size calculation with a size
			/// calculation that is appropriate for features.
			/// </summary>
			/// <param name="count">The integer count of the number of sizes to create.</param>
			/// <returns>A list of double valued sizes.</returns>
			virtual List<double> ^GetSizeSet(int count) override;










			#pragma endregion


		};
	}
}
