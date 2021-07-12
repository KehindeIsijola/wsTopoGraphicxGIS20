#pragma once

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ILabelSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 4/21/2009 1:36:28 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Drawing;
using namespace System::Text;
using namespace TopoGraphicxGIS;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Data;
using namespace TopoGraphicxGIS::Drawing;
using namespace TopoGraphicxGIS::Geometries;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// ILabelCategory
		/// </summary>
		public interface class ILabelCategory : ICloneable
		{


			#pragma region Methods

			/// <summary>
			/// Returns a shallow copy of this object cast as a LabelCategory.
			/// </summary>
			/// <returns>A shallow copy of this object.</returns>
			ILabelCategory ^Copy();


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the string expression that controls the integration
			/// of field values into the label text.  This will not do calculations,
			/// but will allow multiple fields to be conjoined in a string expression,
			/// substituting a field value where each [FieldName] occurs.
			/// </summary>
			property String ^Expression{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the string filter expression that controls which features
			/// that this should apply itself to.
			/// </summary>
			property String ^FilterExpression{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the string name
			/// </summary>
			property String ^Name{String ^get(); void set(String ^value);}

			/// <summary>
			/// Gets or sets the text symbolizer to use for this category
			/// </summary>
			property ILabelSymbolizer ^Symbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}

			/// <summary>
			/// Gets or sets the text symbolizer to use for this category
			/// </summary>
			property ILabelSymbolizer ^SelectionSymbolizer{ILabelSymbolizer ^get(); void set(ILabelSymbolizer ^value);}


			#pragma endregion



		};
	}
}
