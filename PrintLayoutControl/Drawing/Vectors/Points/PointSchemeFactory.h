#pragma once

#include "../QuickSchemeTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class ISymbol; } }
namespace TopoGraphicxGIS { namespace Drawing { ref class PointScheme; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 6/23/2009 2:40:30 PM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************

using namespace System;
using namespace System::Collections::Generic;
using namespace System::Data;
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
		/// PointSchemeFactory
		/// </summary>
		public ref class PointSchemeFactory
		{
			#pragma region Private Variables

		private:
			ISymbol ^_template;
			DataTable ^_table;
			String ^_classificationField;
			String ^_normalizationField;
			Random ^_random;
			int _numCategories = 0;
			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of PointSchemeFactory where the data table is specified.
			/// </summary>
		public:
			PointSchemeFactory(DataTable ^table);

			#pragma endregion

			#pragma region Methods

			/// <summary>
			/// This causes the creation of a PointScheme
			/// </summary>
			/// <param name="startColor"></param>
			/// <param name="endColor"></param>
			/// <param name="schemeType"></param>
			/// <returns></returns>
			PointScheme ^ColorRamp(Color ^startColor, Color ^endColor, QuickSchemeTypes schemeType);


			#pragma endregion

			#pragma region Properties

			/// <summary>
			/// Gets or sets the template symbol to use.  If using a color gradient, the shape and size will remain the same.
			/// If using a size gradient, the color and shape will remain the same. 
			/// </summary>
			property ISymbol ^Template
			{
				ISymbol ^get();
				void set(ISymbol ^value);
			}

			/// <summary>
			/// Gets or sets the data table that provides necessary information about the attributes for unique values to
			/// be calculated
			/// </summary>
			property DataTable ^Table
			{
				DataTable ^get();
				void set(DataTable ^value);
			}

			/// <summary>
			/// Gets or sets the string classification field to use
			/// </summary>
			property String ^ClassificationField
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the string field to use for normalization.
			/// </summary>
			property String ^NormalizationField
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the number of categories that will be used for classification schemes that don't
			/// come pre-configured with a given number of categories.
			/// </summary>
			property int NumCategories
			{
				int get();
				void set(int value);
			}

			#pragma endregion

			#pragma region Private Methods

			/// <summary>
			/// Generates a list of random colors
			/// </summary>
			/// <param name="numCategories"></param>
			/// <returns></returns>
		private:
			List<Color^> ^RandomColors(int numCategories);

			static List<Color^> ^RampColors(Color ^startColor, Color ^endColor, int numCategories);

			PointScheme ^ColorBox(List<Color^> ^colors);



			#pragma endregion


		};
	}
}
