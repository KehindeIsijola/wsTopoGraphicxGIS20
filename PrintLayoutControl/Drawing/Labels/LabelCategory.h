#pragma once

using namespace System;

#include "ILabelCategory.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelCategory; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/21/2009 1:29:09 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System::Drawing;
using namespace TopoGraphicxGIS::Serialization;


namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// LabelCategory
		/// </summary>
		public ref class LabelCategory : ILabelCategory
		{
			#pragma region Private Variables

		private:
			[Serialize("Symbolizer")]
			ILabelSymbolizer ^_symbolizer;
			[Serialize("SelectionSymbolizer")]
			ILabelSymbolizer ^_selectionSymbolizer;
			[Serialize("FilterExpression")]
			String ^_filterExpression;
			[Serialize("Expression")]
			String ^_expression;
			[Serialize("Name")]
			String ^_name;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of LabelCategory
			/// </summary>
		public:
			LabelCategory();

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// Returns the Copy() method cast as an object. 
			/// </summary>
			/// <returns></returns>
			virtual Object ^Clone() sealed;

			/// <summary>
			/// Returns a shallow copy of this category with the exception of
			/// the TextSymbolizer, which is duplicated.  This uses memberwise
			/// clone, so sublcasses using this method will return an appropriate
			/// version.
			/// </summary>
			/// <returns>A shallow copy of this object.</returns>
			virtual LabelCategory ^Copy();
			virtual ILabelCategory ^ILabelCategory_Copy() sealed = ILabelCategory::Copy;

			/// <summary>
			/// Returns the name of this category.
			/// </summary>
			/// <returns></returns>
			virtual String ^ToString() override;


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string filter expression that controls which features
			/// that this should apply itself to.
			/// </summary>
			property String ^FilterExpression
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string expression that controls the integration
			/// of field values into the label text.  This will not do calculations,
			/// but will allow multiple fields to be conjoined in a string expression,
			/// substituting a field value where each [FieldName] occurs.
			/// </summary>
			property String ^Expression
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the string name
			/// </summary>
			property String ^Name
			{
				virtual String ^get() sealed;
				virtual void set(String ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the text symbolizer to use for this category
			/// </summary>
			property ILabelSymbolizer ^Symbolizer
			{
				virtual ILabelSymbolizer ^get() sealed;
				virtual void set(ILabelSymbolizer ^value) sealed;
			}

			/// <summary>
			/// Gets or sets the text symbolizer to use for this category
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer
			{
				virtual ILabelSymbolizer ^get() sealed;
				virtual void set(ILabelSymbolizer ^value) sealed;
			}


			#pragma endregion



		};
	}
}
