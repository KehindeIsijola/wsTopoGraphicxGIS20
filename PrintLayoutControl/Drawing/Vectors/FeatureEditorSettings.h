#pragma once

#include "../EditorSettings.h"
#include "ClassificationTypes.h"

//C# TO C++ CONVERTER NOTE: Forward class declarations:
namespace TopoGraphicxGIS { namespace Drawing { ref class IFeatureSymbolizer; } }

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
// The Initial Developer of this Original Code is Ted Dunsford. Created 9/14/2009 8:50:58 AM
// 
// Contributor(s): (Open source contributors should list themselves and their modifications here). 
//
//********************************************************************************************************


using namespace System;
using namespace System::Drawing;
using namespace TopoGraphicxGIS::Main;
using namespace TopoGraphicxGIS::Serialization;

namespace TopoGraphicxGIS
{
	namespace Drawing
	{


		/// <summary>
		/// VectorEditorSettings
		/// </summary>
		[Serializable]
		public ref class FeatureEditorSettings : EditorSettings
		{
			#pragma region Private Variables

		private:
			ClassificationTypes _classificationType = safe_cast<ClassificationTypes>(0);
			String ^_fieldName;
			bool _useGradient = false;
			int _gradientAngle = 0;
			String ^_normField;
			double _startSize = 0;
			double _endSize = 0;
			IFeatureSymbolizer ^_templateSymbolizer;
			bool _useSizeRange = false;

			#pragma endregion

			#pragma region Constructors

			/// <summary>
			/// Creates a new instance of VectorEditorSettings
			/// </summary>
		public:
			FeatureEditorSettings();

			#pragma endregion

			#pragma region Methods

			#pragma endregion

			#pragma region Properties


			/// <summary>
			/// Gets or sets the unique values.
			/// </summary>
			[Serialize("ClassificationType")]
			property ClassificationTypes ClassificationType
			{
				ClassificationTypes get();
				void set(ClassificationTypes value);
			}


			/// <summary>
			/// Gets or sets the double size for the last item in the range
			/// </summary>
			[Serialize("EndSize")]
			property double EndSize
			{
				double get();
				void set(double value);
			}



			/// <summary>
			/// Gets or sets the field name that categories are based on
			/// </summary>
			[Serialize("FieldName")]
			property String ^FieldName
			{
				String ^get();
				void set(String ^value);
			}

			/// <summary>
			/// Gets or sets the normalization field
			/// </summary>
			[Serialize("NormField")]
			property String ^NormField
			{
				String ^get();
				void set(String ^value);
			}


			/// <summary>
			/// Gets or sets the gradient angle if use gradient is true
			/// and the shape is a polygon shape.
			/// </summary>
			[Serialize("GradientAngle")]
			property int GradientAngle
			{
				int get();
				void set(int value);
			}


			/// <summary>
			/// Gets or sets the double start size for point or line size ranges
			/// </summary>
			[Serialize("StartSize")]
			property double StartSize
			{
				double get();
				void set(double value);
			}

			/// <summary>
			/// Gets or sets the feature symbolizer that acts as a template for
			/// any characteristics not covered by the size and color ranges.
			/// </summary>
			[Serialize("TemplateSymbolizer")]
			property IFeatureSymbolizer ^TemplateSymbolizer
			{
				IFeatureSymbolizer ^get();
				void set(IFeatureSymbolizer ^value);
			}


			/// <summary>
			/// Gets or sets a boolean indicating whether or not to
			/// use a gradient when randomly calculating polygon
			/// forms.
			/// </summary>
			[Serialize("UseGradient")]
			property bool UseGradient
			{
				bool get();
				void set(bool value);
			}


			/// <summary>
			/// Gets or sets a boolean indicating whether the size range should be used instead of
			/// the size specified by the template.
			/// </summary>
			[Serialize("UseSizeRange")]
			property bool UseSizeRange
			{
				bool get();
				void set(bool value);
			}


			#pragma endregion



		};
	}
}
